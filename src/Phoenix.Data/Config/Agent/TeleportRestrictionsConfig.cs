using System.Collections.Generic;
using Newtonsoft.Json;
using Phoenix.Data.Config.Schedule;

namespace Phoenix.Data.Config.Agent
{
    [JsonObject(MemberSerialization.OptIn)]
    public class TeleportRestrictionsConfig
    {
        [JsonProperty(PropertyName = "Usage conditions")]
        public List<TeleportRestrictionDef> TeleportUsageConditions { get; private set; }

        public TeleportRestrictionsConfig()
        {
            TeleportUsageConditions = new List<TeleportRestrictionDef>();
        }

        //NOTE: GATE_BATTLE_ROYALE
        public void LoadDefaults()
        {
            var restriction = new TeleportRestrictionDef(225,
                false, dueTime: false, false, false);

             restriction.AllowedEntryTimes.Add(
             new DayOfWeekScheduleConfigDef(
                 "Monday, Tuesday",
                 new List<HourlyScheduleConfigDef>()
                 {
                        new HourlyScheduleConfigDef(15, 00, 16, 00),
                        new HourlyScheduleConfigDef(16, 30, 16, 50)
                 }));


            TeleportUsageConditions.Add(restriction);
        }
    }
}
