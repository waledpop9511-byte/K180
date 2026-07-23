using Newtonsoft.Json;

namespace Phoenix.Data.Config
{
    [JsonObject(MemberSerialization.OptIn)]
    public class DebugConfig
    {
        [JsonProperty(PropertyName = "Enable or disable logging of last packets before DC")]
        public bool LogLastPacketsBeforeDisconnect { get; private set; }

        public DebugConfig()
        {
            LogLastPacketsBeforeDisconnect = false;
        }
    }
}
