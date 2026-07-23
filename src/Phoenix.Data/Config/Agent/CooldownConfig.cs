using Newtonsoft.Json;

namespace Phoenix.Data.Config.Agent
{
    [JsonObject(MemberSerialization.OptIn)]
    public class CooldownConfig
    {
        [JsonProperty(PropertyName = "Battle state cooldown (seconds)")]
        public int BattleStateCooldownSec { get; init; }

        public CooldownConfig()
        {
            BattleStateCooldownSec = 20;
        }
    }
}