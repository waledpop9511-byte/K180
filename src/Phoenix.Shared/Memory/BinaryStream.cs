using System;
using System.Buffers;
using System.IO;
using System.Runtime.CompilerServices;
using System.Runtime.InteropServices;

namespace Phoenix.Shared.Memory
{
    public class BinaryStream : IBinaryStream
    {
        private const int MinInitialCapacity = 10;
        private const float MinGrowthFactor = 0.2f;

        private readonly float _growthFactor;
        private Memory<byte> _memory;
        private bool _disposed;
        private byte[] _buffer;


        public int Offset { get; private set; }
        public int Length { get; private set; }
        public int Capacity { get; private set; }

        public Memory<byte> GetUsedMemory() => _memory.Slice(0, Length);

        public BinaryStream(int initialCapacity, float growthFactor)
        {
            initialCapacity = Math.Max(initialCapacity, MinInitialCapacity);
            growthFactor = Math.Max(growthFactor, MinGrowthFactor);

            _buffer = new byte[initialCapacity];
            _growthFactor = growthFactor;

            _memory = new Memory<byte>(_buffer);

            Offset = 0;
            Length = 0;
            Capacity = _memory.Length;
        }


        public BinaryStream(byte[] data, int offset, int count, float growthFactor)
        {
            growthFactor = Math.Max(growthFactor, MinGrowthFactor);

            _growthFactor = growthFactor;

            _buffer = new byte[count];
            Buffer.BlockCopy(data, offset, _buffer, 0, count);

            _memory = _buffer.AsMemory();

            this.Offset = 0;
            this.Length = _memory.Length;
            this.Capacity = _memory.Length;
        }

        public BinaryStream(Memory<byte> memory)
        {
            _growthFactor = MinGrowthFactor;
            _memory = memory;

            this.Offset = 0;
            this.Length = _memory.Length;
            this.Capacity = _memory.Length;
        }

        ~BinaryStream()
        {
            Dispose(false);
        }

        public T Read<T>()
            where T : unmanaged
        {
            int size = Unsafe.SizeOf<T>();

            if ((Offset + size) > Length)
                throw new IndexOutOfRangeException("Cannot read beyound the stream bounds.");

            ReadOnlySpan<byte> srcBytesSpan = _memory.Span.Slice(Offset, size);

            if (!MemoryMarshal.TryRead(srcBytesSpan, out T result))
                throw new InvalidOperationException("Failed to read data.");

            Offset += size;
            return result;
        }


        public void Read<T>(out T value)
            where T : unmanaged => value = Read<T>();

        public void Read<T>(in Span<T> dest)
            where T : unmanaged
        {
            Span<byte> destBytesSpan = MemoryMarshal.AsBytes(dest);

            if ((Offset + destBytesSpan.Length) > Length)
                throw new IndexOutOfRangeException("Cannot read beyound the stream bounds.");

            ReadOnlySpan<byte> sourceBytesSpan = _memory.Span.Slice(Offset, destBytesSpan.Length);

            if (!sourceBytesSpan.TryCopyTo(destBytesSpan))
                throw new InvalidOperationException("Failed to read data.");

            Offset += destBytesSpan.Length;
        }

        public void Write<T>(ref T value)
            where T : unmanaged
        {
            int size = Unsafe.SizeOf<T>();

            if ((Offset + size) > Capacity)
                Expand(size);

            Span<byte> destBytesSpan = _memory.Span.Slice(Offset);

            if (!MemoryMarshal.TryWrite(destBytesSpan, ref value))
                throw new InvalidOperationException("Failed to write data.");

            Offset += size;
            Length += size;
        }


        public void Write<T>(T value)
            where T : unmanaged => Write<T>(ref value);

        public void Write<T>(in ReadOnlySpan<T> src)
            where T : unmanaged
        {
            ReadOnlySpan<byte> srcBytesSpan = MemoryMarshal.AsBytes(src);

            if ((Offset + srcBytesSpan.Length) > Capacity)
                Expand(srcBytesSpan.Length);

            Span<byte> destBytesSpan = _memory.Span.Slice(Offset);

            if (!srcBytesSpan.TryCopyTo(destBytesSpan))
                throw new InvalidOperationException("Failed to write data.");

            Offset += srcBytesSpan.Length;
            Length += srcBytesSpan.Length;
        }

        public void Clear()
        {
            Offset = 0;
            Length = 0;

          
            _memory.Span.Clear();
        }

        public void Seek(int offset, SeekOrigin origin = SeekOrigin.Begin)
        {
            int newOffset = 0;

            switch (origin)
            {
                case SeekOrigin.Begin:
                    newOffset = offset;
                    break;
                case SeekOrigin.Current:
                    newOffset = (Offset + offset);
                    break;
                case SeekOrigin.End:
                    newOffset = (Length - offset);
                    break;
            }

            if (newOffset < 0 || newOffset > Length)
                throw new IndexOutOfRangeException("Cannot seek beyound the stream bounds.");

            Offset = newOffset;
        }

        private void Expand(int min)
        {
            int expansion = (int)(Capacity * _growthFactor);
            expansion = Math.Max(expansion, min);

            int newCapacity = (Capacity + expansion);

            //NOTE: Will return array *at least* the length of new capacity... can be higher than requested.
            byte[] newPoolBytes = new byte[newCapacity];

            if (!GetUsedMemory().TryCopyTo(newPoolBytes))
                throw new InvalidOperationException("Failed to expand the stream.");

            _buffer = newPoolBytes;
            _memory = new Memory<byte>(_buffer);

            Capacity = _memory.Length;
        }

        public void Dispose()
        {
            Dispose(true);
            GC.SuppressFinalize(this);
        }

        public virtual void Dispose(bool disposing)
        {
            if (_disposed)
                return;

            if (disposing)
            {
            }

            _disposed = true;
        }
    }
}
