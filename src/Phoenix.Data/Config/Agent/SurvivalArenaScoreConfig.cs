using System.Collections.Generic;
using Newtonsoft.Json;
using Phoenix.Data.Config.Interfaces;
using Phoenix.Data.Config.Schedule;

namespace Phoenix.Data.Config.Agent
{
    [JsonObject(MemberSerialization.OptIn)]
    public class SurvivalArenaScoreConfig : IManagedEventZoneConfig
    {
        #region IManagedEventZoneConfig

        [JsonProperty(PropertyName = "Enable or disable survival arena score event")]
        public bool Enabled { get; private set; }

        [JsonProperty(PropertyName = "Region IDs")]
        public List<short> RegionIDs { get; private set; }

        [JsonProperty(PropertyName = "Survival arena score opened msg")]
        public string OpenedMsg { get; private set; }

        [JsonProperty(PropertyName = "Survival arena score closed msg")]
        public string ClosedMsg { get; private set; }

        [JsonProperty(PropertyName = "Schedule definitions")]
        public List<DayOfWeekScheduleConfigDef> ScheduleDefinitions { get; private set; }

        [JsonProperty(PropertyName = "Enable daily join count limits")]
        public bool EnableDailyJoinCountLimits { get; private set; }

        [JsonProperty(PropertyName = "Chinese char daily join limit (per hwid)")]
        public int ChDailyJoinCountLimit { get; private set; }

        [JsonProperty(PropertyName = "European char daily join limit (per hwid)")]
        public int EuDailyJoinCountLimit { get; private set; }

        [JsonProperty(PropertyName = "Enable daily playtime limits")]
        public bool EnableDailyPlayTimeLimits { get; private set; }

        [JsonProperty(PropertyName = "Total daily playtime limit (minutes)")]
        public int HwidDailyPlayTimeLimitMins { get; private set; }

        [JsonProperty(PropertyName = "Playtime daily limit for chinese race (minutes)")]
        public int ChDailyPlayTimeLimitMins { get; private set; }

        [JsonProperty(PropertyName = "Playtime daily limit for european race (minutes)")]
        public int EuDailyPlayTimeLimitMins { get; private set; }

        #endregion

        public SurvivalArenaScoreConfig()
        {
            Enabled = false;
            RegionIDs = new List<short>();
            OpenedMsg = "The Survival Arena (Score) is now open.";
            ClosedMsg = "The Survival Arena (Score) is now closed.";
            ScheduleDefinitions = new List<DayOfWeekScheduleConfigDef>();

            //Join count restrictions
            EnableDailyJoinCountLimits = false;
            ChDailyJoinCountLimit = 10;
            EuDailyJoinCountLimit = 1;

            //Playtime restrictions
            EnableDailyPlayTimeLimits = false;
            HwidDailyPlayTimeLimitMins = 90;
            ChDailyPlayTimeLimitMins = 90;
            EuDailyPlayTimeLimitMins = 60;
        }

        public void LoadDefaults()
        {
            RegionIDs.Add(1515);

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
