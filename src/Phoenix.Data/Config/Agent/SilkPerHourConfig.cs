using Newtonsoft.Json;

namespace Phoenix.Data.Config.Agent
{
    [JsonObject(MemberSerialization.OptIn)]
    public class SilkPerHourConfig
    {
        [JsonProperty(PropertyName = "Enable silk per hour system")]
        public bool Enabled { get; init; }

        [JsonProperty(PropertyName = "Player level requirement")]
        public int PlayerLevelReq { get; init; }

        [JsonProperty(PropertyName = "HWID limit")]
        public int HwidLimit { get; init; }

        [JsonProperty(PropertyName = "Update interval (minutes)")]
        public int UpdateIntervalMins { get; init; }

        [JsonProperty(PropertyName = "Silk per hour (own)")]
        public int SilkOwnPerHour { get; init; }

        [JsonProperty(PropertyName = "Silk per hour (gift)")]
        public int SilkGiftPerHour { get; init; }

        [JsonProperty(PropertyName = "Silk per hour (point)")]
        public int SilkPointPerHour { get; init; }

        public SilkPerHourConfig()
        {
            Enabled = false;
            PlayerLevelReq = 1;
            HwidLimit = 2;
            UpdateIntervalMins = 5;

            SilkOwnPerHour = 1;
            SilkGiftPerHour = 0;
            SilkPointPerHour = 0;
        }
    }
}
