using Phoenix.Network.Memory.EventArgs;
using Phoenix.Network.Server.Sessions;

namespace Phoenix.Network.Server.Memory.EventArgs
{
    public class ServerNetSendEventArgs : NetSendEventArgs
    {
        public ServerNetSession Session { get; set; }
        public int RemainSend { get; set; }
    }
}
