using Newtonsoft.Json;

namespace Phoenix.Data.Config
{
    /// <summary>
    /// Master server client configuration.
    /// </summary>
    [JsonObject(MemberSerialization = MemberSerialization.OptIn)]
    public class ClientNetConfig
    {
        [JsonProperty(PropertyName = "Identity (for ex, SR_Client)")]
        public string Identity { get; private set; }

        [JsonProperty(PropertyName = "Remote address")]
        public string RemoteAddress { get; private set; }

        [JsonProperty(PropertyName = "Remote port")]
        public int RemotePort { get; private set; }

        [JsonProperty(PropertyName = "Connection timeout (ms)")]
        public int ConnTimeoutMs { get; private set; }

        public ClientNetConfig()
        {
            this.Identity = "SR_MasterClient";
            this.RemoteAddress = "192.168.0.120";
            this.RemotePort = 5500;
            this.ConnTimeoutMs = 5000;
        }
    }
}
