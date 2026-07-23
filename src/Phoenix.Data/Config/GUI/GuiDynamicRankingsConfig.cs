using System.Collections.Generic;
using Newtonsoft.Json;

namespace Phoenix.Data.Config.GUI
{
    [JsonObject(MemberSerialization = MemberSerialization.OptIn)]
    public class GuiDynamicRankingsConfig
    {
        /*
        [JsonProperty(PropertyName = "Daily refresh hour")]
        public int DailyRefreshHour { get; private set; }

        [JsonProperty(PropertyName = "Daily refresh minute")]
        public int DailyRefreshMinute { get; private set; }
        */

        [JsonProperty(PropertyName = "Refresh times")]
        public List<string> RefreshTimes { get; private set; }


        //In MS, week starts with sunday.
        [JsonProperty(PropertyName = "Weekly reset day (0 = Sunday, 1 = Monday etc)")]
        public int WeeklyResetDayNr { get; private set; }

        [JsonProperty(PropertyName = "Weekly reset hour")]
        public int WeeklyResetHour { get; private set; }

        [JsonProperty(PropertyName = "Weekly reset minute")]
        public int WeeklyResetMinute { get; private set; }

        //In MS, week starts with sunday.
        [JsonProperty(PropertyName = "Reward day (0 = Sunday, 1 = Monday etc)")]
        public int RewardDayNr { get; private set; }

        [JsonProperty(PropertyName = "Reward hour")]
        public int RewardHour { get; private set; }

        [JsonProperty(PropertyName = "Reward minute")]
        public int RewardMinute { get; private set; }


        [JsonProperty(PropertyName = "Delay for client reset request (ms)")]
        public int ClientRefreshDelayMs { get; private set; }

        public GuiDynamicRankingsConfig()
        {
            //Every day, midnight.
            //this.DailyRefreshHour = 23;
            //this.DailyRefreshMinute = 0;

            RefreshTimes = new List<string>();

            //Monday, midnight. Need to be done before refresh at that hour.
            WeeklyResetDayNr = 1;
            WeeklyResetHour = 12;
            WeeklyResetMinute = 0;

            //Monday, 30 minutes before midnight.
            RewardDayNr = 1;
            RewardHour = 11;
            RewardMinute = 30;

            //Delay for preventing players spamming the refresh button.
            ClientRefreshDelayMs = 1000;
        }

        public void LoadDefaults()
        {
            RefreshTimes.AddRange(
                new string[] { "19:00", "20:00", "21:00" });
        }
    }
}
