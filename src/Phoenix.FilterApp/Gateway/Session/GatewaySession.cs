using Phoenix.Network.Proxy.Sessions;

namespace Phoenix.FilterApp.Gateway.Session
{
    class GatewaySession : ProxyNetSession
    {
        public GatewaySessionState State
        { get; private set; }

        public GatewaySession()
        {
            State = new();
        }
    }
}
