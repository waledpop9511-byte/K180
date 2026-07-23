using System;
using System.Threading;

namespace Phoenix.Shared.Threading
{
    public sealed class ThreadSafeIdGenerator
    {
        private const int DefaultId = 0;

        private readonly bool _allowOverflow;
        private int _lastId;

        public ThreadSafeIdGenerator(bool allowOverflow = false)
        {
            _allowOverflow = allowOverflow;
            _lastId = DefaultId;
        }

        public int Next()
        {
            int value = Interlocked.Increment(ref _lastId) & int.MaxValue;

            if (value == int.MaxValue)
            {
                if (_allowOverflow)
                {
                    Reset();
                    value = Next();
                }
                else throw new OverflowException("Overflowing is not permitted.");
            }

            return value;
        }

        public void Reset() => Interlocked.Exchange(ref _lastId, DefaultId);
    }
}
