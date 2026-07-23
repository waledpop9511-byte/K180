using System.Collections.Generic;
using Newtonsoft.Json;

namespace Phoenix.Data.Config.Agent
{
    [JsonObject(MemberSerialization = MemberSerialization.OptIn)]
    public class TimedItemUseRestrictionsConfig
    {
        [JsonProperty(PropertyName = "Enable the system")]
        public bool Enabled { get; private set; }

        [JsonProperty("RefItemIDs disabled in job mode")]
        public List<int> DisableOnJobRefItemIDs { get; private set; }

        [JsonProperty(PropertyName = "RefItemIDs disabled in fortress")]
        public List<int> DisableOnFortressRefItemIDs { get; private set; }

        [JsonProperty(PropertyName = "RefItemIDs disabled in battle arena")]
        public List<int> DisableOnBattleArenaRefItemIDs { get; private set; }

        public TimedItemUseRestrictionsConfig()
        {
            Enabled = false;
            DisableOnJobRefItemIDs = new();
            DisableOnFortressRefItemIDs = new();
            DisableOnBattleArenaRefItemIDs = new();
        }

        public void LoadDefaults()
        {
            //TODO: Add some items for demo.
            DisableOnJobRefItemIDs.Add(42097);
            DisableOnJobRefItemIDs.Add(35567);

            DisableOnFortressRefItemIDs.Add(42097);
            DisableOnFortressRefItemIDs.Add(35567);

            DisableOnBattleArenaRefItemIDs.Add(42097);
            DisableOnBattleArenaRefItemIDs.Add(35567);


        }
    }
}
