using System.Collections.Generic;
using System.Threading;
using System.Threading.Tasks;
using NLog;

namespace Phoenix.Shared.Scheduler
{
    //The pricision is limited to about 1 second.
    public class Scheduler
    {
        //Each second.
        private const int SchedulePollIntervalMs = 1000;
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private readonly List<HourlySchedulerItem> _hourlySchedulerItems;
        private readonly List<DayOfWeekSchedulerItem> _dayOfWeekSchedulerItems;

        private Task _workerTask;
        private readonly CancellationTokenSource _cts;

        public Scheduler()
        {
            _hourlySchedulerItems = new();
            _dayOfWeekSchedulerItems = new();
            _cts = new();
        }

        public void Start()
        {
            var startupMre = new ManualResetEventSlim(initialState: false);

            _workerTask = Task.Factory.StartNew(
                () => WorkerTask(startupMre),
                _cts.Token, TaskCreationOptions.LongRunning, TaskScheduler.Default
                );

            //Wait for the worker task to actually start.
            startupMre.Wait();

            Logger.Trace("Scheduler worker task has started.");
        }

        public void AddHourlyItem(HourlySchedulerItem item) => _hourlySchedulerItems.Add(item);
        public void AddDayOfWeekItem(DayOfWeekSchedulerItem item) => _dayOfWeekSchedulerItems.Add(item);

        private async void WorkerTask(ManualResetEventSlim startupMre)
        {
            //Signal that the task has actually started.
            startupMre.Set();

            while (!_cts.IsCancellationRequested)
            {
                _hourlySchedulerItems.ForEach(item => item.FireEvents());
                _dayOfWeekSchedulerItems.ForEach(item => item.FireEvents());

                await Task.Delay(SchedulePollIntervalMs).ConfigureAwait(false);
            }
        }
    }
}
