using System.Collections.Concurrent;
using System.Net.Sockets;
using Phoenix.Network.Memory;
using Phoenix.Network.Server.Memory.EventArgs;
using Phoenix.Shared.Memory;

namespace Phoenix.Network.Server.Memory
{
    public class ServerNetSendArgsPool : INetEventArgsPool<ServerNetSendEventArgs>
    {
        private readonly EventHandler<SocketAsyncEventArgs> _completedEventHandler;

        private readonly ConcurrentQueue<ServerNetSendEventArgs> _pool;

        public ServerNetSendArgsPool(EventHandler<SocketAsyncEventArgs> completedHandler)
        {
            _completedEventHandler = completedHandler;
            _pool = new();
            Metrics = new();
        }

        #region INetEventArgsPool

        public PoolMetricsProfiler Metrics { get; private set; }

        public ServerNetSendEventArgs Take()
        {
            //We already have some event args in the pool that we can use.
            if (_pool.TryDequeue(out ServerNetSendEventArgs eventArgs))
            {
                Metrics.Update(PoolMetricsUpdateType.Increase, PoolMetricsType.ObjectsInUse, 1);
                return eventArgs;
            }

            //The pool is empty, or all the objects in it are in use - need to create new saea.
            eventArgs = new ServerNetSendEventArgs();
            eventArgs.Completed += _completedEventHandler;

            Metrics.Update(PoolMetricsUpdateType.Increase, PoolMetricsType.ObjectsInUse, 1);

            return eventArgs;
        }

        public void Return(ServerNetSendEventArgs args)
        {
            //No need to clean anything up, the args can and must be re-used.
            _pool.Enqueue(args);

            Metrics.Update(PoolMetricsUpdateType.Decrease, PoolMetricsType.ObjectsInUse, 1);
        }

        #endregion
    }
}
