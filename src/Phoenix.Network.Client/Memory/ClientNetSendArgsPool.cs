using System;
using System.Collections.Concurrent;
using System.Net.Sockets;
using Phoenix.Network.Client.Memory.EventArgs;
using Phoenix.Network.Memory;
using Phoenix.Shared.Memory;

namespace Phoenix.Network.Client.Memory
{
    public class ClientNetSendArgsPool : INetEventArgsPool<ClientNetSendEventArgs>
    {
        private readonly EventHandler<SocketAsyncEventArgs> _completedEventHandler;
        private readonly ConcurrentQueue<ClientNetSendEventArgs> _pool;

        public ClientNetSendArgsPool(EventHandler<SocketAsyncEventArgs> completedHandler)
        {
            _completedEventHandler = completedHandler;
            _pool = new ConcurrentQueue<ClientNetSendEventArgs>();

            Metrics = new PoolMetricsProfiler();
        }

        #region INetEventArgsPool

        public PoolMetricsProfiler Metrics { get; private set; }

        public ClientNetSendEventArgs Take()
        {
            //We already have some event args in the pool that we can use.
            if (_pool.TryDequeue(out ClientNetSendEventArgs eventArgs))
            {
                Metrics.Update(PoolMetricsUpdateType.Increase, PoolMetricsType.ObjectsInUse, 1);
                return eventArgs;
            }

            //The pool is empty, or all the objects in it are i nuse - need to create new SAEA.
            eventArgs = new ClientNetSendEventArgs();
            eventArgs.Completed += _completedEventHandler;

            Metrics.Update(PoolMetricsUpdateType.Increase, PoolMetricsType.ObjectsInUse, 1);

            return eventArgs;
        }

        public void Return(ClientNetSendEventArgs args)
        {
            //No need to clean anything up, the args can and must be re-used.
            _pool.Enqueue(args);

            Metrics.Update(PoolMetricsUpdateType.Decrease, PoolMetricsType.ObjectsInUse, 1);
        }

        #endregion
    }
}
