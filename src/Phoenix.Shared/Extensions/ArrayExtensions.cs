using System;
using System.Text;

namespace Phoenix.Shared.Extensions
{
    public static class ArrayExtensions
    {
        #region Hex dumper - move this somewhere else later

        private static string HexDump(byte[] buffer)
        {
            return HexDump(buffer, 0, buffer.Length);
        }

        private static string HexDump(byte[] buffer, int offset, int count)
        {
            const int bytesPerLine = 16;
            StringBuilder output = new();
            output.Append(Environment.NewLine);

            StringBuilder ascii_output = new();
            int length = count;
            if (length % bytesPerLine != 0)
            {
                length += bytesPerLine - length % bytesPerLine;
            }
            for (int x = 0; x <= length; ++x)
            {
                if (x % bytesPerLine == 0)
                {
                    if (x > 0)
                    {
                        output.AppendFormat("  {0}{1}", ascii_output.ToString(), Environment.NewLine);
                        ascii_output.Clear();
                    }
                    if (x != length)
                    {
                        output.AppendFormat("{0:d10}   ", x);
                    }
                }
                if (x < count)
                {
                    output.AppendFormat("{0:X2} ", buffer[offset + x]);
                    char ch = (char)buffer[offset + x];
                    if (!char.IsControl(ch))
                    {
                        ascii_output.AppendFormat("{0}", ch);
                    }
                    else
                    {
                        ascii_output.Append(".");
                    }
                }
                else
                {
                    output.Append("   ");
                    ascii_output.Append(".");
                }
            }
            return output.ToString();
        }

        #endregion

        //Normal string dump as raw bytes hex.
        //https://stackoverflow.com/questions/311165/how-do-you-convert-a-byte-array-to-a-hexadecimal-string-and-vice-versa
        private static string ToHexString(byte[] buffer)
        {
            StringBuilder hex = new();
            foreach (byte b in buffer)
                hex.AppendFormat("{0:X2} ", b);
            return hex.ToString();
        }

        //Hex dump, including "ascii" representation.
        public static string GetHexDump(this byte[] array) => HexDump(array);
        public static string GetHexString(this byte[] array) => ToHexString(array);
    }
}
