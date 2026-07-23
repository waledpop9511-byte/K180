using System;
using System.Diagnostics;
using System.Runtime.InteropServices;

namespace Phoenix.Network.Protocol.Messaging
{
    [Flags]
    public enum MessageDirection : byte
    {
        NoDir = 0,
        Req = 1,
        Ack = 2,
    }

    [Flags]
    public enum MessageType : byte
    {
        None = 0,
        NetEngine = 1,
        Framework = 2,
        Game = 3,
    }

    [DebuggerDisplay("{ToString()}")]
    [StructLayout(LayoutKind.Sequential, Pack = 1, Size = sizeof(ushort))]
    public struct MessageID : IEquatable<MessageID>
    {
        private const int DirectionOffset = TypeOffset + TypeSize;
        private const int DirectionSize = 2;
        private const ushort DirectionMask = ((1 << DirectionSize) - 1) << DirectionOffset;

        private const int TypeOffset = OperationOffset + OperationSize;
        private const int TypeSize = 2;
        private const ushort TypeMask = ((1 << TypeSize) - 1) << TypeOffset;

        private const int OperationOffset = 0;
        private const int OperationSize = 12;
        private const ushort OperationMask = ((1 << OperationSize) - 1) << OperationOffset;

        public ushort Value { get; set; }

        public MessageDirection Direction
        {
            get => (MessageDirection)((Value & DirectionMask) >> DirectionOffset);
            set => Value = (ushort)((Value & ~DirectionMask) | ((Convert.ToByte(value) << DirectionOffset) & DirectionMask));
        }

        public MessageType Type
        {
            get => (MessageType)((Value & TypeMask) >> TypeOffset);
            set => Value = (ushort)((Value & ~TypeMask) | ((Convert.ToByte(value) << TypeOffset) & TypeMask));
        }

        public ushort Operation
        {
            get => (ushort)((Value & OperationMask) >> OperationOffset);
            set => Value = (ushort)((Value & ~OperationMask) | ((value << OperationOffset) & OperationMask));
        }

        public MessageID(ushort value) => Value = value;

        public MessageID(MessageDirection direction, MessageType type, ushort operation) : this(default)
        {
            Direction = direction;
            Type = type;
            Operation = operation;
        }

        #region IEquatable & related

        public static bool operator ==(MessageID first, MessageID second) => first.Equals(second);
        public static bool operator !=(MessageID first, MessageID second) => !first.Equals(second);
        public override bool Equals(object obj) => obj is MessageID id && Equals(id);
        public bool Equals(MessageID other) => Value == other.Value;

        #endregion

        public override int GetHashCode() => (Direction, Type, Operation).GetHashCode();
        public override string ToString() => $"Value 0x{Value:X4} Direction [{Direction}] Type [{Type}] Operation [{Operation}]";

        public static implicit operator ushort(MessageID id) => id.Value;
        public static explicit operator MessageID(ushort value) => new(value);
    }
}
