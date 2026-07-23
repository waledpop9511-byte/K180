using System;
using Newtonsoft.Json;

namespace Phoenix.Data.Config.Agent
{

    [Flags]
    public enum RegionRestrictionType : int
    {
        None = 0,
        DisableTradeGoodsDrop = 1,
        DisableAfk = 2,
        DisableZerk = 4,
        DisableSkill = 8,
        DisableItem = 16,
        DisableParty = 32,
        DisableTrace = 64,
        DisableJoinPartyOfOtherRace = 128,
        RequireJobSuit = 256
    }


    [JsonObject(MemberSerialization.OptIn)]
    public class RegionRestrictionDef
    {
        [JsonProperty(PropertyName = "Region ID")]
        public short RegionID { get; private set; }

        [JsonProperty(PropertyName = "Disable trade goods drop")]
        public bool DisableTradeGoodsDrop { get; set; }

        [JsonProperty(PropertyName = "Disable afk")]
        public bool DisableAfk { get; set; }

        [JsonProperty(PropertyName = "Disable zerk")]
        public bool DisableZerk { get; set; }

        /*
        [JsonProperty(PropertyName = "Use disabled skill list")]
        public bool DisableSkill { get; set; }

        [JsonProperty(PropertyName = "Use disabled item list")]
        public bool DisableItem { get; set; }
        */

        [JsonProperty(PropertyName = "Disable party")]
        public bool DisableParty { get; set; }

        [JsonProperty(PropertyName = "Disable trace")]
        public bool DisableTrace { get; set; }

        [JsonProperty(PropertyName = "Disable joining party of other race")]
        public bool DisableJoinPartyOfOtherRace { get; set; }

        /*
        [JsonProperty(PropertyName = "Skill restrictions")]
        public List<RegionRestrictedSkillDef> SkillRestrictions { get; private set; }

        [JsonProperty(PropertyName = "Item restrictions")]
        public List<RegionRestrictedItemDef> ItemRestrictions { get; private set; }
        */

        /*
        //This is only used to block interactions like moving / using skills.
        [JsonProperty(PropertyName = "HWID limit (for interaction blocking) in job mode")]
        public int HwidLimitForInteractionBlockInJobMode { get; private set; }
        */

        [JsonProperty(PropertyName = "HWID limit (on spawn, disconnects player)")]
        public int HwidLimitNormal { get; private set; }

        [JsonProperty(PropertyName = "Require job suit")]
        public bool RequireJobSuit { get; private set; }

        public RegionRestrictionDef()
        {
            RegionID = 0;

            DisableTradeGoodsDrop = false;
            DisableAfk = false;
            DisableZerk = false;
            //this.DisableSkill = false;
            //this.DisableItem = false;
            DisableParty = false;
            DisableTrace = false;
            DisableJoinPartyOfOtherRace = false;

            //this.SkillRestrictions = new List<RegionRestrictedSkillDef>();
            //this.ItemRestrictions = new List<RegionRestrictedItemDef>();
            //this.HwidLimitForInteractionBlockInJobMode = 5000;
            HwidLimitNormal = 5000;
            RequireJobSuit = false;
        }

        public RegionRestrictionDef(RegionRestrictionType restriction, short regionID)
        {
            RegionID = regionID;

            DisableTradeGoodsDrop = restriction.HasFlag(RegionRestrictionType.DisableTradeGoodsDrop);
            DisableAfk = restriction.HasFlag(RegionRestrictionType.DisableAfk);
            DisableZerk = restriction.HasFlag(RegionRestrictionType.DisableZerk);
            //this.DisableSkill = restriction.HasFlag(RegionRestrictionType.DisableSkill);
            //this.DisableItem = restriction.HasFlag(RegionRestrictionType.DisableItem);
            DisableParty = restriction.HasFlag(RegionRestrictionType.DisableParty);
            DisableTrace = restriction.HasFlag(RegionRestrictionType.DisableTrace);
            DisableJoinPartyOfOtherRace = restriction.HasFlag(RegionRestrictionType.DisableJoinPartyOfOtherRace);

            //this.SkillRestrictions = new List<RegionRestrictedSkillDef>();
            //this.ItemRestrictions = new List<RegionRestrictedItemDef>();
            //this.HwidLimitForInteractionBlockInJobMode = 5000;
            HwidLimitNormal = 5000;
            RequireJobSuit = false;
        }
    }
}
