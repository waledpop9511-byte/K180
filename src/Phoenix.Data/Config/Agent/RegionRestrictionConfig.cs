using System.Collections.Generic;
using Newtonsoft.Json;

namespace Phoenix.Data.Config.Agent
{
    [JsonObject(MemberSerialization.OptIn)]
    public class RegionRestrictionConfig
    {
        [JsonProperty(PropertyName = "Restrictions")]
        public List<RegionRestrictionDef> RegionRestrictions { get; private set; }

        public RegionRestrictionConfig()
        {
            RegionRestrictions = new List<RegionRestrictionDef>();
        }
    }
}
