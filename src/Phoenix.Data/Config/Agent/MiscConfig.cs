using Newtonsoft.Json;


namespace Phoenix.Data.Config.Agent
{
    [JsonObject(MemberSerialization = MemberSerialization.OptIn)]
    public class MiscConfig
    {
        [JsonProperty(PropertyName = "Enable hide cloth region system")]
        public bool EnableHideClothRegionSys { get; set; }

        [JsonProperty(PropertyName = "Enable custom academy rankings")]
        public bool EnableCustomAcademyRankings { get; private set; }

        [JsonProperty(PropertyName = "Require premium to use repair hammer (ch race)")]
        public bool ReqPremToUseRepairHammerCh { get; private set; }

        [JsonProperty(PropertyName = "Require premium to use repari hammer (eu race)")]
        public bool ReqPremToUseRepairHammerEu { get; private set; }

        [JsonProperty(PropertyName = "Enable AFK bubbles")]
        public bool EnableAfkBubbles { get; private set; }

        [JsonProperty(PropertyName = "Time (sec) before AFK bubble appearance")]
        public int AfkBubbleSecsBeforeAppear { get; private set; }

        [JsonProperty(PropertyName = "Enable account locking system")]
        public bool EnableAccountLockSys { get; private set; }

        [JsonProperty(PropertyName = "Enable check can be in this party feature")]
        public bool EnableCheckCanBeInThisParty { get; private set; }

        public MiscConfig()
        {
            this.EnableHideClothRegionSys = false;
            this.EnableCustomAcademyRankings = false;
            this.ReqPremToUseRepairHammerCh = false;
            this.ReqPremToUseRepairHammerEu = false;
            this.EnableAfkBubbles = false;
            this.AfkBubbleSecsBeforeAppear = 15;
            this.EnableAccountLockSys = false;
            this.EnableCheckCanBeInThisParty = false;
        }
    }
}
