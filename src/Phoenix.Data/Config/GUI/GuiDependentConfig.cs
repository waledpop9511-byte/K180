using Newtonsoft.Json;

namespace Phoenix.Data.Config.GUI
{
    [JsonObject(MemberSerialization.OptIn)]
    public class GuiDependentConfig
    {
        [JsonProperty(PropertyName = "Enable pin system on login")]
        public bool EnableLoginPinSystem { get; private set; }

        [JsonProperty(PropertyName = "Enable the title manager")]
        public bool EnableTitleManager
        { get; private set; }

        [JsonProperty(PropertyName = "Enable the grant name manager")]
        public bool EnableGrantNameManager
        { get; private set; }

        [JsonProperty(PropertyName = "Enable the unique history")]
        public bool EnableUniqueHistory
        { get; private set; }

        [JsonProperty(PropertyName = "Enable dynamic ranking")]
        public bool EnableDynamicRanking
        { get; private set; }

        [JsonProperty(PropertyName = "Enable fortress kill rankings")]
        public bool EnableFortressKillRankings
        { get; private set; }

        [JsonProperty(PropertyName = "Enable unique damage meter")]
        public bool EnableUniqueDamage
        { get; private set; }

        [JsonProperty(PropertyName = "Enable custom char icons")]
        public bool EnableCustomCharIcons
        { get; private set; }

        [JsonProperty(PropertyName = "Enable charname colors (By DB)")]
        public bool EnableCharnameColorsByDB
        { get; private set; }

        [JsonProperty(PropertyName = "Enable event schedule")]
        public bool EnableEventSchedule
        { get; private set; }

        public GuiDependentConfig()
        {
            EnableLoginPinSystem = false;
            EnableTitleManager = true;
            EnableGrantNameManager = true;
            EnableUniqueHistory = true;
            EnableDynamicRanking = true;
            EnableFortressKillRankings = true;
            EnableUniqueDamage = true;
            EnableCustomCharIcons = true;
            EnableCharnameColorsByDB = true;
            EnableEventSchedule = true;
        }
    }
}
