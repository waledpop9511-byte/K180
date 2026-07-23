using Newtonsoft.Json;

namespace Phoenix.Data.Config.Download
{
    [JsonObject(MemberSerialization.OptIn)]
    public class DownloadProxyConfig
    {
        [JsonProperty(PropertyName = "RefServerID")]
        public int RefServerID { get; private set; }

        [JsonProperty(PropertyName = "Net engine config")]
        public ProxyNetConfig Network { get; private set; }

        public DownloadProxyConfig()
        {
            RefServerID = 0;
            Network = new ProxyNetConfig();
        }

        public DownloadProxyConfig(int refServerID, ProxyNetConfig netConfig)
        {
            RefServerID = refServerID;
            Network = netConfig;
        }

        public void LoadDefaults()
        {
            RefServerID = 0;

            Network = new ProxyNetConfig()
            {
                BindAddress = "0.0.0.0",
                BindPort = 5001,
                RemoteAddress = "192.168.0.130",
                RemotePort = 15881,
                ListenerBacklog = 50,
                MaxConnections = 1000,
                RemoteConnTimeout = 5000
            };
        }
    }
}
