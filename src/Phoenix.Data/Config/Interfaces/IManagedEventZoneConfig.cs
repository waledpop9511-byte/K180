using System.Collections.Generic;
using Phoenix.Data.Config.Schedule;

namespace Phoenix.Data.Config.Interfaces
{
    public interface IManagedEventZoneConfig
    {
        bool Enabled { get; }
        List<short> RegionIDs { get; }
        string OpenedMsg { get; }
        string ClosedMsg { get; }
        public List<DayOfWeekScheduleConfigDef> ScheduleDefinitions { get; }
        bool EnableDailyJoinCountLimits { get; }
        int ChDailyJoinCountLimit { get; }
        int EuDailyJoinCountLimit { get; }
        bool EnableDailyPlayTimeLimits { get; }
        int HwidDailyPlayTimeLimitMins { get; }
        int ChDailyPlayTimeLimitMins { get; }
        int EuDailyPlayTimeLimitMins { get; }

        void LoadDefaults();
    }
}
