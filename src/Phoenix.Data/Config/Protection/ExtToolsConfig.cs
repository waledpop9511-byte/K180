using System.Collections.Generic;
using Newtonsoft.Json;

namespace Phoenix.Data.Config.Protection
{
    [JsonObject(MemberSerialization.OptIn)]
    public class ExtToolsConfig
    {
        [JsonProperty(PropertyName = "Enable the system")]
        public bool EnableSystem { get; private set; }

        [JsonProperty(PropertyName = "Allow jobbing when using external tool")]
        public bool AllowJobbingWithExtTool { get; private set; }

        [JsonProperty(PropertyName = "Region ids excluded from external tool checks")]
        public List<short> ExtToolCheckExcludedRegions { get; private set; }

        //This overrides ExtToolsRegionRestrictionDef.
        [JsonProperty(PropertyName = "Enable or disable external tool region restrictions")]
        public bool EnableExtToolRegionRestrictions { get; private set; }

        [JsonProperty(PropertyName = "Restrtricted region IDs")]
        public List<short> RestrictedRegionIDs { get; private set; }

        public ExtToolsConfig()
        {
            EnableSystem = false;
            AllowJobbingWithExtTool = true;
            ExtToolCheckExcludedRegions = new List<short>();
            EnableExtToolRegionRestrictions = false;
            RestrictedRegionIDs = new List<short>();
        }

        public void LoadDefaults()
        {
            RestrictedRegionIDs.Add(25000);
        }
    }
}
