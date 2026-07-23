using System.Threading;
using Phoenix.Network.Client.Sessions;
using Phoenix.Network.Memory.EventArgs;

namespace Phoenix.Network.Client.Memory.EventArgs
{
    public class ClientNetConnectEventArgs : NetConnectEventArgs
    {
        public ClientNetSession Session { get; set; }
        public CancellationTokenSource CancellationToken { get; set; }
        /// <summary>
        /// NOTE: This MRE is set once the connect IO operation is complete.
        /// This being set does not mean the connection succeeded.. it could also have failed
        /// (check session.IsConnected)
        /// </summary>
        public ManualResetEventSlim ConnectOpCompletedMre { get; set; }
    }
}
