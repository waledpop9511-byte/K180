using Phoenix.Network.Client.Sessions;
using Phoenix.Network.Memory.EventArgs;

namespace Phoenix.Network.Client.Memory.EventArgs
{
    public class ClientNetSendEventArgs : NetSendEventArgs
    {
        public ClientNetSession Session { get; set; }
        public int RemainSend { get; set; }
    }
}
