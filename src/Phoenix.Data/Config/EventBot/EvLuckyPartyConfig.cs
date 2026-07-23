using System.Collections.Generic;
using Newtonsoft.Json;
using Phoenix.Data.Config.Schedule;

namespace Phoenix.Data.Config.EventBot
{
    [JsonObject(MemberSerialization.OptIn)]
    public class EvLuckyPartyConfig
    {
        [JsonProperty(PropertyName = "Enable or disable the lucky party system")]
        public bool Enabled { get; private set; }

        [JsonProperty(PropertyName = "Min random party id range")]
        public int MinRandomPartyIdRange { get; private set; }

        [JsonProperty(PropertyName = "Max random party id range")]
        public int MaxRandomPartyIdRange { get; private set; }

        [JsonProperty(PropertyName = "Schedule definitions")]
        public List<DayOfWeekScheduleConfigDef> ScheduleDefinitions { get; private set; }

        public EvLuckyPartyConfig()
        {
            this.Enabled = false;
            this.MinRandomPartyIdRange = 30;
            this.MaxRandomPartyIdRange = 100;
            this.ScheduleDefinitions = new List<DayOfWeekScheduleConfigDef>();
        }

        public void LoadDefaults()
        {
            this.Enabled = false;
            this.MinRandomPartyIdRange = 30;
            this.MaxRandomPartyIdRange = 100;

            ScheduleDefinitions.Add(
                 new DayOfWeekScheduleConfigDef(
                     "Monday, Tuesday",
                     new List<HourlyScheduleConfigDef>()
                     {
                        new HourlyScheduleConfigDef(15, 00, 16, 00),
                        new HourlyScheduleConfigDef(16, 30, 16, 50)
                     }));
        }
    }
}
