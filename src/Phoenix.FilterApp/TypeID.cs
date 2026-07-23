using System;
using System.Diagnostics;
using System.Runtime.InteropServices;
using System.Text;

namespace Phoenix.FilterApp
{
    //TID 1: 0 -> DUMMY_OBJECT, 1 -> Character, 2 -> Unplayable (?), 3 -> Item, 4 -> Store
    //TID 2: Variable
    //TID 3: Variable
    //TID 4: Variable
    [DebuggerDisplay("{ToString()}")]
    [StructLayout(LayoutKind.Sequential, Pack = 1, Size = sizeof(ushort))]
    public struct TypeID : IEquatable<TypeID>
    {
        private const int IsCashItemOffset = 0;
        private const int IsCashItemSize = 1;
        private const ushort IsCashItemMask = ((1 << IsCashItemSize) - 1) << IsCashItemOffset;

        private const int IsBionicOffset = IsCashItemOffset + IsCashItemSize;
        private const int IsBionicSize = 1;
        private const ushort IsBionicMask = ((1 << IsBionicSize) - 1) << IsBionicOffset;

        private const int FirstTidOffset = IsBionicOffset + IsBionicSize;
        private const int FirstTidSize = 3;
        private const ushort FirstTidMask = ((1 << FirstTidSize) - 1) << FirstTidOffset;

        private const int SecondTidOffset = FirstTidOffset + FirstTidSize;
        private const int SecondTidSize = 2;
        private const ushort SecondTidMask = ((1 << SecondTidSize) - 1) << SecondTidOffset;

        private const int ThirdTidOffset = SecondTidOffset + SecondTidSize;
        private const int ThirdTidSize = 4;
        private const ushort ThirdTidMask = ((1 << ThirdTidSize) - 1) << ThirdTidOffset;

        private const int FourthTidOffset = ThirdTidOffset + ThirdTidSize;
        private const int FourthTidSize = 5;
        private const ushort FourthTidMask = ((1 << FourthTidSize) - 1) << FourthTidOffset;

        public ushort Value
        { get; set; }

        public bool IsCashItem
        {
            get => ((Value & IsCashItemMask) >> IsCashItemOffset) > 0;
            set => Value = (ushort)((Value & ~IsCashItemMask) | ((Convert.ToByte(value) << IsCashItemOffset) & IsCashItemMask));
        }

        public bool IsBionic
        {
            get => ((Value & IsBionicMask) >> IsBionicOffset) > 0;
            set => Value = (ushort)((Value & ~IsBionicMask) | ((Convert.ToByte(value) << IsBionicOffset) & IsBionicMask));
        }

        public byte First
        {
            get => (byte)((Value & FirstTidMask) >> FirstTidOffset);
            set => Value = (ushort)((Value & ~FirstTidMask) | ((Convert.ToByte(value) << FirstTidOffset) & FirstTidMask));
        }

        public byte Second
        {
            get => (byte)((Value & SecondTidMask) >> SecondTidOffset);
            set => Value = (ushort)((Value & ~SecondTidMask) | ((Convert.ToByte(value) << SecondTidOffset) & SecondTidMask));
        }


        public byte Third
        {
            get => (byte)((Value & ThirdTidMask) >> ThirdTidOffset);
            set => Value = (ushort)((Value & ~ThirdTidMask) | ((Convert.ToByte(value) << ThirdTidOffset) & ThirdTidMask));
        }

        public byte Fourth
        {
            get => (byte)((Value & FourthTidMask) >> FourthTidOffset);
            set => Value = (ushort)((Value & ~FourthTidMask) | ((Convert.ToByte(value) << FourthTidOffset) & FourthTidMask));
        }

        public TypeID(ushort value) => Value = value;

        public TypeID(bool isCashItem, bool isBionic, byte first, byte second, byte third, byte fourth) :
            this(default)
        {
            IsCashItem = isCashItem;
            IsBionic = isBionic;
            First = first;
            Second = second;
            Third = third;
            Fourth = fourth;
        }

        #region IEquatable & related

        public static bool operator ==(TypeID first, TypeID second) => first.Equals(second);
        public static bool operator !=(TypeID first, TypeID second) => !first.Equals(second);
        public override bool Equals(object obj) => obj is TypeID id && Equals(id);
        public bool Equals(TypeID other) => Value == other.Value;

        #endregion

        public override int GetHashCode() => (IsCashItem, IsBionic, First, Second, Third, Fourth).GetHashCode();

        public override string ToString()
        {
            var sb = new StringBuilder();

            sb.AppendLine($"IsCashItem = {IsCashItem}");
            sb.AppendLine($"IsBionic = {IsBionic}");
            sb.AppendLine($"First = {First}");
            sb.AppendLine($"Second = {Second}");
            sb.AppendLine($"Third = {Third}");
            sb.AppendLine($"Fourth = {Fourth}");

            return sb.ToString();
        }

        public static implicit operator ushort(TypeID id) => id.Value;
        public static explicit operator TypeID(ushort value) => new(value);
    }
}
