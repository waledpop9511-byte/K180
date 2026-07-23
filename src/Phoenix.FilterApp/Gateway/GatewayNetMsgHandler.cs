using Phoenix.FilterApp.Gateway.Session;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Gateway
{
    abstract class GatewayNetMsgHandler : ProxyNetMsgHandler<GatewayNetEngine, GatewaySession>
    {
        public GatewayNetMsgHandler(GatewayNetEngine engine) :
            base(engine)
        {
        }
    }
}
