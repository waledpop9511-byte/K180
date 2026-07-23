using System.Buffers;
using System.Diagnostics;
using System.Net;
using System.Net.Sockets;
using System.Threading.Tasks.Dataflow;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Network.Memory;
using Phoenix.Network.Memory.EventArgs;
using Phoenix.Network.Memory.Mocks;
using Phoenix.Network.Profiling;
using Phoenix.Network.Protocol;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Server.Memory;
using Phoenix.Network.Server.Memory.EventArgs;
using Phoenix.Network.Server.Sessions;
using Phoenix.Network.Sessions;
using Phoenix.Shared;
using Phoenix.Shared.Extensions;
using Phoenix.Shared.Memory;

namespace Phoenix.Network.Server
{
    public abstract class ServerNetEngine<TSession>
        where TSession : ServerNetSession, new()
    {
        private enum NetIoEventType
        {
            Accept,
            Receive,
            Send
        }

        private record NetIoWorkItem
        {
            public NetIoEventType Type { get; init; }
            public NetEventArgs EventArgs { get; init; }

            public NetIoWorkItem(NetIoEventType type, NetEventArgs eventArgs)
            {
                Type = type;
                EventArgs = eventArgs;
            }
        }


        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();
        private static readonly int DefaultDegreeOfParallelism = Environment.ProcessorCount;


        private readonly CancellationTokenSource _cts;

        private INetEventArgsPool<NetAcceptEventArgs> _acceptArgsPool;
        private ServerNetReceiveArgsPool _receiveArgsPool;
        private ServerNetSendArgsPool _sendArgsPool;
        private ActionBlock<NetIoWorkItem> _netIoWorker;
        private Socket _listenerSocket;

        //Must be unique
        public int RefServerID { get; private set; }
        public bool IsRunning => !_cts.IsCancellationRequested;

        public NetTrafficMonitor TrafficMonitor { get; private set; }
        public NetSessionManager<TSession> SessionManager { get; private set; }
        public ServerNetMsgHandlerManager<TSession> MsgHandlerManager { get; private set; }
        public ServerNetConfig NetConfig { get; private set; }
        public INetSocketPool SocketPool { get; private set; }



        public event Action<TSession> OnSessionDisconnected;

        public string GetPoolMetrics()
        {
            string str = string.Format("Accept = {0}, Receive = {1}, Send = {2}",
               _acceptArgsPool.Metrics.GetMetrics(PoolMetricsType.ObjectsInUse),
               _receiveArgsPool.Metrics.GetMetrics(PoolMetricsType.ObjectsInUse),
               _sendArgsPool.Metrics.GetMetrics(PoolMetricsType.ObjectsInUse)
               );

            return str;
        }

        public ServerNetEngine(int refServerID, ServerNetConfig netConfig)
        {
            RefServerID = refServerID;
            NetConfig = netConfig;

            _cts = new CancellationTokenSource();

            _acceptArgsPool = new MockNetEventArgsPool<NetAcceptEventArgs>(
              (s, e) => PostNetIoEventToDataflow(NetIoEventType.Accept, e as NetEventArgs)
              );

            _receiveArgsPool = new ServerNetReceiveArgsPool(
                (s, e) => PostNetIoEventToDataflow(NetIoEventType.Receive, e as NetEventArgs),
                MemoryPool<byte>.Shared
                );

            _sendArgsPool = new ServerNetSendArgsPool(
                (s, e) => PostNetIoEventToDataflow(NetIoEventType.Send, e as NetEventArgs)
                );

            _netIoWorker = new ActionBlock<NetIoWorkItem>(
                HandleNetIoEvent,
                new ExecutionDataflowBlockOptions()
                {
                    CancellationToken = _cts.Token,
                    EnsureOrdered = true,
                    MaxDegreeOfParallelism = DefaultDegreeOfParallelism,
                    TaskScheduler = TaskScheduler.Default,
                });

            TrafficMonitor = new NetTrafficMonitor();
            SessionManager = new NetSessionManager<TSession>(ServerNetSessionFactory.Shared);
            MsgHandlerManager = new ServerNetMsgHandlerManager<TSession>();
            SocketPool = new MockNetSocketPool();

            OnSessionDisconnected += (session) => { };

            SetupMsgHandlers();
        }

        public virtual bool Start()
        {
            if (!NetHelper.TryGetIpEndpoint(
               out IPEndPoint bindPoint, NetConfig.BindAddress, NetConfig.BindPort)
               )
            {
                Shutdown();

                Logger.Fatal($"Failed to bind on [{bindPoint}].");
                return false;
            }

            _listenerSocket = SocketPool.Take();

            if (!NetHelper.TryBindAndStartListening(
                _listenerSocket, bindPoint, NetConfig.ListenerBacklog
                ))
            {
                Shutdown();

                Logger.Fatal($"Failed to start socket listener on [{bindPoint}].");
                return false;
            }

            //Start the first accept IOp. 
            //Note that it's not yet running in the dataflow action block.
            Accept();

            return true;
        }

        public virtual void Shutdown()
        {
            _cts.Cancel();
            _netIoWorker.Complete();

            SocketPool.Return(_listenerSocket);

            SessionManager.DestroyAllSessions();

        }

        private void PostNetIoEventToDataflow(NetIoEventType type, NetEventArgs e)
        {
            _netIoWorker.Post(new NetIoWorkItem(type, e));
        }

        private void HandleNetIoEvent(NetIoWorkItem obj)
        {
            switch (obj.Type)
            {
                case NetIoEventType.Accept:
                    HandleNetIoAcceptCompleted(obj.EventArgs as NetAcceptEventArgs);
                    break;
                case NetIoEventType.Receive:
                    HandleNetIoReceiveCompleted(obj.EventArgs as ServerNetReceiveEventArgs);
                    break;
                case NetIoEventType.Send:
                    HandleNetIoSendCompleted(obj.EventArgs as ServerNetSendEventArgs);
                    break;

                default:
                    Logger.Error($"Unknown net IO event type [{obj.Type}].");
                    break;
            }
        }


        private void HandleNetIoAcceptCompleted(NetAcceptEventArgs args)
        {
            if (args.SocketError != SocketError.Success)
            {
                SocketPool.Return(args.AcceptSocket);
                Accept();
                return;
            }

            if (SessionManager.SessionCount >= NetConfig.MaxConnections)
            {
                SocketPool.Return(args.AcceptSocket);
                Accept();
                return;
            }

            try
            {
                //Ready to configure the session.

                TSession session = SessionManager.CreateSession();
                session.Configure(args.AcceptSocket, (msg) => SendMessage(session, msg));

                FlushOutgoing(session);
                Receive(session);
            }
            catch (Exception ex)
            {
                SocketPool.Return(args.AcceptSocket);
            }

            //Return the args,  but not the socket. It's used by the session.
            _acceptArgsPool.Return(args);

            Accept();
        }

        private void HandleNetIoReceiveCompleted(ServerNetReceiveEventArgs args)
        {
            var session = args.Session as TSession;

            //If error occoured on recv operation.
            if (args.SocketError != SocketError.Success)
            {
                _receiveArgsPool.Return(args);
                Disconnect(session);
                return;
            }

            //This is also a signal that connection is broken.
            if (args.BytesTransferred == 0)
            {
                _receiveArgsPool.Return(args);
                Disconnect(session);
                return;
            }


            //Report traffic metrics to global traffic monitor.
            TrafficMonitor.ReportReceived(args.BytesTransferred);

            /*
            //Report bytes sent to session traffic monitor.
            //Count of bytes received from client is the count of bytes that
            //could be sent to the module.
            if (args.Source == ProxyEndpoint.Client)
            {
                session.TrafficMonitor.Report(
                    NetSessionTrafficMetricType.BytesSentPerSec, args.BytesTransferred
                    );
            }
            */

            IGameProtocol protocol = session.GetProtocol();

            //We want to dispose them all on exception, *just in case*.
            Queue<Message> msgs = null;

            try
            {
                Memory<byte> receivedSegment = args.MemoryBuffer.Slice(
                   0, args.BytesTransferred
                   );

                protocol.Receive(receivedSegment);

                msgs = protocol.TransferIncoming();

                if(msgs != null)
                    HandleMessages(session, msgs);

                //Flush any outgoing messages that were enqueued for sending by executed handlers.
                FlushOutgoing(session);

                Receive(session);
            }
            catch (Exception ex)
            {
                //msgs?.ForEach(msg => msg.Dispose());
                Disconnect(session);

                //Logger.Error(ex, "Exception occoured while handling recv event completion.");
            }

            _receiveArgsPool.Return(args);
        }

        private ServerMsgHandlerResult HandleMessage(TSession session, Message msg)
        {
            ServerMsgHandlerResult result;

            IGameProtocol protocol = session.GetProtocol();
            var watch = new Stopwatch();

            #region Normal message handlers

            watch.Start();
            IServerNetMsgHandler<TSession> handler = MsgHandlerManager.GetHandler(msg.ID);
            result = TryExecuteMsgHandler(handler, session, msg);
            watch.Stop();

            if (watch.ElapsedMilliseconds >= NetConfig.MsgHandlerExecTimeReportMs)
            {
                int elapsedMs = (int)watch.Elapsed.TotalMilliseconds;

                Logger.Warn(
                   "It took over {0} ({1}ms) to execute handler [id {2}], RemoteAddress [{3}]",
                   NetConfig.MsgHandlerExecTimeReportMs, elapsedMs, msg.ID, session.RemoteAddress
                   );

                Logger.Warn("Begin lag-causing msg hex dump");
                Logger.Warn(Environment.NewLine + msg.GetBytes().GetHexDump() + Environment.NewLine);
                Logger.Warn("End lag-causing msg hex dump");

            }

            watch.Reset();

            #endregion

            return result;
        }

        private void HandleMessages(TSession session, Queue<Message> msgs)
        {
            IGameProtocol protocol = session.GetProtocol();

            while(msgs.TryDequeue(out Message msg))
            {
                ServerMsgHandlerResult result = HandleMessage(session, msg);

                switch (result)
                {
                    case ServerMsgHandlerResult.Handled:
                        break;
                    case ServerMsgHandlerResult.Error:
                        Logger.Warn("Session will be disconnected, because of ret error, MsgID = 0x{0:X}, Addr = {1}",
                           msg.ID.Value, session.RemoteAddress);
                       // msgs.ForEach(msg => msg.Dispose());
                        Disconnect(session);
                        break;
                    case ServerMsgHandlerResult.Disconnect:
                        //Logger.Warn("Session will be disconnected, because of ret dc, MsgID = 0x{0:X}, Addr = {1}",
                        //   msg.ID.Value, session.RemoteAddress);
                        //msgs.ForEach(msg => msg.Dispose());
                        Disconnect(session);
                        break;
                }
            }
        }

        private void FlushOutgoing(TSession session)
        {
            IGameProtocol protocol = session.GetProtocol();
            try
            {
                var outgoing = protocol.TransferOutgoing();

                foreach (var kvp in outgoing)
                {
                    Memory<byte> memory = kvp.Key.Buffer.AsMemory().
                        Slice(0, kvp.Key.Size);

                    Send(session, memory);
                }
            }
            catch (Exception ex)
            {
                Disconnect(session);
            }
        }

        private ServerMsgHandlerResult TryExecuteMsgHandler(IServerNetMsgHandler<TSession> handler, TSession session, Message msg)
        {
            var result = ServerMsgHandlerResult.Error;

            try
            {
                result = handler.ExecuteAsync(session, msg).GetAwaiter().GetResult();
            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Server failed to execute handler for msg id 0x{msg.ID}, Addr = {session.RemoteAddress}.");
                Disconnect(session);
            }

            return result;
        }



        private void HandleNetIoSendCompleted(ServerNetSendEventArgs args)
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
                    Logger.Trace($"Still have data to be sent. Remain = [{args.RemainSend}].");

                    int startOffset = (args.MemoryBuffer.Length - args.RemainSend);

                    Memory<byte> remainData = args.MemoryBuffer.Slice(
                        startOffset, args.RemainSend
                        );

                    //This one is sometimes not completing instantly, so the data @ send args pool
                    //could be re-obtained hmm?!
                    Send(session, remainData);
                }
                else
                {
                    _sendArgsPool.Return(args);
                }
            }
            catch (Exception ex)
            {
                _sendArgsPool.Return(args);
                //Console.Title = _sendArgsPool.Metrics.GetMetrics(Shared.Memory.PoolMetricsType.ObjectsInUse).ToString();
                Disconnect(session);
            }
        }

        private void Accept()
        {
            NetAcceptEventArgs acceptArgs = _acceptArgsPool.Take();
            Debug.Assert(acceptArgs != null, "Could not obtain accept event args from pool.");

            Socket socket = SocketPool.Take();
            socket.NoDelay = true;
            socket.Blocking = false;

            Debug.Assert(socket != null, "Could not obtain socket from pool.");

            //Configure the event args.
            acceptArgs.AcceptSocket = socket;

            try
            {
                //The operation will be completed asynchronously.
                if (_listenerSocket.AcceptAsync(acceptArgs))
                    return;

                //The operation is completed synchronously, the Completed
                //event wont be fired by SocketAsyncEventArgs, so need to create new 
                //dataflow work item.
                PostNetIoEventToDataflow(NetIoEventType.Accept, acceptArgs);

            }
            catch (Exception ex)
            {
                _acceptArgsPool.Return(acceptArgs);
                SocketPool.Return(socket);


                //NOTE: Not really sure about this one. Need to test.
                //if (this.IsRunning)
                Accept();
            }
        }

        private void Receive(TSession session)
        {
            ServerNetReceiveEventArgs receiveArgs = _receiveArgsPool.Take();

            //Configure the event args.
            receiveArgs.Session = session;

            try
            {
                //The operation will be completed asynchronously.
                if (session.Socket.ReceiveAsync(receiveArgs))
                    return;

                //The operation is completed synchronously, the Completed
                //event wont be fired by SocketAsyncEventArgs, so need to create new 
                //dataflow work item.
                PostNetIoEventToDataflow(NetIoEventType.Receive, receiveArgs);
            }
            catch (Exception ex)
            {
                _receiveArgsPool.Return(receiveArgs);
                Disconnect(session);
            }
        }
        private void Send(TSession session, Memory<byte> memory)
        {
            ServerNetSendEventArgs sendArgs = _sendArgsPool.Take();

            sendArgs.Session = session;
            sendArgs.SetBuffer(memory);
            sendArgs.RemainSend = memory.Length;

            try
            {
                //The operation will be completed asynchronously.
                if (session.Socket.SendAsync(sendArgs))
                    return;

                PostNetIoEventToDataflow(NetIoEventType.Send, sendArgs);
            }
            catch (Exception ex)
            {
                _sendArgsPool.Return(sendArgs);
                Disconnect(session);
            }
        }

        public virtual void SendMessage(TSession session, Message msg)
        {
            IGameProtocol protocol = session.GetProtocol();
            try
            {
                protocol.Send(msg);

                FlushOutgoing(session);
            }
            catch (Exception ex)
            {
                Disconnect(session);
            }
        }

        public virtual void Disconnect(TSession session)
        {
            if (session.IsDisconnected)
                return;

            session.IsDisconnected = true;

            var actions = new Action[]
            {
                () => SocketPool.Return(session.Socket),
                () => session.GetProtocol().Cleanup(),
                () => OnSessionDisconnected(session),
                () => SessionManager.DestroySession(session.ID)
            };

            var executor = new SafeTryBlockExecutor(false, actions);
            executor.Execute();
        }

        public virtual int BroadcastMessage(Message msg)
        {
            int count = 0;
            ICollection<TSession> sessions = SessionManager.GetAllSessions();

            foreach (TSession session in sessions)
            {
                try
                {
                    SendMessage(session, msg);
                    ++count;
                }
                catch (Exception ex)
                {
                    Logger.Warn("Exception on BroadcastMessage(), MsgID = 0x{0:X}, Ex = {1}, Addr = {2}",
                        msg.ID.Value, ex.ToString(), session.RemoteAddress);

                    Disconnect(session);
                }
            }

            return count;
        }

        protected abstract void SetupMsgHandlers();
    }
}
