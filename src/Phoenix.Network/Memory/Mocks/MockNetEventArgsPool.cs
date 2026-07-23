using System;
using System.Net.Sockets;
using Phoenix.Shared.Memory;

namespace Phoenix.Network.Memory.Mocks
{
    public class MockNetEventArgsPool<TEventArgs> : INetEventArgsPool<TEventArgs>
        where TEventArgs : NetEventArgs, new()
    {
        private readonly EventHandler<SocketAsyncEventArgs> _completedEventHandler;

        public PoolMetricsProfiler Metrics { get; private set; }

        public MockNetEventArgsPool(EventHandler<SocketAsyncEventArgs> completedHandler)
        {
            _completedEventHandler = completedHandler;
            this.Metrics = new PoolMetricsProfiler();

        }

        public TEventArgs Take()
        {
            var eventArgs = new TEventArgs();
            eventArgs.Completed += _completedEventHandler;
            this.Metrics.Update(PoolMetricsUpdateType.Increase, PoolMetricsType.ObjectsInUse, 1);
            return eventArgs;
        }

        public void Return(TEventArgs eventArgs)
        {
            eventArgs.Completed -= _completedEventHandler;
            eventArgs.Dispose();
            this.Metrics.Update(PoolMetricsUpdateType.Decrease, PoolMetricsType.ObjectsInUse, 1);
        }
    }
}
