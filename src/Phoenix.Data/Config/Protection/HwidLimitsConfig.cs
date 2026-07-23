using Newtonsoft.Json;

namespace Phoenix.Data.Config.Protection
{
    [JsonObject(MemberSerialization.OptIn)]
    public class HwidLimitsConfig
    {
        [JsonProperty(PropertyName = "Max players per PC")]
        public int MaxPlayersPerPC { get; private set; }

        [JsonProperty(PropertyName = "Max players on job per PC")]
        public int MaxPlayersOnJobPerPC { get; private set; }

        [JsonProperty(PropertyName = "Max players on CTF per PC")]
        public int MaxPlayersOnCtfPerPC { get; private set; }

        [JsonProperty(PropertyName = "Max players on Battle Arena per PC")]
        public int MaxPlayersOnBattleArenaPerPC { get; private set; }

        [JsonProperty(PropertyName = "Max players on fortress per PC")]
        public int MaxPlayersOnFortPerPC { get; private set; }

        [JsonProperty(PropertyName = "Max players on roc per PC")]
        public int MaxPlayersOnRocPerPC { get; private set; }

        [JsonProperty(PropertyName = "Max players on survival desert per PC")]
        public int MaxPlayersOnSurvivalDesertPerPC { get; private set; }

        [JsonProperty(PropertyName = "Max players on survival palace per PC")]
        public int MaxPlayersOnSurvivalPalacePerPC { get; private set; }

        [JsonProperty(PropertyName = "Max players on battle arena (score) per pc")]
        public int MaxPlayersOnBattleArenaScorePerPC { get; private set; }

        [JsonProperty(PropertyName = "Max players per PC with ext tools")]
        public int MaxPlayersPerPcWithExtTools { get; private set; }

        public HwidLimitsConfig()
        {
            MaxPlayersPerPC = 3;
            MaxPlayersOnJobPerPC = 1;
            MaxPlayersOnCtfPerPC = 1;
            MaxPlayersOnBattleArenaPerPC = 1;
            MaxPlayersOnFortPerPC = 1;
            MaxPlayersOnRocPerPC = 1;

            MaxPlayersOnSurvivalDesertPerPC = 1;
            MaxPlayersOnSurvivalPalacePerPC = 1;
            MaxPlayersOnBattleArenaScorePerPC = 1;

            MaxPlayersPerPcWithExtTools = 2;
        }
    }
}
