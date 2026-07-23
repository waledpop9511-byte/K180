using System;
using System.Collections.Generic;
using System.Linq;
using Phoenix.FilterApp.Database.FilterDB;

namespace Phoenix.FilterApp.Agent.Managers
{
    public class GuiEventScheduleHelper
    {
        public static GuiEventScheduleDbRecord? FindClosestEventTime(List<GuiEventScheduleDbRecord> records, byte eventType)
        {
            GuiEventScheduleDbRecord? result = records.FirstOrDefault(
                record => record.Type == eventType);

            //No such event record exists at all... 
            if (result == null)
                return null;

            var now = new TimeSpan(DateTime.Now.Hour, DateTime.Now.Minute, DateTime.Now.Second);
            TimeSpan nearest = TimeSpan.MinValue;


            foreach (var record in records.Where(ev => ev.Type == eventType))
            {

                if (now.TotalSeconds > nearest.TotalSeconds)
                {
                    result = record;
                    nearest = new TimeSpan(record.StartTime.Hour, record.StartTime.Minute, record.StartTime.Second);
                }
            }

            return result;
        }

        public static bool IsEventRunning(List<GuiEventScheduleDbRecord> records, byte type)
        {
            foreach (var record in records.Where(ev => ev.Type == type))
            {
                var now = new TimeSpan(DateTime.Now.Hour, DateTime.Now.Minute, DateTime.Now.Second);
                var start = new TimeSpan(record.StartTime.Hour, record.StartTime.Minute, record.StartTime.Second);
                var end = new TimeSpan(record.StartTime.Hour, record.StartTime.Minute, record.StartTime.Second).
                    Add(TimeSpan.FromSeconds(record.DurationSec));

                if (now.TotalSeconds >= start.TotalSeconds && now.TotalSeconds <= end.TotalSeconds)
                    return true;
            }
            return false;
        }
    }
}
