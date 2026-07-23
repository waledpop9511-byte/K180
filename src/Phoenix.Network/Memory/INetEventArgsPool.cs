using Phoenix.Shared.Memory;
using Phoenix.Network.Protocol;

namespace Phoenix.Network.Memory
{
    public interface INetEventArgsPool<TEventArgs>
        where TEventArgs : NetEventArgs
    {
        public PoolMetricsProfiler Metrics { get; }

        public TEventArgs Take();
        public void Return(TEventArgs args);
    }
}
