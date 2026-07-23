using System;
using System.Buffers;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Diagnostics;
using System.Net;
using System.Net.Sockets;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Threading.Tasks.Dataflow;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Network.Client.Memory;
using Phoenix.Network.Client.Memory.EventArgs;
using Phoenix.Network.Client.Sessions;
using Phoenix.Network.Extensions;
using Phoenix.Network.Memory;
using Phoenix.Network.Memory.Mocks;
using Phoenix.Network.Profiling;
using Phoenix.Network.Protocol;
using Phoenix.Network.Protocol.Legacy;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Sessions;
using Phoenix.Shared;
using Phoenix.Shared.Memory;

namespace Phoenix.Network.Client
{
    public abstract class ClientNetEngine<TSession>
        where TSession : ClientNetSession, new()
    {
        #region Internal enums, records etc

        private enum NetIoEventType
        {
            Connect,
            Receive,
            Send
        }

        private record NetIoWorkItem
        {
            public NetIoEventType Type { get; init; }
            public NetEventArgs EventArgs { get; init; }

            //Just a "demo" for value-tuple assignment feature, not really necessary here.. more like 
            //a example haha.
            public NetIoWorkItem(NetIoEventType type, NetEventArgs eventArgs) =>
                (Type, EventArgs) = (type, eventArgs);
        }

        #endregion

        private const int ConnTimeoutPollIntervalMs = 100;

        private static readonly int DefaultDegreeOfParallelism = (Environment.ProcessorCount * 2);
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private readonly CancellationTokenSource _cts;
        private readonly INetEventArgsPool<ClientNetConnectEventArgs> _connectArgsPool;
        private readonly ClientNetReceiveArgsPool _receiveArgsPool;
        private readonly ClientNetSendArgsPool _sendArgsPool;
        private IPEndPoint _remoteEp;

        //TODO: Dataflow action block & related.
        private readonly ActionBlock<NetIoWorkItem> _netIoWorker;

        public string GetPoolMetrics()
        {
            string str = string.Format("Connect = {0}, Receive = {1}, Send = {2}",
               _connectArgsPool.Metrics.GetMetrics(PoolMetricsType.ObjectsInUse),
               _receiveArgsPool.Metrics.GetMetrics(PoolMetricsType.ObjectsInUse),
               _sendArgsPool.Metrics.GetMetrics(PoolMetricsType.ObjectsInUse)
               );

            return str;
        }

        protected ClientNetEngine(int refEngineID, ClientNetConfig netConfig)
        {
            RefEngineID = refEngineID;
            NetConfig = netConfig;

            _cts = new CancellationTokenSource();

            _connectArgsPool = new MockNetEventArgsPool<ClientNetConnectEventArgs>(
                (s, e) => PostNetIoEventToDataflow(NetIoEventType.Connect, e as NetEventArgs)
                );

            _receiveArgsPool = new ClientNetReceiveArgsPool(
                (s, e) => PostNetIoEventToDataflow(NetIoEventType.Receive, e as NetEventArgs), MemoryPool<byte>.Shared
                );

            _sendArgsPool = new ClientNetSendArgsPool(
                (s, e) => PostNetIoEventToDataflow(NetIoEventType.Send, e as NetEventArgs)
                );

            _netIoWorker = new ActionBlock<NetIoWorkItem>(
                HandleNetIoEvent,
                new ExecutionDataflowBlockOptions()
                {
                    CancellationToken = _cts.Token,
                    EnsureOrdered = true,
                    MaxDegreeOfParallelism = DefaultDegreeOfParallelism,
                    TaskScheduler = TaskScheduler.Default
                });

            TrafficMonitor = new NetTrafficMonitor();
            MsgTrafficProfiler = new MsgTrafficProfiler();
            SessionManager = new NetSessionManager<TSession>(ClientSessionFactory.Shared);
            MsgHandlerManager = new ClientNetMsgHandlerManager<TSession>();
            SocketPool = new MockNetSocketPool();
            OnSessionDisconnected += (session) => { };

            SetupMsgHandlers();
        }

        private ClientNetEngine()
        {

        }


        public int RefEngineID { get; }
        public bool IsRunning => !_cts.IsCancellationRequested;

        public NetTrafficMonitor TrafficMonitor { get; }
        public MsgTrafficProfiler MsgTrafficProfiler { get; }
        public NetSessionManager<TSession> SessionManager { get; }
        public ClientNetMsgHandlerManager<TSession> MsgHandlerManager { get; }
        public ClientNetConfig NetConfig { get; }
        public INetSocketPool SocketPool { get; }

        public event Action<TSession> OnSessionDisconnected;

        public bool Start()
        {
            if (!NetHelper.TryGetIpEndpoint(
                out _remoteEp, NetConfig.RemoteAddress, NetConfig.RemotePort)
                )
            {
                Shutdown();
                Logger.Fatal($"Failed to resolve remote host ({0})", NetConfig.RemoteAddress);
            }

            return true;
        }

        public void Shutdown()
        {
            _cts.Cancel();
            _netIoWorker.Complete();

            SessionManager.DestroyAllSessions();
            MsgTrafficProfiler.Reset();
        }

        public TSession StartConnect(ManualResetEventSlim connectOpCompletedMre = null)
        {
            Socket socket = SocketPool.Take();
            Debug.Assert(socket != null, "Could not obtain socket from pool.");

            ClientNetConnectEventArgs connectArgs = _connectArgsPool.Take();
            Debug.Assert(connectArgs != null, "Could not obtain connect event args from pool.");

            //socket.NoDelay = true;
            //socket.Blocking = false;

            //NOTE: SessionCreated will be fired right after the CreateSession() call.
            TSession session = SessionManager.CreateSession();

            //Configure the connect event args.
            connectArgs.Session = session;
            connectArgs.RemoteEndPoint = _remoteEp;

            //Do some magic here :)
            connectArgs.CancellationToken = new CancellationTokenSource();
            connectArgs.CancellationToken.CancelAfter(this.NetConfig.ConnTimeoutMs);
            connectArgs.CancellationToken.Token.Register(() => this.OnConnectTimeout(connectArgs, session));
            connectArgs.ConnectOpCompletedMre = connectOpCompletedMre;

            //Configure the session.
            session.Configure(
                socket, 
                (msg) => this.SendMessage(session, msg), 
                this.NetConfig.Identity
                );

            try
            {
                //The operation will be completed asynchronously.
                if (socket.ConnectAsync(connectArgs))
                    return session;

                //The operation has been completed synchronously.
                PostNetIoEventToDataflow(NetIoEventType.Connect, connectArgs);
            }
            catch
            {
                _connectArgsPool.Return(connectArgs);

                Disconnect(session);
            }

            return session;
        }

        public void SendMessage(TSession session, Message msg, bool flush = true)
        {
            try
            {
                session.Protocol.Send(msg);
                if (!flush)
                    return;

                FlushOutgoing(session);
            }
            catch
            {
                Disconnect(session);
            }
        }

        public void Disconnect(TSession session)
        {
            if (session.IsDisconnected)
                return;


            //Set the session state to disconnected right away.
            session.IsDisconnected = true;
            session.IsConnected = false;

            var actions = new Action[]
            {
                () => SocketPool.Return(session.Socket),
                () => session.Protocol.Cleanup(),
                () => OnSessionDisconnected(session),
                () => SessionManager.DestroySession(session.ID)
            };

            var executor = new SafeTryBlockExecutor(false, actions);
            executor.Execute();
        }

        private void PostNetIoEventToDataflow(NetIoEventType type, NetEventArgs e) =>
            _netIoWorker.Post(new NetIoWorkItem(type, e));

        private void OnConnectTimeout(ClientNetConnectEventArgs ea, TSession session)
        {
            Logger.Error(
                $"Timeout occoured while attempting to connect to remote host [{_remoteEp.Address}:{_remoteEp.Port}]."
                );

            Socket.CancelConnectAsync(ea);

            //Signal that the connection connect operation completed (timed out, in this case)
            //to user code.
            ea.ConnectOpCompletedMre?.Set();

            //Dispose the connect cancellation token itself
            ea.CancellationToken?.Dispose();

            _connectArgsPool.Return(ea);

            //Do cleanup.
            Disconnect(session);
        }

        #region Abstract methods etc

        protected abstract void SetupMsgHandlers();

        #endregion

        #region Net IO dispatchers

        //Dataflow.
        private void HandleNetIoEvent(NetIoWorkItem obj)
        {
            switch (obj.Type)
            {
                case NetIoEventType.Connect:
                    HandleNetIoConnectCompleted(obj.EventArgs as ClientNetConnectEventArgs);
                    break;
                case NetIoEventType.Receive:
                    HandleNetIoReceiveCompleted(obj.EventArgs as ClientNetReceiveEventArgs);
                    break;
                case NetIoEventType.Send:
                    HandleNetIoSendCompleted(obj.EventArgs as ClientNetSendEventArgs);
                    break;
            }
        }

        private void HandleNetIoConnectCompleted(ClientNetConnectEventArgs args)
        {
            var session = args.Session as TSession;

            Socket socket = session.Socket;

            if (args.SocketError != SocketError.Success)
            {
                //Signal that the connect IO operation has completed.
                args.ConnectOpCompletedMre?.Set();

                //Connect cancellation token needs to be disposed, since 
                //connection succeeded
                args.CancellationToken?.Dispose();

                _connectArgsPool.Return(args);

                Disconnect(session);
                return;
            }

            try
            {
                session.IsConnected = true;

                //Signal that the connect IO operation has completed.
                args.ConnectOpCompletedMre?.Set();

                //Connect cancellation token needs to be disposed, since 
                //connection succeeded
                args.CancellationToken?.Dispose();

                //Handshake.
                FlushOutgoing(session);

                //Start receiving data from the socket (from server).
                Receive(session);
            }
            catch
            {
                Disconnect(session);
            }

            _connectArgsPool.Return(args);
        }

        private void HandleNetIoReceiveCompleted(ClientNetReceiveEventArgs args)
        {
            var session = args.Session as TSession;

            if (args.SocketError != SocketError.Success)
            {
                _receiveArgsPool.Return(args);
                Disconnect(session);
                return;
            }

            //This is a signal that the connection is broken.
            if (args.BytesTransferred == 0)
            {
                _receiveArgsPool.Return(args);
                Disconnect(session);
                return;
            }

            //Report traffic metrics to global traffic monitor.
            TrafficMonitor.ReportReceived(args.BytesTransferred);

            IGameProtocol protocol = session.Protocol;

            //We want to dispose them all if exception occours.
            Queue<Message> msgs = null;

            try
            {
                Memory<byte> receivedSegment = args.MemoryBuffer.Slice(
                    0, args.BytesTransferred
                    );

                protocol.Receive(receivedSegment);

                msgs = protocol.TransferIncoming();

                if (msgs != default)
                    this.HandleMessages(session, msgs);

                FlushOutgoing(session);

                Receive(session);

            }
            catch
            {
                //msgs?.ForEach(msg => msg.Dispose());
                Disconnect(session);
            }

            _receiveArgsPool.Return(args);
        }

      

        private void HandleNetIoSendCompleted(ClientNetSendEventArgs args)
        {
            var session = args.Session as TSession;

            if (args.SocketError != SocketError.Success)
            {
                _sendArgsPool.Return(args);
                Disconnect(session);

                return;
            }

            TrafficMonitor.ReportSent(args.BytesTransferred);
            args.RemainSend -= args.BytesTransferred;

            try
            {
                if (args.RemainSend > 0)
                {
                    int startOffset = (args.MemoryBuffer.Length - args.RemainSend);

                    Memory<byte> remainData = args.MemoryBuffer.Slice(
                        startOffset, args.RemainSend
                        );

                    Send(session, remainData);
                }
            }
            catch
            {
                Disconnect(session);
            }

            _sendArgsPool.Return(args);
        }

        #endregion

        private void Receive(TSession session)
        {
            ClientNetReceiveEventArgs receiveArgs = _receiveArgsPool.Take();
            Debug.Assert(receiveArgs != null, "Failed to obtain receive event args from pool.");

            //Configure the event args.
            receiveArgs.Session = session;

            try
            {
                //The operation will be completed asynchronously.
                if (session.Socket.ReceiveAsync(receiveArgs))
                    return;

                //The operation has been completed synchronously.
                PostNetIoEventToDataflow(NetIoEventType.Receive, receiveArgs);
            }
            catch
            {
                _receiveArgsPool.Return(receiveArgs);
                Disconnect(session);
            }
        }

        private void Send(TSession session, Memory<byte> memory)
        {
            ClientNetSendEventArgs sendArgs = _sendArgsPool.Take();

            //Configure the event args.
            sendArgs.Session = session;
            sendArgs.SetBuffer(memory);
            sendArgs.RemainSend = memory.Length;

            try
            {
                //The operation will be completed asynchronously.
                if (session.Socket.SendAsync(sendArgs))
                    return;

                //The operation will be completed synchronously.
                PostNetIoEventToDataflow(NetIoEventType.Send, sendArgs);
            }
            catch
            {
                _sendArgsPool.Return(sendArgs);
                Disconnect(session);
            }
        }

        private void FlushOutgoing(TSession session)
        {
            try
            {
                List<KeyValuePair<TransferBuffer, Message>> outgoing = session.Protocol.TransferOutgoing();
                foreach (var kvp in outgoing)
                    Send(session, kvp.Key.Buffer);
            }
            catch
            {
                Disconnect(session);
            }
        }

        private ClientMsgHandlerResult TryExecuteMsgHandler(IClientNetMsgHandler<TSession> handler, TSession session, Message msg)
        {
            var result = ClientMsgHandlerResult.Error;
            try
            {
                result = handler.ExecuteAsync(session, msg).GetAwaiter().GetResult();
            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Client net failed to execute handler for msg id 0x{msg.ID}, Addr = {session.RemoteAddress}.");
                Disconnect(session);
            }
            return result;
        }

        private ClientMsgHandlerResult HandleMessage(TSession session, Message msg)
        {
            ClientMsgHandlerResult result;

            #region Special SRO protcol core cases

            if (msg.ID == 0x5000 || msg.ID == 0x9000)
            {
                FlushOutgoing(session);
                return result = ClientMsgHandlerResult.Handled;
            }

            #endregion

            IClientNetMsgHandler<TSession> handler = MsgHandlerManager.GetHandler(msg.ID);
            return result = TryExecuteMsgHandler(handler, session, msg);
        }

        private void HandleMessages(TSession session, Queue<Message> msgs)
        {
            while (msgs.TryDequeue(out Message msg))
            {
                ClientMsgHandlerResult result = HandleMessage(session, msg);

                //Nothing to do.. all good :)
                if (result == ClientMsgHandlerResult.Handled)
                    continue;

                if (result == ClientMsgHandlerResult.Error)
                {
                    Logger.Warn("Session will be disconnected, because of ret error, MsgID = 0x{0:X}, Addr = {1}",
                           msg.ID.Value, session.RemoteAddress);
                    //msgs.ForEach(msg => msg.Dispose());

                    Disconnect(session);
                    break;
                }

                if (result == ClientMsgHandlerResult.Disconnect)
                {
                    //Logger.Warn("Session will be disconnected, because of ret dc, MsgID = 0x{0:X}, Addr = {1}",
                    //    msg.ID.Value, session.RemoteAddress);
                    //msgs.ForEach(msg => msg.Dispose());
                    Disconnect(session);
                    break;
                }
            }
        }


    }
}
