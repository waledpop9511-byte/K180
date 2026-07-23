using System.Collections.Concurrent;

namespace Phoenix.Shared.Threading
{
    /// <summary>
    /// Thread synchronization manager & helper.
    /// </summary>
    /// <typeparam name="TEnum"></typeparam>
    public class ThreadSyncManager<TEnum>
        where TEnum : System.Enum
    {
        private readonly ConcurrentDictionary<TEnum, object> _lockObjects;

        public ThreadSyncManager()
        {
            _lockObjects = new();
        }

        public object GetLockObject(TEnum type)
        {
            object res;

            if (_lockObjects.TryGetValue(type, out res))
                return res;

            res = new object();
            _lockObjects[type] = res;

            return res;
        }
    }
}
