using System.Collections.Generic;
using Newtonsoft.Json;

namespace Phoenix.Data.Config.Master
{
    [JsonObject(MemberSerialization = MemberSerialization.OptIn)]
    public class MasterServerBasicConfig
    {
        [JsonProperty(PropertyName = "RefServerID")]
        public int RefServerID { get; private set; }

        [JsonProperty(PropertyName = "API Key")]
        public string ApiKey { get; private set; }

        [JsonProperty(PropertyName = "Server version nr")]
        public int VersionNr { get; private set; }

        [JsonProperty(PropertyName = "Allow only whitelisted IPs")]
        public bool EnableAllowOnlyWhitelistedIPs { get; private set; }

        [JsonProperty(PropertyName = "Whitelist IPs")]
        public List<string> WhitelistIPs { get; private set; }

        public MasterServerBasicConfig() : base()
        {
            this.RefServerID = 35;
            this.ApiKey = "Very secret master server API key.";
            this.VersionNr = 1;

            this.EnableAllowOnlyWhitelistedIPs = false;
            this.WhitelistIPs = new List<string>();
        }

        public void LoadDefaults()
        {
            this.WhitelistIPs.Add("192.168.0.120");
            this.WhitelistIPs.Add("192.168.0.130");
        }
    }
}
