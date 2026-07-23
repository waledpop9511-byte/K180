using System;
using System.Buffers;
using System.Collections.Concurrent;
using System.Net.Sockets;
using NLog;
using Phoenix.Network.Client.Memory.EventArgs;
using Phoenix.Network.Memory;
using Phoenix.Shared.Memory;

namespace Phoenix.Network.Client.Memory
{
    public class ClientNetReceiveArgsPool : INetEventArgsPool<ClientNetReceiveEventArgs>
    {
        private const int BufferMinSize = 4096;
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private readonly EventHandler<SocketAsyncEventArgs> _completedEventHandler;
        private readonly MemoryPool<byte> _memPool;

        private readonly ConcurrentQueue<ClientNetReceiveEventArgs> _pool;

        public ClientNetReceiveArgsPool(EventHandler<SocketAsyncEventArgs> completedHandler, MemoryPool<byte> memPool)
        {
            _completedEventHandler = completedHandler;
            _memPool = memPool;
            _pool = new ConcurrentQueue<ClientNetReceiveEventArgs>();

            Metrics = new PoolMetricsProfiler();
        }

        #region INetEventArgsPool

        public PoolMetricsProfiler Metrics { get; private set; }

        public ClientNetReceiveEventArgs Take()
        {
            //We already have some event args in the pool that we can use.
            if (_pool.TryDequeue(out ClientNetReceiveEventArgs eventArgs))
            {
                Metrics.Update(PoolMetricsUpdateType.Increase, PoolMetricsType.ObjectsInUse, 1);
                return eventArgs;
            }

            //The pool is empty, or all the objects in it are in use - need to create new SAEA.
            IMemoryOwner<byte> memOwner = _memPool.Rent(BufferMinSize);

            eventArgs = new ClientNetReceiveEventArgs();
            eventArgs.MemoryOwner = memOwner;
            eventArgs.SetBuffer(memOwner.Memory);
            eventArgs.Completed += _completedEventHandler;

            Metrics.Update(PoolMetricsUpdateType.Increase, PoolMetricsType.ObjectsInUse, 1);

            return eventArgs;
        }

        public void Return(ClientNetReceiveEventArgs args)
        {
            //No need to clean up anything, the args can and must be re-used.
            _pool.Enqueue(args);

            Metrics.Update(PoolMetricsUpdateType.Decrease, PoolMetricsType.ObjectsInUse, 1);
        }

        #endregion
    }
}
