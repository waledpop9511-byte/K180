using System;
using System.Diagnostics;
using System.Runtime.InteropServices;

namespace Phoenix.Network.Protocol.Messaging
{
    [DebuggerDisplay("{ToString()}")]
    [StructLayout(LayoutKind.Sequential, Pack = 1, Size = sizeof(ushort))]
    public struct MessageSize : IEquatable<MessageSize>
    {
        private const int SizeOffset = 0;
        private const int SizeSize = 15;
        private const ushort SizeMask = ((1 << SizeSize) - 1) << SizeOffset;

        private const int EncryptedOffset = SizeOffset + SizeSize;
        private const int EncryptedSize = 1;
        private const ushort EncryptedMask = ((1 << EncryptedSize) - 1) << EncryptedOffset;

        public ushort Value { get; set; }

        public ushort DataSize
        {
            get => (ushort)((Value & SizeMask) >> SizeOffset);
            set => Value = (ushort)((Value & ~SizeMask) | ((value << SizeOffset) & SizeMask));
        }

        public bool Encrypted
        {
            get => Convert.ToBoolean((Value & EncryptedMask) >> EncryptedOffset);
            set => Value = (ushort)((Value & ~EncryptedMask) | ((Convert.ToByte(value) << EncryptedOffset) & EncryptedMask));
        }

        public MessageSize(ushort value) => Value = value;
        public MessageSize(ushort dataSize, bool encrypted) => Value = (ushort)(dataSize | (encrypted ? EncryptedMask : default));

        #region IEquatable & related

        public static bool operator ==(MessageSize first, MessageSize second) => first.Equals(second);
        public static bool operator !=(MessageSize first, MessageSize second) => !first.Equals(second);
        public override bool Equals(object obj) => obj is MessageSize size && Equals(size);
        public bool Equals(MessageSize other) => Value == other.Value;

        #endregion

        public override int GetHashCode() => (DataSize, Encrypted).GetHashCode();
        public override string ToString() => $"Value 0x{Value:X4} Size [{DataSize}] Encrypted [{Encrypted}]";

        public static implicit operator ushort(MessageSize size) => size.DataSize;
        public static explicit operator MessageSize(ushort value) => new(value);
    }
}
