using System.Collections.Generic;
using Newtonsoft.Json;

namespace Phoenix.Data.Config.Gateway
{
    [JsonObject(MemberSerialization.OptIn)]
    public class GatewayPerShardConfig
    {
        [JsonProperty(PropertyName = "Shard ID")]
        public ushort ShardID { get; private set; }

        [JsonProperty(PropertyName = "Additional fake players")]
        public int AddFakePlayerCount { get; private set; }

        [JsonProperty(PropertyName = "Enable shard name spoofing")]
        public bool EnableShardNameSpoofing { get; private set; }

        [JsonProperty(PropertyName = "Shard name")]
        public string ShardName { get; private set; }

        public GatewayPerShardConfig()
        {
            ShardID = 64;
            AddFakePlayerCount = 0;
            EnableShardNameSpoofing = false;
            ShardName = "SquirrelHood";
        }
    }

    [JsonObject(MemberSerialization.OptIn)]
    public class GatewayProxyConfig
    {
        [JsonProperty(PropertyName = "RefServerID")]
        public int RefServerID { get; private set; }

        [JsonProperty(PropertyName = "Net engine config")]
        public ProxyNetConfig Network { get; private set; }

        [JsonProperty(PropertyName = "Redirection rule config")]
        public List<RedirectionRule> RedirectionRules { get; private set; }

        [JsonProperty(PropertyName = "Per shard config")]
        public List<GatewayPerShardConfig> PerShardConfig { get; private set; }

        public GatewayProxyConfig(
            int refServerID,
            ProxyNetConfig netConfig, List<RedirectionRule> redirRules,
            int addFakePlayerCount
            )
        {
            RefServerID = refServerID;
            Network = netConfig;

            RedirectionRules = redirRules;
            PerShardConfig = new List<GatewayPerShardConfig>();

        }

        public GatewayProxyConfig()
        {
            RefServerID = 0;
            Network = new ProxyNetConfig();
            RedirectionRules = new List<RedirectionRule>();
            PerShardConfig = new List<GatewayPerShardConfig>();
        }

        public void LoadDefaults()
        {
            RefServerID = 1;
            Network = new ProxyNetConfig()
            {
                BindAddress = "0.0.0.0",
                BindPort = 5000,
                RemoteAddress = "192.168.0.130",
                RemotePort = 15779,
                ListenerBacklog = 50,
                MaxConnections = 1000,
                RemoteConnTimeout = 5000
            };

            RedirectionRules = new List<RedirectionRule>();
            PerShardConfig = new List<GatewayPerShardConfig>();
            PerShardConfig.Add(new GatewayPerShardConfig());

            RedirectionRules.Add(
                new RedirectionRule(
                    RedirectionRuleType.DownloadServer,
                    "192.168.0.130", 15881,
                    "192.168.0.120", 5001
                    ));

            RedirectionRules.Add(
               new RedirectionRule(
                   RedirectionRuleType.AgentServer,
                   "192.168.0.130", 15884,
                   "192.168.0.120", 5002
                   ));
        }
    }
}
