using System;

namespace Phoenix.Network.Security.DiffieHellman
{
    public class KeyExchange
    {
        //See https://www.geeksforgeeks.org/modular-exponentiation-power-in-modular-arithmetic/
        public static uint G_pow_X_mod_P(uint P, uint X, uint G)
        {
            long result = 1;
            long mult = G;

            while (X != 0)
            {
                if ((X & 1) > 0)
                    result = (mult * result) % P;

                X >>= 1;
                mult = (mult * mult) % P;
            }

            return (uint)result;
        }

        public static void KeyTransformValue(in Span<byte> value, uint key, byte keyByte)
        {
            byte byte1 = (byte)(((key >> 00) & byte.MaxValue) + keyByte);
            byte byte2 = (byte)(((key >> 08) & byte.MaxValue) + keyByte);
            byte byte3 = (byte)(((key >> 16) & byte.MaxValue) + keyByte);
            byte byte4 = (byte)(((key >> 24) & byte.MaxValue) + keyByte);

            value[0] ^= (byte)(value[0] + byte1);
            value[1] ^= (byte)(value[1] + byte2);
            value[2] ^= (byte)(value[2] + byte3);
            value[3] ^= (byte)(value[3] + byte4);

            value[4] ^= (byte)(value[4] + byte1);
            value[5] ^= (byte)(value[5] + byte2);
            value[6] ^= (byte)(value[6] + byte3);
            value[7] ^= (byte)(value[7] + byte4);
        }
    }
}