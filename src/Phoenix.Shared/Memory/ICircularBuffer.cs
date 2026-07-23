using System.Collections.Generic;

namespace Phoenix.Shared.Memory
{
    public interface ICircularBuffer<T> : IEnumerable<T>
    {
        public int Capacity { get; }
        public int Count { get; }

        public void Push(in T obj);
        public void Clear();
    }
}
