using System.Collections.Generic;
using Newtonsoft.Json;

namespace Phoenix.Data.Config.Agent
{
    [JsonObject(MemberSerialization.OptIn)]
    public class AgentProxyConfigSet
    {
        [JsonProperty(PropertyName = "Agent servers")]
        public List<AgentProxyConfig> Agents { get; private set; }

        public AgentProxyConfigSet()
        {
            Agents = new List<AgentProxyConfig>();
        }

        public void LoadDefaults()
        {
            var ag1 = new AgentProxyConfig(
                2,
                new ProxyNetConfig()
                {
                    BindAddress = "0.0.0.0",
                    BindPort = 5002,
                    RemoteAddress = "192.168.0.130",
                    RemotePort = 15884,
                    ListenerBacklog = 50,
                    MaxConnections = 1000,
                    RemoteConnTimeout = 5000
                }
                );



            var ag2 = new AgentProxyConfig(
                3,
                new ProxyNetConfig()
                {
                    BindAddress = "0.0.0.0",
                    BindPort = 5003,
                    RemoteAddress = "192.168.0.130",
                    RemotePort = 15884,
                    ListenerBacklog = 50,
                    MaxConnections = 1000,
                    RemoteConnTimeout = 5000
                }
                );

            Agents.Add(ag1);
            Agents.Add(ag2);
        }
    }
}
