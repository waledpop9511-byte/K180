using Newtonsoft.Json;

namespace Phoenix.Data.Config
{
    public enum RedirectionRuleType : byte
    {
        DownloadServer,
        AgentServer,
    }

    [JsonObject(MemberSerialization.OptIn)]
    public class RedirectionRule
    {
        [JsonProperty(PropertyName = "Type")]
        public RedirectionRuleType Type { get; init; }

        [JsonProperty(PropertyName = "Source address")]
        public string SourceAddress { get; init; }

        [JsonProperty(PropertyName = "Source port")]
        public ushort SourcePort { get; init; }

        [JsonProperty(PropertyName = "Target address")]
        public string TargetAddress { get; init; }

        [JsonProperty(PropertyName = "Target port")]
        public ushort TargetPort { get; init; }

        public RedirectionRule()
        {
            Type = RedirectionRuleType.DownloadServer;
            SourceAddress = "192.168.0.130";
            SourcePort = 15881;
            TargetAddress = "192.168.0.120";
            TargetPort = 5001;
        }

        public RedirectionRule(
            RedirectionRuleType type,
            string sourceAddress, ushort sourcePort,
            string targetAddress, ushort targetPort
            )
        {
            Type = type;
            SourceAddress = sourceAddress;
            SourcePort = sourcePort;
            TargetAddress = targetAddress;
            TargetPort = targetPort;
        }
    }
}
