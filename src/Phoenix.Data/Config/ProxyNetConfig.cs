using Newtonsoft.Json;

namespace Phoenix.Data.Config
{
    [JsonObject(MemberSerialization.OptIn)]
    public class ProxyNetConfig
    {
        [JsonProperty(PropertyName = "Bind address")]
        public string BindAddress { get; init; }

        [JsonProperty(PropertyName = "Bind port")]
        public int BindPort { get; init; }

        [JsonProperty(PropertyName = "Remote address")]
        public string RemoteAddress { get; init; }

        [JsonProperty(PropertyName = "Remote port")]
        public int RemotePort { get; init; }

        [JsonProperty(PropertyName = "Listener backlog")]
        public int ListenerBacklog { get; init; }

        [JsonProperty(PropertyName = "Max connections")]
        public int MaxConnections { get; init; }

        [JsonProperty(PropertyName = "Max connections per IP")]
        public int MaxConnectionsPerIP { get; init; }

        [JsonProperty(PropertyName = "Remote conn timeout")]
        public int RemoteConnTimeout { get; init; }

        [JsonProperty(PropertyName = "Max packets per second")]
        public int MaxPacketsPerSec { get; init; }

        [JsonProperty(PropertyName = "Max bytes per second")]
        public int MaxBytesPerSec { get; init; }

        [JsonProperty(PropertyName = "Max msg handler execution time before report lag (ms)")]
        public int MsgHandlerExecTimeReportMs { get; init; }

        [JsonProperty(PropertyName = "Enable block PPS/BPS abuser IP")]
        public bool BlockPpsBpsAbuser { get; private set; }

        [JsonProperty(PropertyName = "Conn count per IP / Minute")]
        public int MaxConnCountPerIpMinute { get; private set; }

        [JsonProperty(PropertyName = "Block conn per IP / Minute abuser")]
        public bool BlockMaxConnPerIpMinuteAbuser { get; private set; }

        [JsonProperty(PropertyName = "Block conn per IP / Minute abuser FW rule name")]
        public string BlockConnPerIpAbuserFwRuleName { get; private set; }

        public ProxyNetConfig()
        {
            BindAddress = "0.0.0.0";
            BindPort = 5000;
            RemoteAddress = "192.168.0.130";
            RemotePort = 15779;
            ListenerBacklog = 50;
            MaxConnections = 1000;
            MaxConnectionsPerIP = 25;
            RemoteConnTimeout = 10000;

            //NOTE: Max PPS/BPS is a experimental feature, needs to be tested.
            MaxPacketsPerSec = 50;
            //100k should be ok (20kb/s)
            MaxBytesPerSec = 10000;

            //Msg handler lag detector.
            MsgHandlerExecTimeReportMs = 5000;

            BlockPpsBpsAbuser = false;

            MaxConnCountPerIpMinute = 100;
            BlockMaxConnPerIpMinuteAbuser = false;
            BlockConnPerIpAbuserFwRuleName = "#Phoenix.FirewallApp - CPM";
        }
    }
}
