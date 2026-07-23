using Newtonsoft.Json;

namespace Phoenix.Data.Config.Schedule
{
    [JsonObject(MemberSerialization.OptIn)]
    public class HourlyScheduleConfigDef
    {
        [JsonProperty(PropertyName = "Start hour")]
        public int StartHour { get; init; }

        [JsonProperty(PropertyName = "Start minute")]
        public int StartMinute { get; init; }

        [JsonProperty(PropertyName = "End hour")]
        public int EndHour { get; init; }

        [JsonProperty(PropertyName = "End minute")]
        public int EndMinute { get; init; }

        public HourlyScheduleConfigDef()
        {
            StartHour = 12;
            StartMinute = 15;
            EndHour = 12;
            EndMinute = 55;
        }

        public HourlyScheduleConfigDef(int startHour, int startMinute, int endHour, int endMinute)
        {
            StartHour = startHour;
            StartMinute = startMinute;
            EndHour = endHour;
            EndMinute = endMinute;
        }
    }
}
