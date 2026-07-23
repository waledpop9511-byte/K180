using System;
using System.IO;
using System.Text;
using Phoenix.Shared.Memory;

namespace Phoenix.Network.Protocol.Messaging
{
    public class Message : BinaryStream
    {
        private const int DefaultAsciiEncodingCodepage = 1251;
        private const int StreamInitialSize = 4096;
        private const float StreamGrowthFactor = 1.0f;
        private const int AsciiBytesPerCharCount = 1;


        private static readonly Encoding DefaultAsciiEncoding =
            Encoding.GetEncoding(DefaultAsciiEncodingCodepage);

        public MessageID ID { get; private set; }
        public readonly bool Encrypted;
        public readonly bool Massive;

        public int RemainRead => (Length - Offset);

        //Allocates from pool.
        public Message(MessageID id, bool encrypted = false, bool massive = false) :
            base(StreamInitialSize, StreamGrowthFactor)
        {
            if (encrypted && massive)
                throw new ArgumentException("Message cannot be both encrypted and massive.");

            ID = id;
            Encrypted = encrypted;
            Massive = massive;
        }

        public Message(ushort opcode, bool encrypted = false, bool massive = false) :
            this(new MessageID(opcode), encrypted, massive)
        {

        }

        //No allocation, unless write over initial capacity.
        public Message(ushort opcode, bool encrypted, bool massive, byte[] data, int offset, int count) :
            base(data, offset, count, StreamGrowthFactor)
        {
            if (encrypted && massive)
                throw new ArgumentException("Message cannot be both encrypted and massive.");

            ID = new MessageID(opcode);
            Encrypted = encrypted;
            Massive = massive;
        }

        ~Message()
        {
            Dispose(false);
        }

        public void SetID(MessageID id) => this.ID = id;

        public string ReadStringASCII() =>
            ReadString(DefaultAsciiEncoding);


        public void WriteStringASCII(in string str) =>
            WriteString(in str, DefaultAsciiEncoding);

        public void WriteStringASCII(in string str, Encoding encoding) =>
            WriteString(in str, encoding);

        public void ReadStringASCII(out string result) => result = ReadStringASCII();

        public string ReadStringUnicode()
        {
            Read(out ushort charCount);
            int bytesPerChar = 2;
            var span = new Span<byte>(new byte[charCount * bytesPerChar]);
            Read(span);

            return UnicodeEncoding.Unicode.GetString(span);
        }

        public void WriteStringUnicode(in string str)
        {
            Write<ushort>((ushort)str.Length);
            var span = new ReadOnlySpan<byte>(UnicodeEncoding.Unicode.GetBytes(str));
            Write(span);
        }

        private string ReadString(Encoding encoding)
        {
            //Logical character count.
            Read(out ushort charCount);

            int bytesPerChar = AsciiBytesPerCharCount;

            var span = new Span<byte>(new byte[charCount * bytesPerChar]);
            Read(span);

            return encoding.GetString(span);
        }

        private void WriteString(in string str, Encoding encoding)
        {
            //Logical character count.
            ushort charCount = (ushort)(str.Length);
            var strSpan = new ReadOnlySpan<byte>(encoding.GetBytes(str));


            /*
            byte[] codepage_bytes = Encoding.GetEncoding(DefaultAsciiEncodingCodepage).GetBytes(str);
            string utf7_value = Encoding.UTF7.GetString(codepage_bytes);
            byte[] bytes = Encoding.Default.GetBytes(utf7_value);


            this.Write<ushort>((ushort)bytes.Length);
            this.Write<byte>(bytes);
            */

            Write(charCount);
            Write(strSpan);
        }

        #region Legacy SSA methods

        [Obsolete("To be removed. Legacy SSA method.")]
        internal void Lock() => Seek(0, SeekOrigin.Begin);

        [Obsolete("To be removed. Legacy SSA method.")]
        public byte[] GetBytes() => GetUsedMemory().ToArray();

        #endregion
    }
}
