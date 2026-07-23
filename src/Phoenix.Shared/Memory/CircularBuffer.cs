using System.Collections;
using System.Collections.Concurrent;
using System.Collections.Generic;

namespace Phoenix.Shared.Memory
{
    public class CircularBuffer<T> : ICircularBuffer<T>
    {
        private readonly int _capacity;
        private readonly ConcurrentQueue<T> _queue;

        public int Capacity => _capacity;
        public int Count => _queue.Count;

        public CircularBuffer(int capacity)
        {
            _capacity = capacity;
            _queue = new ConcurrentQueue<T>();
        }

        private CircularBuffer()
        {

        }

        public void Push(in T obj)
        {
            if (Count == Capacity)
                _queue.TryDequeue(out _);
            _queue.Enqueue(obj);
        }

        public void Clear()
        {
            _queue.Clear();
        }

        #region IEnumerable

        public IEnumerator<T> GetEnumerator() => _queue.GetEnumerator();
        IEnumerator IEnumerable.GetEnumerator() => GetEnumerator();

        #endregion
    }
}
