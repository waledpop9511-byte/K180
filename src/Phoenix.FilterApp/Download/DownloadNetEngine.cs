using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Download;
using Phoenix.FilterApp.Download.Session;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Download
{
    //<TSession>
    class DownloadNetEngine : ProxyNetEngine<DownloadSession>
    {
        private static readonly Logger Logger =
            LogManager.GetCurrentClassLogger();

        public readonly DownloadProxyConfig Config;

        public DownloadNetEngine(ProxyNetConfig netConfig, DownloadProxyConfig config) :
            base(config.RefServerID, netConfig)
        {
            Config = config;
        }

        protected override void SetupMsgHandlers()
        {
            MsgHandlerManager.SetDefaultHandler(new ProxyDefaultMsgHandler<DownloadSession>(this));
            Logger.Trace("Download proxy message handlers are set.");
        }
    }
}
