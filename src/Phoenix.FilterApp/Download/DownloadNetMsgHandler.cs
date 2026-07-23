using Phoenix.FilterApp.Download.Session;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Download
{
    abstract class DownloadNetMsgHandler : ProxyNetMsgHandler<DownloadNetEngine, DownloadSession>
    {
        public DownloadNetMsgHandler(DownloadNetEngine engine) :
            base(engine)
        {
        }
    }
}
