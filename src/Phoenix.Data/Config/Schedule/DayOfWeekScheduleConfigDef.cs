using System;
using System.Collections.Generic;
using System.Linq;
using Newtonsoft.Json;

namespace Phoenix.Data.Config.Schedule
{
    [JsonObject(MemberSerialization.OptIn)]    
    public class DayOfWeekScheduleConfigDef
    {
        private IEnumerable<DayOfWeek> ParseDays()
        {
            List<DayOfWeek> days = new List<DayOfWeek>();
            string[] namesSplit = this.DayNames.Split(new char[] { ',' });

            for(int i = 0; i < namesSplit.Length; i++)
            {
                string day = namesSplit[i].Trim();

                if(day == "AllDays")
                {
                    days = Enum.GetValues<DayOfWeek>().ToList();
                    break;
                }
                else
                {
                    if (Enum.TryParse<DayOfWeek>(day, out DayOfWeek tmp))
                        days.Add(tmp);
                }
            }    
            return days;
        }


        [JsonProperty(PropertyName = "Days")]
        public string DayNames { get; init; }

        public IEnumerable<DayOfWeek> DaysOfWeek => ParseDays();

        [JsonProperty(PropertyName = "Time")]
        public List<HourlyScheduleConfigDef> TimeDefs { get; init; }
        
        public DayOfWeekScheduleConfigDef()
        {
            this.DayNames = "AllDays";
            this.TimeDefs = new List<HourlyScheduleConfigDef>();
        }

        public DayOfWeekScheduleConfigDef(string dayNames, List<HourlyScheduleConfigDef> dailyDef)
        {
            this.DayNames = dayNames;
            this.TimeDefs = dailyDef;

        }
    }
}
