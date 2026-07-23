using System;
using System.Collections.Generic;

namespace Phoenix.Shared.Scheduler
{
    public class DayOfWeekSchedulerItem : ISchedulerItem
    {
        public DayOfWeek Day { get; private set; }
        public List<HourlySchedulerItem> HourlySchedules { get; private set; }

        public event Action OnStarted;
        public event Action OnEnded;

        public DayOfWeekSchedulerItem(DayOfWeek dayOfWeek)
        {
            this.Day = dayOfWeek;
            this.HourlySchedules = new();
            this.OnStarted += () => { };
            this.OnEnded += () => { };
        }

        public void BindEvents()
        {
            foreach (var hourly in this.HourlySchedules)
            {
                hourly.OnStarted += this.OnStarted;
                hourly.OnEnded += this.OnEnded;
            }
        }

        public void FireEvents()
        {
            DateTime now = DateTime.Now;

            if (now.DayOfWeek == this.Day)
            {
                foreach (var dailyItem in this.HourlySchedules)
                    dailyItem.FireEvents();
            }
        }
    }
}
