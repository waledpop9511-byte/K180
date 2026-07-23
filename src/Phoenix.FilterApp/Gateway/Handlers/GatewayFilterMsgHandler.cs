using NLog;
using Phoenix.FilterApp.Gateway.Session;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Gateway.Handlers
{
    class GatewayFilterMsgHandler : GatewayNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public GatewayFilterMsgHandler(GatewayNetEngine engine) :
            base(engine)
        {
            engine.MsgHandlerManager.SetHandler(
                this,
                FilterClientMsgID.Client.FilterClientReq
                );
        }

        public override ProxyMsgResult Execute(ProxyEndpoint source, GatewaySession session, Message msg)
        {
            return ProxyMsgResult.Block;
        }
    }
}