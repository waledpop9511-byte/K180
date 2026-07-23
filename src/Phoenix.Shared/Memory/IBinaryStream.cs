using System;
using System.IO;

namespace Phoenix.Shared.Memory
{
    public interface IBinaryStream : IDisposable
    {
        public int Offset { get; }
        public int Length { get; }
        public int Capacity { get; }

        public Memory<Byte> GetUsedMemory();

        public T Read<T>()
            where T : unmanaged;

        public void Read<T>(out T value)
            where T : unmanaged;

        public void Read<T>(in Span<T> dest)
            where T : unmanaged;

        public void Write<T>(ref T value)
            where T : unmanaged;

        public void Write<T>(T value)
            where T : unmanaged;

        public void Write<T>(in ReadOnlySpan<T> src)
            where T : unmanaged;

        public void Clear();
        public void Seek(int offset, SeekOrigin origin = SeekOrigin.Begin);
    }
}
