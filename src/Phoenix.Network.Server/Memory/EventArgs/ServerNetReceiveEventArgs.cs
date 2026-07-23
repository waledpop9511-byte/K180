using System.Buffers;
using Phoenix.Network.Memory.EventArgs;
using Phoenix.Network.Server.Sessions;

namespace Phoenix.Network.Server.Memory.EventArgs
{
    public class ServerNetReceiveEventArgs : NetReceiveEventArgs
    {
        public ServerNetSession Session { get; set; }
        public IMemoryOwner<byte> MemoryOwner { get; set; }
    }
}
