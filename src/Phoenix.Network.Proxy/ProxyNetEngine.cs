using System;
using System.Buffers;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Diagnostics;
using System.Net;
using System.Net.NetworkInformation;
using System.Net.Sockets;
using System.Threading;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Network.Extensions;
using Phoenix.Network.Profiling;
using Phoenix.Network.Protocol;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy.Sessions;
using Phoenix.Network.Sessions;
using Phoenix.Shared;
using Phoenix.Shared.Extensions;

namespace Phoenix.Network.Proxy
{
    public enum ProxyEndpoint
    {
        Client,
        Remote
    }

    public abstract class ProxyNetEngine<TSession>
        where TSession : ProxyNetSession, new()
    {
        private enum MsgHandlerErrorTolerancy
        {
            Disconnect,
            KeepConnected
        }

        private class DataRecvAsyncResult
        {
            public ProxyEndpoint Endpoint;
            public TSession Session;

            public DataRecvAsyncResult(ProxyEndpoint endpoint, TSession session)
            {
                this.Endpoint = endpoint;
                this.Session = session;
            }
        }


        private class DataSendAsyncResult
        {
            public ProxyEndpoint Endpoint;
            public TSession Session;
            public byte[] Buffer;
            public int Offset;
            public int Length;

            public DataSendAsyncResult(ProxyEndpoint endpoint, TSession session, byte[] buffer, int offset, int len)
            {
                this.Endpoint = endpoint;
                this.Session = session;
                this.Buffer = buffer;
                this.Offset = offset;
                this.Length = len;
            }
        }

        private class DataRecvArgsForMsgProcess
        {
            public ProxyEndpoint Source;
            public TSession Session;
            public byte[] Buffer;
            public int Count;

            public DataRecvArgsForMsgProcess(ProxyEndpoint source, TSession session, byte[] buffer, int count)
            {
                this.Source = source;
                this.Session = session;
                this.Buffer = buffer;
                this.Count = count;
            }
        }

        public int RefServerID { get; private set; }
        public bool IsRunning { get; private set; }
        public readonly ProxyNetConfig NetConfig;

        public NetSessionManager<TSession> SessionManager { get; private set; }
        public ProxyNetMsgHandlerManager<TSession> MsgHandlerManager { get; private set; }
        public NetTrafficMonitor TrafficMonitor { get; private set; }
        
        public MsgTrafficProfiler ClientMsgTrafficProfiler { get; private set; }
        public MsgTrafficProfiler RemoteMsgTrafficProfiler { get; private set; }

        public event Action<TSession> OnSessionDisconnected;

        public MsgTrafficProfiler GetMsgProfiler(ProxyEndpoint endpoint) =>
            endpoint == ProxyEndpoint.Client ? this.ClientMsgTrafficProfiler : this.RemoteMsgTrafficProfiler;

        private static ProxyEndpoint GetOppositeEndpoint(ProxyEndpoint endpoint) =>
            (endpoint == ProxyEndpoint.Client) ? ProxyEndpoint.Remote : ProxyEndpoint.Client;

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();
        private static readonly int SessionWorkerTaskCount = Environment.ProcessorCount * 2;
        private static readonly MsgHandlerErrorTolerancy HandlerErrorTolerancy = MsgHandlerErrorTolerancy.KeepConnected;

        private Socket _listener;
        
        private readonly CancellationTokenSource _cts;
        private IPEndPoint _remoteEndpoint;
        private Task _acceptorTask;
        private bool _isStarted;

        private Task[] _sessionTasks;
        private Task[] _sessionMsgProcessTasks;

        private ConcurrentQueue<TSession> _acceptedSessionQueue;
        private ConcurrentQueue<TSession>[] _sessionWorkQueues;
        private ConcurrentQueue<DataRecvArgsForMsgProcess>[] _sessionMsgProcessQueues;

        private Task _sessionTrafficMonitorTask;
        private ConcurrentDictionary<string, int> _connPerMinIpCountMap;
        private Task _connPerMinIpMonitorTask;

        public ProxyNetEngine(int refServerID, ProxyNetConfig netConfig)
        {
            this.RefServerID = refServerID;
            this.NetConfig = netConfig;
            _cts = new CancellationTokenSource();
            _acceptedSessionQueue = new ConcurrentQueue<TSession>();
            _sessionTasks = new Task[SessionWorkerTaskCount];
            _sessionMsgProcessTasks = new Task[SessionWorkerTaskCount];

            _sessionWorkQueues = new ConcurrentQueue<TSession>[SessionWorkerTaskCount];
            _sessionMsgProcessQueues = new ConcurrentQueue<DataRecvArgsForMsgProcess>[SessionWorkerTaskCount];

            //_bytePool = ArrayPool<byte>.Shared;

            for (int i = 0; i < SessionWorkerTaskCount; i++)
            {
                _sessionWorkQueues[i] = new ConcurrentQueue<TSession>();
                _sessionMsgProcessQueues[i] = new ConcurrentQueue<DataRecvArgsForMsgProcess>();
            }

            _connPerMinIpCountMap = new ConcurrentDictionary<string, int>();

            this.SessionManager = new NetSessionManager<TSession>(ProxySessionFactory.Shared);
            this.MsgHandlerManager = new ProxyNetMsgHandlerManager<TSession>();
            this.ClientMsgTrafficProfiler = new MsgTrafficProfiler();
            this.RemoteMsgTrafficProfiler = new MsgTrafficProfiler();
            this.TrafficMonitor = new NetTrafficMonitor();

            this.OnSessionDisconnected += (session) => { };

            this.SetupMsgHandlers();
        }

        public virtual bool Start()
        {
            if(!NetHelper.TryGetIpEndpoint(out IPEndPoint bindEndpoint, this.NetConfig.BindAddress, this.NetConfig.BindPort))
            {
                Logger.Fatal($"Failed to parse bind endpoint [{this.NetConfig.BindAddress}:{this.NetConfig.BindPort}.");

                this.Shutdown();
                return false;
            }

            if(!NetHelper.TryGetIpEndpoint(out IPEndPoint remoteEndpoint, this.NetConfig.RemoteAddress, this.NetConfig.RemotePort))
            {
                Logger.Fatal($"Failed to parse remote endpoint [{this.NetConfig.BindAddress}:{this.NetConfig.BindPort}.");

                this.Shutdown();
                return false;
            }

            _remoteEndpoint = remoteEndpoint;
            _listener = new Socket(AddressFamily.InterNetwork, SocketType.Stream, ProtocolType.Tcp);

            if(!NetHelper.TryBindAndStartListening(_listener, bindEndpoint, this.NetConfig.ListenerBacklog))
            {
                Logger.Fatal($"Failed to start socket listener on [{bindEndpoint}].");

                this.Shutdown();
                return false;
            }

            this.IsRunning = true;
    
            for(int i = 0; i < SessionWorkerTaskCount; i++)
            {
                using var sessTaskStartMre = new ManualResetEventSlim(initialState: false);
                using var msgProcessStartMre = new ManualResetEventSlim(initialState: false);

                int taskIndex = i;
                _sessionTasks[i] = Task.Factory.StartNew(
                    () => this.SessionTaskWorker(sessTaskStartMre, taskIndex),
                    _cts.Token, TaskCreationOptions.LongRunning, TaskScheduler.Default);

                sessTaskStartMre.Wait();

                _sessionMsgProcessTasks[i] = Task.Factory.StartNew(
                    () => this.SessionMsgProcessTaskWorker(msgProcessStartMre, taskIndex),
                    _cts.Token, TaskCreationOptions.LongRunning, TaskScheduler.Default);

                msgProcessStartMre.Wait();
            }

            //Start monitoring session traffic
            //Doubt we need to wait this one to start
            _sessionTrafficMonitorTask = Task.Factory.StartNew(
                () => this.SessionTrafficMonitorTaskWorker(),
                _cts.Token, TaskCreationOptions.LongRunning, TaskScheduler.Default);

            _connPerMinIpMonitorTask = Task.Factory.StartNew(
                () => this.ConnPerMinMonitorTaskWorker(),
                _cts.Token, TaskCreationOptions.LongRunning, TaskScheduler.Default
                );

            //Start accepting tcp connections here
            //Doubt we actually want to wait for the task to start here..
            _acceptorTask = Task.Factory.StartNew(
                () => this.BeginAcceptClient(), _cts.Token,
                TaskCreationOptions.LongRunning, TaskScheduler.Default);


            return true;
        }

    
        public void Shutdown()
        {
            _isStarted = false;
            _cts.Cancel();
        }

        private void SessionTaskWorker(ManualResetEventSlim startupMre, int taskIndex)
        {
            //Signal the task has started
            startupMre.Set();


            while(this.IsRunning)
            {
                while(_sessionWorkQueues[taskIndex].TryDequeue(out TSession session))
                {
                    Socket remote = session.GetSocket(ProxyEndpoint.Remote);
                    bool connected = NetHelper.ConnectWithTimeout(remote, _remoteEndpoint, this.NetConfig.RemoteConnTimeout);

                    if(!connected)
                    {
                        Logger.Warn($"Failed to connect to the remote endpoint [{_remoteEndpoint}].");
                        this.Disconnect(session);
                        continue;
                    }

                    //Flush sro protocol handshake data.
                    this.FlushOutgoing(ProxyEndpoint.Remote, session);
                    this.BeginReceiveFrom(ProxyEndpoint.Client, session);
                }
                Thread.Sleep(1);
            }
        }

        private void SessionMsgProcessTaskWorker(ManualResetEventSlim startupMre, int taskIndex)
        {
            startupMre.Set();

            while(this.IsRunning)
            {
                while (_sessionMsgProcessQueues[taskIndex].TryDequeue(out DataRecvArgsForMsgProcess item))
                {
                    IGameProtocol srcProtocol = item.Session.GetProtocol(item.Source);
                    ProxyEndpoint destEndpoint = GetOppositeEndpoint(item.Source);

                    //Logger.Info("receive from {0} count {1}", args.Endpoint, recvCount);
                    srcProtocol.Receive(item.Buffer, item.Count);
        

                    Queue<Message> messages = srcProtocol.TransferIncoming();

                    if (item.Source == ProxyEndpoint.Client)
                    {
                        if (!item.Session.IsFirstClientMsgReceived)
                        {
                            item.Session.IsFirstClientMsgReceived = true;
                            item.Session.TrafficMonitor.Start();
                        }

                        item.Session.TrafficMonitor.Report(
                            NetSessionTrafficMetricType.PacketsSentPerSec, messages.Count);

                        item.Session.TrafficMonitor.Report(
                            NetSessionTrafficMetricType.BytesSentPerSec, item.Count);
                    }

                    this.TrafficMonitor.ReportReceived(item.Count);

                    if(messages != null)
                        this.HandleMessages(item, messages);

                    //_bytePool.Return(item.Buffer);

                    this.FlushOutgoing(item.Source, item.Session);
                    this.FlushOutgoing(destEndpoint, item.Session);
                }
                Thread.Sleep(1);
            }
        }

        //[runs in _acceptorTask]
        private void BeginAcceptClient()
        {
            if (!this.IsRunning)
                return;

            try
            {
                _listener.BeginAccept(new AsyncCallback(OnClientAccepted), null);
            }
            catch(Exception ex)
            {
                Logger.Warn(ex, "Exception occoured while starting accept operation.");
            }
            finally
            {
                //Warning: recursive call, may overlap ?
            }
        }

        //[runs in _acceptorTask]
        private void OnClientAccepted(IAsyncResult iar)
        {
            if (!this.IsRunning)
                return;

            try
            {
                Socket client = _listener.EndAccept(iar);

                string clientIp = client.GetRemoteAddressString();

                if (_connPerMinIpCountMap.ContainsKey(clientIp))
                    ++_connPerMinIpCountMap[clientIp];
                else _connPerMinIpCountMap.TryAdd(clientIp, 1);

                bool gotConnCount = NetHelper.TryGetTcpConnCountByRemoteIpToLocalPort(
                    out int nConnCount,
                    clientIp,
                    this.NetConfig.BindPort,
                    TcpState.Established //TcpState.SynSent, TcpState.SynWait
                    );

                if(gotConnCount && nConnCount > this.NetConfig.MaxConnectionsPerIP)
                {
                    Logger.Warn("Max connections limit reached cur {0} > max {1} for {2}",
                        nConnCount, this.NetConfig.MaxConnectionsPerIP,
                        (client.RemoteEndPoint as IPEndPoint).Address);

                    client?.CloseNoThrow();
                    return;
                }

                Socket remote = new Socket(AddressFamily.InterNetwork, SocketType.Stream, ProtocolType.Tcp);


                client.NoDelay = true;
                remote.NoDelay = true;

                client.ReceiveBufferSize = 4096;
                client.SendBufferSize = 4096;
                remote.ReceiveBufferSize = 4096;
                remote.SendBufferSize = 4096;

           

                TSession session = SessionManager.CreateSession();
                session.Configure(client, remote, (dest, msg) => this.SendMessage(dest, session, msg));

                _sessionWorkQueues[session.ID % SessionWorkerTaskCount].Enqueue(session);
            }
            catch (Exception ex)
            {
               // Logger.Warn(ex, "Exception occoured while handling client accept callback.");
            }
            finally
            {
                if (this.IsRunning)
                    this.BeginAcceptClient();
            }
        }

        private void BeginReceiveFrom(ProxyEndpoint source, TSession session)
        {
            if (!this.IsRunning)
                return;

            var args = new DataRecvAsyncResult(source, session);

            try
            {
                Socket socket = session.GetSocket(source);

                socket.BeginReceive(session.GetBuffer(source), 0, ProxyNetSession.RecvBufferSize, SocketFlags.None,
                    new AsyncCallback(OnReceiveCompleted), args);
            }
            catch(Exception ex)
            {
                this.Disconnect(args.Session);
            }
        }

        private void OnReceiveCompleted(IAsyncResult iar)
        {
            if (!this.IsRunning)
                return;

            var args = iar.AsyncState as DataRecvAsyncResult;
            try
            {
                if(args != null)
                {
                 
                    Socket socket = args.Session.GetSocket(args.Endpoint);
                    int recvCount = socket.EndReceive(iar);


                    //if recv count != 0, start next receive operation
                    if (recvCount == 0)
                    {
                        this.Disconnect(args.Session);
                        return;
                    }

                    //TODO: Use ArrayPool<byte> ?
                    //Not using for now because not sure about sizes to allocate.
                    //byte[] buf = new byte[recvCount];

                    // byte[] buf = _bytePool.Rent(recvCount);

                    byte[] buf = new byte[recvCount];
                    //byte[] buf = _bytePool.Rent(recvCount);
                    Buffer.BlockCopy(args.Session.GetBuffer(args.Endpoint), 0, buf, 0, recvCount);

                    _sessionMsgProcessQueues[args.Session.ID % SessionWorkerTaskCount].Enqueue(
                        new DataRecvArgsForMsgProcess(
                            args.Endpoint,
                            args.Session,
                            buf,
                            recvCount)
                        );

                    this.BeginReceiveFrom(args.Endpoint, args.Session);
                }
            }
            catch(Exception ex)
            {
                this.Disconnect(args.Session);
            }
        }

        private void HandleMessages(DataRecvArgsForMsgProcess sourceInfo, Queue<Message> messages)
        {
            if (!this.IsRunning)
                return;

            if (messages.Count == 0)
                return;

            ProxyEndpoint dest = GetOppositeEndpoint(sourceInfo.Source);
            IGameProtocol destProtocol = sourceInfo.Session.GetProtocol(dest);

            while(messages.TryDequeue(out Message msg))
            {
                if (sourceInfo.Source == ProxyEndpoint.Client && msg.Length > 4096)
                {
                    Logger.Error("Someone trying to send msg over 4096 bytes ! CharName Addr {0}", sourceInfo.Session.RemoteAddress);
                    return;
                }

                ProxyMsgResult result = this.HandleMessage(sourceInfo, msg);

                if (result == ProxyMsgResult.PassThrough)
                {
                    //Logger.Info("SendMsg 0x{0:X}", msg.ID.Value);
                    destProtocol.Send(msg);
                    continue;
                }

                if (result == ProxyMsgResult.Block)
                {
                    continue;
                }

                if (result == ProxyMsgResult.Error)
                {
                    if (HandlerErrorTolerancy == MsgHandlerErrorTolerancy.Disconnect)
                    {
                        Logger.Warn("Session will be disconnected, because of ret error, MsgID = 0x{0:X}, Addr = {1}",
                            msg.ID.Value, sourceInfo.Session.RemoteAddress);

                        this.Disconnect(sourceInfo.Session);
                        break;
                    }

                    if (HandlerErrorTolerancy == MsgHandlerErrorTolerancy.KeepConnected)
                    {
                        continue;
                    }
                }

                if (result == ProxyMsgResult.Disconnect)
                {
                    this.Disconnect(sourceInfo.Session);
                    break;
                }
            }
        }

        private ProxyMsgResult HandleMessage(DataRecvArgsForMsgProcess sourceInfo, Message msg)
        {
            if (!this.IsRunning)
                return ProxyMsgResult.Error;

            if(sourceInfo.Source == ProxyEndpoint.Client && msg.Massive)
            {
                Logger.Warn($"Someone ({sourceInfo.Session.RemoteAddress}) trying to send c->s massive msg.");
                return ProxyMsgResult.Disconnect;
            }

            ProxyEndpoint destEndpoint = GetOppositeEndpoint(sourceInfo.Source);
            IGameProtocol sourceProtocol = sourceInfo.Session.GetProtocol(sourceInfo.Source);
            MsgTrafficProfiler msgProfiler = GetMsgProfiler(sourceInfo.Source);

          
            #region Special SRO protocol (SSA) cases that need to be handled

            //Handshake
            if(msg.ID == 0x5000 || msg.ID == 0x9000)
            {
                this.FlushOutgoing(sourceInfo.Source, sourceInfo.Session);
                this.FlushOutgoing(destEndpoint, sourceInfo.Session);
                return ProxyMsgResult.Block;
            }

            //Client module identity
            if(sourceInfo.Source == ProxyEndpoint.Client && msg.ID == 0x2001)
            {
                if(!sourceProtocol.HasAcceptedHandshake)
                {
                    Logger.Warn($"Someone trying to send identity before handshake accepted. Address [{sourceInfo.Session.RemoteAddress}].");
                    return ProxyMsgResult.Disconnect;
                }

                this.BeginReceiveFrom(ProxyEndpoint.Remote, sourceInfo.Session);

                return ProxyMsgResult.Block;
            }

            #endregion

            //For metering handler execution duration
            var watch = new Stopwatch();
            watch.Start();

            IProxyNetMsgHandler<TSession> handler = this.MsgHandlerManager.GetHandler(msg.ID);
            var handlerResult = ProxyMsgResult.Error;

            try
            {
                handlerResult = handler.Execute(sourceInfo.Source, sourceInfo.Session, msg);
            }
            catch(Exception ex)
            {
                Logger.Error(ex, $"Proxy failed to execute handler for [NetSrc {sourceInfo.Source}], msg id 0x{msg.ID}, Addr = {sourceInfo.Session.RemoteAddress}. " +
                    Environment.NewLine + msg.GetBytes().GetHexDump()
                    );
                return ProxyMsgResult.Error;
            }

            watch.Stop();


            msgProfiler.ReportHandled(msg.ID, (int)watch.ElapsedTicks);

            if(watch.ElapsedMilliseconds >= this.NetConfig.MsgHandlerExecTimeReportMs)
            {
                int elapsedMs = (int)watch.ElapsedMilliseconds;

                Logger.Warn(
                   "It took over {0} ({1}ms) to execute handler [src {2}, id {3}], RemoteAddress [{4}]",
                   NetConfig.MsgHandlerExecTimeReportMs, elapsedMs, sourceInfo.Source, msg.ID, sourceInfo.Session.RemoteAddress
                   );

                Logger.Warn("Begin lag-causing msg hex dump");
                Logger.Warn(Environment.NewLine + msg.GetBytes().GetHexDump() + Environment.NewLine);
                Logger.Warn("End lag-causing msg hex dump");
            }
            return handlerResult;
        }

        private void SendTo(ProxyEndpoint target, TSession session, byte[] buffer, int offset, int count)
        {
            if (!this.IsRunning)
                return;

            var args = new DataSendAsyncResult(target, session, buffer, offset, count);

            try
            {
                Socket socket = session.GetSocket(target);
                socket.BeginSend(buffer, offset, count, SocketFlags.None, new AsyncCallback(OnDataSent), args);
            }
            catch(Exception ex)
            {
                this.Disconnect(session);
            }
        }

        //Used for recursive send completion
        private void SendTo(DataSendAsyncResult args)
        {
            if (!this.IsRunning)
                return;

            try
            {
                Socket socket = args.Session.GetSocket(args.Endpoint);

                socket.BeginSend(
                    args.Buffer, args.Offset, args.Length - args.Offset,
                    SocketFlags.None,
                    new AsyncCallback(OnDataSent), args);
            }
            catch (Exception ex)
            {
                this.Disconnect(args.Session);
            }
        }

        private void OnDataSent(IAsyncResult iar)
        {
            if (!this.IsRunning)
                return;

            var args = iar.AsyncState as DataSendAsyncResult;

            try
            {
                if(args != null)
                {
                    Socket socket = args.Session.GetSocket(args.Endpoint);
                    int sentCount = socket.EndSend(iar);

                    args.Offset += sentCount;

                    if (args.Offset < args.Length)
                    {
                        Logger.Warn("Session #{0} still has data to be sent (offset = {1}, len = {2} remain = {3})",
                           args.Session.ID,
                           args.Offset,
                           args.Length,
                           args.Length - args.Offset);

                        this.SendTo(args);
                    }

                    this.TrafficMonitor.ReportSent(sentCount);
                }
            }
            catch(Exception ex)
            {
                this.Disconnect(args.Session);
            }
        }

        private void FlushOutgoing(ProxyEndpoint source, TSession session)
        {
            if (!this.IsRunning)
                return;

            ProxyEndpoint dest = GetOppositeEndpoint(source);
            IGameProtocol destProtocol = session.GetProtocol(dest);

            try
            {
                var outgoing = destProtocol.TransferOutgoing();

                foreach (var kvp in outgoing)
                {
                    //Logger.Info("sending data, buffer size = {0}", kvp.Key.Size);
                    SendTo(dest, session, kvp.Key.Buffer, kvp.Key.Offset, kvp.Key.Size);
                }
            }
            catch(Exception ex)
            {
                this.Disconnect(session);
            }
        }

        public void Disconnect(TSession session)
        {
            if (session.IsDisconnected)
                return;

            session.IsDisconnected = true;

            var actions = new Action[]
            {
                () => this.OnSessionDisconnected?.Invoke(session),
                () => session.TrafficMonitor.Stop(),
                () => session.GetSocket(ProxyEndpoint.Client).CloseNoThrow(),
                () => session.GetSocket(ProxyEndpoint.Remote).CloseNoThrow(),
                () => SessionManager.DestroySession(session.ID)
            };

            var executor = new SafeTryBlockExecutor(false, actions);
            executor.Execute();
        }

       

        public virtual void SendMessage(ProxyEndpoint dest, TSession session, Message msg)
        {
            if (!this.IsRunning)
                return;

            IGameProtocol destProtocol = session.GetProtocol(dest);

            try
            {
                const int AdhocMaxNonMassiveMsgLen = 4096;
                if(msg.Length > AdhocMaxNonMassiveMsgLen && !msg.Massive)
                {
                    Logger.Error("Trying to send non-massive msg with len > {0}, MsgID = 0x{1:X}, Size {2} Dest {3}. Message will be discarded !",
                       AdhocMaxNonMassiveMsgLen, msg.ID.Value, msg.Length, dest);
                    return;
                }

                destProtocol.Send(msg);

                this.FlushOutgoing(GetOppositeEndpoint(dest), session);
            }
            catch(Exception ex)
            {
                this.Disconnect(session);
            }
        }

        public int BroadcastMessage(Message msg)
        {
            int count = 0;

            if (!this.IsRunning)
                return count;


            ICollection<TSession> sessions = SessionManager.GetAllSessions();

            foreach(var session in sessions)
            {
                this.SendMessage(ProxyEndpoint.Client, session, msg);
                ++count;
            }

            return count;
        }

        private void SessionTrafficMonitorTaskWorker()
        {
            int maxPPS = NetConfig.MaxPacketsPerSec;
            int maxBPS = NetConfig.MaxBytesPerSec;

            while (this.IsRunning)
            {
                foreach (TSession session in SessionManager.GetAllSessions())
                {
                    try
                    {
                        long curPPS = session.TrafficMonitor.GetMetric(
                            NetSessionTrafficMetricType.PacketsSentPerSec
                            );

                        long curBPS = session.TrafficMonitor.GetMetric(
                            NetSessionTrafficMetricType.BytesSentPerSec
                            );

                        if (curPPS >= maxPPS)
                        {
                            Logger.Warn($"Session #{session.ID} PPS limit reached [{curPPS} >= {maxPPS}] Remote Address [{session.RemoteAddress}].");

                            if(this.NetConfig.BlockPpsBpsAbuser)
                            {
                                FirewallHelper.AddIpBlock(session.RemoteAddress);
                                Logger.Warn("Firewall rule added for {0} (high PPS)", session.RemoteAddress);
                            }

                            Disconnect(session);
                            continue;
                        }

                        if (curBPS >= maxBPS)
                        {
                            Logger.Warn($"Session #{session.ID} BPS limit reached [{curBPS} >= {maxBPS}] Remote Address [{session.RemoteAddress}].");

                            if (this.NetConfig.BlockPpsBpsAbuser)
                            {
                                FirewallHelper.AddIpBlock(session.RemoteAddress);
                                Logger.Warn("Firewall rule added for {0} (high BPS)", session.RemoteAddress);
                            }


                            Disconnect(session);
                            continue;
                        }
                    }
                    catch (Exception ex)
                    {
                        Logger.Error(ex, "Exception occoured on relay net engine session traffic monitor task.");
                    }
                }

                Thread.Sleep(1000);
            }
        }

        private void ConnPerMinMonitorTaskWorker()
        {
            while(this.IsRunning)
            {
                try
                {
                    foreach (KeyValuePair<string, int> kvp in _connPerMinIpCountMap)
                    {
                        if (kvp.Value >= this.NetConfig.MaxConnCountPerIpMinute)
                        {
                            Logger.Warn($"IP {kvp.Key} reached max conn per min limit ({kvp.Value} >  {this.NetConfig.MaxConnCountPerIpMinute})");
                            if (this.NetConfig.BlockMaxConnPerIpMinuteAbuser)
                            {
                                Logger.Warn($"IP {kvp.Key} will be blocked (CPM, {kvp.Value} > {this.NetConfig.MaxConnCountPerIpMinute})");
                                FirewallHelper.AddIpBlock(kvp.Key, this.NetConfig.BlockConnPerIpAbuserFwRuleName);
                            }
                        }
                    }

                    //Reset the conn count (because min passed)
                    _connPerMinIpCountMap.Clear();
                }
                catch(Exception ex)
                {
                    Logger.Error(ex, "Exception occoured on conn per min monitor task");
                }

                Thread.Sleep(60 * 1000);
            }
        }

        //It's ok to copy this one, wont be too many 
        public Dictionary<string, int> GetConnIpConnCountPerMinMap() => new Dictionary<string, int>(_connPerMinIpCountMap);

        protected abstract void SetupMsgHandlers();
    }
}