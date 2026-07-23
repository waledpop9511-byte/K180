using System.Threading;

namespace Phoenix.Shared.Memory
{
    public enum PoolMetricsType
    {
        ObjectsInUse
    }

    public enum PoolMetricsUpdateType
    {
        Increase,
        Decrease
    }

    public class PoolMetricsProfiler
    {
        private int _objectsInUse;

        public PoolMetricsProfiler()
        {
            _objectsInUse = 0;
        }

        public int GetMetrics(PoolMetricsType type)
        {
            int result = 0;

            switch (type)
            {
                case PoolMetricsType.ObjectsInUse:
                    result = Interlocked.CompareExchange(ref _objectsInUse, 0, 0);
                    break;
            }

            return result;
        }

        public void Update(PoolMetricsUpdateType updateType, PoolMetricsType type, int value)
        {
            switch (type)
            {
                case PoolMetricsType.ObjectsInUse:
                    Interlocked.Add(ref _objectsInUse,
                        (updateType == PoolMetricsUpdateType.Increase) ? value : -value
                        );
                    break;
            }
        }
    }
}
