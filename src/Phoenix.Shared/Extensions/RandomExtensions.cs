using System;

namespace Phoenix.Shared.Extensions
{
    public static class RandomExtensions
    {
        public static Byte NextByte(this Random random) =>
            (Byte)(random.Next() & Byte.MaxValue);

        public static UInt16 NextUInt16(this Random random) =>
            (UInt16)(random.Next() & UInt16.MaxValue);

        public static UInt32 NextUInt32(this Random random) =>
            (UInt32)(random.Next() & UInt32.MaxValue);

        public static UInt64 NextUInt64(this Random random) =>
            ((UInt64)(UInt32)random.Next(Int32.MinValue, Int32.MaxValue)) << 32 | (UInt32)random.Next(Int32.MinValue, Int32.MaxValue);
    }
}
