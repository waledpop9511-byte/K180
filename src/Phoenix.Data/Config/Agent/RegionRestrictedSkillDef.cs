using Newtonsoft.Json;

namespace Phoenix.Data.Config.Agent
{
    [JsonObject(MemberSerialization.OptIn)]
    public class RegionRestrictedSkillDef
    {
        [JsonProperty(PropertyName = "RefSkillID")]
        public int RefSkillID { get; init; }

        public RegionRestrictedSkillDef()
        {
            RefSkillID = 0;
        }

        public RegionRestrictedSkillDef(int refSkillID)
        {
            RefSkillID = refSkillID;
        }
    }
}
