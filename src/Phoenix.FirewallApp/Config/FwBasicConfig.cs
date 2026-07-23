using Newtonsoft.Json;

namespace Phoenix.FirewallApp.Config
{
    [JsonObject(MemberSerialization.OptIn)]
    public class FwBasicConfig
    {
        [JsonProperty(PropertyName = "Whitelist IPs")]
        public List<string> WhitelistIPs { get; private set; }

        [JsonProperty(PropertyName = "Trap port list")]
        public List<int> TrapPorts { get; private set; }

        public FwBasicConfig()
        {
            this.WhitelistIPs = new List<string>();
            this.TrapPorts = new List<int>();
        }
    }
}
