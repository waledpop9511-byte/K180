using System;
using System.IO;

namespace Phoenix.Network.Protocol.Legacy
{
    /// <summary>
    /// Legacy SSA packet writer implementation.
    /// </summary>
    public class PacketWriter : BinaryWriter, IDisposable
    {
        private readonly MemoryStream m_ms;

        public PacketWriter()
        {
            m_ms = new MemoryStream();
            OutStream = m_ms;
        }

        ~PacketWriter()
        {
            Dispose(false);
        }

        public byte[] GetBytes()
        {
            return m_ms.ToArray();
        }
    }
}
