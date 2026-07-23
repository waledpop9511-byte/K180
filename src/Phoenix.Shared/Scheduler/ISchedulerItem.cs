using System;

namespace Phoenix.Shared.Scheduler
{
    public interface ISchedulerItem
    {
        public event Action OnStarted;
        public event Action OnEnded;
    }
}
