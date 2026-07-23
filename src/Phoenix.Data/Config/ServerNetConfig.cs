using Newtonsoft.Json;

namespace Phoenix.Data.Config
{
    [JsonObject(MemberSerialization = MemberSerialization.OptIn)]
    public class ServerNetConfig
    {
        [JsonProperty(PropertyName = "Bind address")]
        public string BindAddress { get; protected set; }

        [JsonProperty(PropertyName = "Bind port")]
        public int BindPort { get; protected set; }

        [JsonProperty(PropertyName = "Socket listener backlog")]
        public int ListenerBacklog { get; protected set; }

        [JsonProperty(PropertyName = "Max connections")]
        public int MaxConnections { get; protected set; }

        [JsonProperty(PropertyName = "Max msg handler execution time before report lag (ms)]")]
        public int MsgHandlerExecTimeReportMs { get; protected set; }

        public ServerNetConfig()
        {
            this.BindAddress = "0.0.0.0";
            this.BindPort = 5500;
            this.ListenerBacklog = 50;
            this.MaxConnections = 50;
            this.MsgHandlerExecTimeReportMs = 5000;
        }
    }
}
