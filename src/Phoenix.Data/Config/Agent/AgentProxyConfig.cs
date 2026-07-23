using Newtonsoft.Json;

namespace Phoenix.Data.Config.Agent
{
    [JsonObject(MemberSerialization.OptIn)]
    public class AgentProxyConfig
    {
        [JsonProperty(PropertyName = "RefServerID")]
        public int RefServerID { get; private set; }

        [JsonProperty(PropertyName = "Net engine config")]
        public ProxyNetConfig Network { get; private set; }

        public AgentProxyConfig()
        {
            RefServerID = 0;
            Network = new ProxyNetConfig();
        }

        public AgentProxyConfig(int refServerID, ProxyNetConfig netCfg)
        {
            RefServerID = refServerID;
            Network = netCfg;
        }

        public void LoadDefaults()
        {
            RefServerID = 2;
            Network = new ProxyNetConfig()
            {
                BindAddress = "0.0.0.0",
                BindPort = 5002,
                RemoteAddress = "192.168.0.130",
                RemotePort = 15884,
                ListenerBacklog = 50,
                MaxConnections = 1000,
                RemoteConnTimeout = 5000
            };
        }
    }
}