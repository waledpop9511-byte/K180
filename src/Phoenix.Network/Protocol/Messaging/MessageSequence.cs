namespace Phoenix.Network.Protocol.Messaging
{
    //AKA message count
    public class MessageSequence
    {
        private const uint DefaultSeed = 0x9ABFB3B6;

        private byte _byte0;
        private readonly byte _byte1;
        private readonly byte _byte2;

        private static uint GenerateValue(ref uint value)
        {
            for (int i = 0; i < 32; i++)
            {
                var v = value;
                v = (v >> 2) ^ value;
                v = (v >> 2) ^ value;
                v = (v >> 1) ^ value;
                v = (v >> 1) ^ value;
                v = (v >> 1) ^ value;
                value = (((value >> 1) | (value << 31)) & ~1u) | (v & 1);
            }
            return value;
        }

        public MessageSequence(uint seed = DefaultSeed)
        {
            uint mut = (seed != 0) ? seed : DefaultSeed;

            uint mut1 = GenerateValue(ref mut);
            uint mut2 = GenerateValue(ref mut);
            uint mut3 = GenerateValue(ref mut);
            uint mut4 = GenerateValue(ref mut);

            byte byte1 = (byte)((mut1 & byte.MaxValue) ^ (mut2 & byte.MaxValue));
            byte byte2 = (byte)((mut3 & byte.MaxValue) ^ (mut4 & byte.MaxValue));

            if (byte1 == 0)
                byte1 = 1;

            if (byte2 == 0)
                byte2 = 1;

            _byte0 = (byte)(byte1 ^ byte2);
            _byte1 = byte1;
            _byte2 = byte2;
        }

        public byte Next()
        {
            byte value = (byte)(_byte2 * (~_byte0 + _byte1));
            return _byte0 = (byte)(value ^ (value >> 4));
        }
    }
}
