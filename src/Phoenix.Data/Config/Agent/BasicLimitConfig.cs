using Newtonsoft.Json;

namespace Phoenix.Data.Config.Agent
{
    [JsonObject(MemberSerialization.OptIn)]
    public class BasicLimitConfig
    {
        [JsonProperty(PropertyName = "Disable academy creation")]
        public bool DisableAcademyCreation { get; private set; }

        [JsonProperty(PropertyName = "Disable joining academy")]
        public bool DisableAcademyJoining { get; private set; }

        [JsonProperty(PropertyName = "Disable zerk on fellow pet")]
        public bool DisableZerkOnFellowPet { get; private set; }

        [JsonProperty(PropertyName = "Disable fellow pet on job")]
        public bool DisableFellowPetOnJob { get; private set; }

        [JsonProperty(PropertyName = "Disable trace on job")]
        public bool DisableTraceOnJob { get; private set; }

        [JsonProperty(PropertyName = "Max alchemy item plus")]
        public int MaxAlchemyPlus { get; private set; }

        [JsonProperty(PropertyName = "Max guild member count")]
        public int MaxGuildMembers { get; private set; }

        [JsonProperty(PropertyName = "Max union member count")]
        public int MaxUnionMembers { get; private set; }

        [JsonProperty(PropertyName = "AFK timeout (seconds)")]
        public int AfkTimeoutSecs { get; private set; }

        [JsonProperty(PropertyName = "Flag world min entry level")]
        public byte FlagWorldMinEntryLevel { get; private set; }

        [JsonProperty(PropertyName = "Battle arena min entry level")]
        public byte BattleArenaMinEntryLevel { get; private set; }

        [JsonProperty(PropertyName = "Enable skill chain usage cooldown system")]
        public bool EnableSkillChainUsageCooldownSys { get; private set; }

        [JsonProperty(PropertyName = "Disable zerk usage while in job mode")]
        public bool DisableZerkOnJob { get; private set; }

        public BasicLimitConfig()
        {
            DisableAcademyCreation = false;
            DisableAcademyJoining = false;
            DisableZerkOnFellowPet = false;
            DisableFellowPetOnJob = false;
            DisableTraceOnJob = false;
            MaxAlchemyPlus = 32;
            MaxGuildMembers = 50;
            MaxUnionMembers = 5;

            AfkTimeoutSecs = 120;
            FlagWorldMinEntryLevel = 10;
            BattleArenaMinEntryLevel = 10;
            EnableSkillChainUsageCooldownSys = false;

            DisableZerkOnJob = false;
        }
    }
}
