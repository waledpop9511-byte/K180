using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Gateway;
using Phoenix.FilterApp.Gateway.Handlers;
using Phoenix.FilterApp.Gateway.Session;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Gateway
{
    class GatewayNetEngine : ProxyNetEngine<GatewaySession>
    {
        private static readonly Logger Logger =
            LogManager.GetCurrentClassLogger();


        public readonly GatewayProxyConfig Config;

        public GatewayNetEngine(ProxyNetConfig netConfig, GatewayProxyConfig config) :
            base(config.RefServerID, netConfig)
        {
            Config = config;
        }

        protected override void SetupMsgHandlers()
        {
            new LauncherMsgHandler(this);
            new ServerListMsgHandler(this);
            new GatewayFilterMsgHandler(this);

            MsgHandlerManager.SetDefaultHandler(new ProxyDefaultMsgHandler<GatewaySession>(this));
            Logger.Trace("Gateway proxy message handlers are set.");
        }
    }
}
