using System.Buffers;
using Phoenix.Network.Client.Sessions;
using Phoenix.Network.Memory.EventArgs;

namespace Phoenix.Network.Client.Memory.EventArgs
{
    public class ClientNetReceiveEventArgs : NetReceiveEventArgs
    {
        public ClientNetSession Session { get; set; }
        public IMemoryOwner<byte> MemoryOwner { get; set; }
    }
}
