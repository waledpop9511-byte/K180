using System;
using NLog;

namespace Phoenix.Shared.Scheduler
{
    public class HourlySchedulerItem : ISchedulerItem
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public bool IsStarted { get; private set; }

        public int StartHour { get; init; }
        public int StartMinute { get; init; }
        public int EndHour { get; init; }
        public int EndMinute { get; init; }

        public event Action OnStarted;
        public event Action OnEnded;

        public HourlySchedulerItem(int startHour, int startMinute, int endHour, int endMinute)
        {
            this.IsStarted = false;
            this.StartHour = startHour;
            this.StartMinute = startMinute;
            this.EndHour = endHour;
            this.EndMinute = endMinute;
            this.OnStarted += () => { };
            this.OnEnded += () => { };
        }

        private HourlySchedulerItem()
        {

        }

        //Fires events on demand.
        public void FireEvents()
        {
            DateTime now = DateTime.Now;

            bool isInTimeRange = false;

            TimeSpan startTime = new(StartHour, StartMinute, seconds: 0);
            TimeSpan endTime = new(EndHour, EndMinute, seconds: 0);
            TimeSpan nowTime = new(now.Hour, now.Minute, seconds: 0);

            if (nowTime.Ticks >= startTime.Ticks && nowTime.Ticks < endTime.Ticks)
                isInTimeRange = true;


            if (isInTimeRange)
            {
                if (!this.IsStarted)
                {
                    try
                    {
                        this.OnStarted();
                    }
                    catch (Exception ex)
                    {
                        Logger.Error(ex, $"Failed to fire one or multiple {nameof(OnStarted)} event handlers.");
                    }
                    IsStarted = true;
                }
            }
            else
            {
                if (IsStarted)
                {
                    try
                    {
                        this.OnEnded();
                    }
                    catch (Exception ex)
                    {
                        Logger.Error(ex, $"Failed to fire one or multiple {nameof(OnEnded)} event handlers.");
                    }
                    IsStarted = false;
                }
            }
        }
    }

}
