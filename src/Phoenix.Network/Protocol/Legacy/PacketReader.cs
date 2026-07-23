using System;
using System.IO;

namespace Phoenix.Network.Protocol.Legacy
{
    /// <summary>
    /// Legacy SSA packet reader implementation.
    /// </summary>
    public class PacketReader : BinaryReader, IDisposable
    {
        private readonly byte[] m_input;

        public PacketReader(byte[] input)
            : base(new MemoryStream(input, false))
        {
            m_input = input;
        }

        public PacketReader(byte[] input, int index, int count)
            : base(new MemoryStream(input, index, count, false))
        {
            m_input = input;
        }
    }
}
