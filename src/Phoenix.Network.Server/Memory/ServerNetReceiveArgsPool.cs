using System.Buffers;
using System.Collections.Concurrent;
using System.Net.Sockets;
using NLog;
using Phoenix.Network.Memory;
using Phoenix.Network.Server.Memory.EventArgs;
using Phoenix.Shared.Memory;

namespace Phoenix.Network.Server.Memory
{
    public class ServerNetReceiveArgsPool : INetEventArgsPool<ServerNetReceiveEventArgs>
    {
        private const int BufferMinSize = 4096;
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private readonly EventHandler<SocketAsyncEventArgs> _completedEventHandler;
        private readonly MemoryPool<byte> _memPool;

        private readonly ConcurrentQueue<ServerNetReceiveEventArgs> _pool;

        public ServerNetReceiveArgsPool(EventHandler<SocketAsyncEventArgs> completedHandler, MemoryPool<byte> memPool)
        {
            _completedEventHandler = completedHandler;
            _memPool = memPool;
            _pool = new ConcurrentQueue<ServerNetReceiveEventArgs>();
            Metrics = new();
        }

        #region INetEventArgsPool

        public PoolMetricsProfiler Metrics { get; private set; }

        public ServerNetReceiveEventArgs Take()
        {
            //We already have some event args in the pool that we can use.
            if (_pool.TryDequeue(out ServerNetReceiveEventArgs eventArgs))
            {
                Metrics.Update(PoolMetricsUpdateType.Increase, PoolMetricsType.ObjectsInUse, 1);
                return eventArgs;
            }

            //The pool is empty, or all the objects in it are in use - need to create new saea.
            IMemoryOwner<byte> memOwner = _memPool.Rent(BufferMinSize);

            eventArgs = new ServerNetReceiveEventArgs();

            eventArgs.MemoryOwner = memOwner;
            eventArgs.SetBuffer(memOwner.Memory);
            eventArgs.Completed += _completedEventHandler;

            Metrics.Update(PoolMetricsUpdateType.Increase, PoolMetricsType.ObjectsInUse, 1);

            return eventArgs;
        }

        public void Return(ServerNetReceiveEventArgs args)
        {
            //No need to clean anything up, the args can and must be re-used.
            _pool.Enqueue(args);

            Metrics.Update(PoolMetricsUpdateType.Decrease, PoolMetricsType.ObjectsInUse, 1);
        }

        #endregion
    }
}
