using System.Collections.Generic;
using Newtonsoft.Json;

namespace Phoenix.Data.Config
{
    [JsonObject(MemberSerialization.OptIn)]
    public class DevModeShardConfig
    {
        [JsonProperty(PropertyName = "Shard ID")]
        public ushort ShardID { get; private set; }

        [JsonProperty(PropertyName = "Enable on startup")]
        public bool EnableOnStartup { get; private set; }

        public DevModeShardConfig()
        {
            ShardID = 64;
            EnableOnStartup = false;
        }
    }

    [JsonObject(MemberSerialization.OptIn)]
    public class DevModeConfig
    {
        [JsonProperty(PropertyName = "Dev mode config")]
        public List<DevModeShardConfig> PerShardConfig { get; private set; }

        public DevModeConfig()
        {
            PerShardConfig = new List<DevModeShardConfig>();
        }

        public void LoadDefaults()
        {
            //load default 64 / false
            PerShardConfig.Add(new DevModeShardConfig());
        }
    }
}
