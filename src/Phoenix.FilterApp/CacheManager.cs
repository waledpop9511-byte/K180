using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Threading;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config.GUI;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;

namespace Phoenix.FilterApp
{
    //TODO: Cache refresh worker tasks.
    class CacheManager
    {
        //Meh, dont wanna use timespan for this particular class, well.. not for our needs.
        private struct RefreshTime : IEquatable<RefreshTime>
        {
            public int Hour;
            public int Minute;
            public int DayOfWeek;

            public RefreshTime(int hour, int minute, int dayOfWeek)
            {
                Hour = hour;
                Minute = minute;
                DayOfWeek = dayOfWeek;
            }

            //Interface stuff.
            public bool Equals(RefreshTime other) =>
                Hour == other.Hour && Minute == other.Minute && DayOfWeek == other.DayOfWeek;
            public override bool Equals(object obj) => obj is RefreshTime && Equals((RefreshTime)obj);
            public override int GetHashCode() => (Hour, Minute, DayOfWeek).GetHashCode();

            //Operator overloads.
            public static bool operator ==(RefreshTime lhs, RefreshTime rhs) => lhs.Equals(rhs);
            public static bool operator !=(RefreshTime lhs, RefreshTime rhs) => !lhs.Equals(rhs);
        }

        private const int CacheRefreshPassIntervalMs = 3000;

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private static CancellationTokenSource CancellationTokenSource;
        private static Task RefreshTask;

        //Temporal, probably removed later.. 
        //-1 = Never refreshed yet.
        private static RefreshTime LastDynamicRankingsRefresh;
        private static RefreshTime LastDynamicRankingsReset;
        private static RefreshTime LastDynamicRankingsReward;


        //NOTE: This dictionary itself is TS, but the values not (list).
        public static ConcurrentDictionary<DynamicRankingType, List<DynamicRankDbRecord>> DynamicRankings { get; private set; }

        public static event Action OnDynamicRankingsRefreshStarted;
        public static event Action OnDynamicRankingsRefreshCompleted;

        public static event Action OnDynamicRankingsResetStarted;
        public static event Action OnDynamicRankingsResetCompleted;

        public static event Action OnDynamicRankingsRewardStarted;
        public static event Action OnDynamicRankingsRewardCompleted;

        public static void Initialize()
        {
            CacheManager.DynamicRankings = new();
            CacheManager.CancellationTokenSource = new();
            CacheManager.RefreshTask = null;

            CacheManager.LastDynamicRankingsRefresh = new RefreshTime();
            CacheManager.LastDynamicRankingsReset = new RefreshTime();
            CacheManager.LastDynamicRankingsReward = new RefreshTime();

            //Initialize cache content..
            foreach (var type in Enum.GetValues<DynamicRankingType>())
                CacheManager.DynamicRankings[type] = new List<DynamicRankDbRecord>();

            CacheManager.RefreshDynamicRankings();
        }

        public static void StartRefreshThread()
        {
            using var startupMre = new ManualResetEventSlim(initialState: false);

            CacheManager.RefreshTask = Task.Factory.StartNew(
                () => CacheManager.RefreshTaskWorker(startupMre),
                CacheManager.CancellationTokenSource.Token,
                TaskCreationOptions.LongRunning, TaskScheduler.Default);

            startupMre.Wait();

            Logger.Info("Cache manager refresh task started.");
        }

        private static void CacheWorkerProcessDynamicRanking()
        {
            GuiDynamicRankingsConfig guiDynamicRankingsCfg = ConfigManager.GuiDynamicRankings;

            var curTime = DateTime.Now;

            var guiDynamicRankingsResetTime = new RefreshTime(
                guiDynamicRankingsCfg.WeeklyResetHour, guiDynamicRankingsCfg.WeeklyResetMinute, guiDynamicRankingsCfg.WeeklyResetDayNr
                );

            //26.03.2022 - fix invalid args order
            var guiDynamicRankingsRewardTime = new RefreshTime(
                guiDynamicRankingsCfg.RewardHour, guiDynamicRankingsCfg.RewardMinute, guiDynamicRankingsCfg.RewardDayNr);

            //Current time, but as RefreshTime.
            var curTimeForRefresh = new RefreshTime(curTime.Hour, curTime.Minute, (int)curTime.DayOfWeek);

            var refreshRankTimes = new List<TimeSpan>();
            guiDynamicRankingsCfg.RefreshTimes.ForEach(
                time =>
                {
                    var ts = TimeSpan.Parse(time);
                    refreshRankTimes.Add(ts);
                });


            foreach (TimeSpan refreshTime in refreshRankTimes)
            {
                //TODO: Check if repeating same thing
                if (refreshTime.Hours == curTime.Hour && refreshTime.Minutes == curTime.Minute)
                {
                    if (refreshTime.Hours != CacheManager.LastDynamicRankingsRefresh.Hour ||
                        refreshTime.Minutes != CacheManager.LastDynamicRankingsRefresh.Minute)
                    {
                        CacheManager.RefreshDynamicRankings();
                    }
                }
            }

            //TODO: Ensure this only happens 'once' per period.
            //Remember, microsoft week starts with sunday.
            if (curTimeForRefresh.Hour == guiDynamicRankingsResetTime.Hour &&
                curTimeForRefresh.Minute == guiDynamicRankingsResetTime.Minute &&
                curTimeForRefresh.DayOfWeek == guiDynamicRankingsResetTime.DayOfWeek)
            {
                //Do not over-repeat, here.
                if (curTimeForRefresh.Hour != LastDynamicRankingsReset.Hour ||
                    curTimeForRefresh.Minute != LastDynamicRankingsReset.Minute ||
                    curTimeForRefresh.DayOfWeek != LastDynamicRankingsReset.DayOfWeek)
                {
                    CacheManager.ResetDynamicRankings();
                }
            }

            if (curTimeForRefresh.Hour == guiDynamicRankingsRewardTime.Hour &&
                curTimeForRefresh.Minute == guiDynamicRankingsRewardTime.Minute &&
                curTimeForRefresh.DayOfWeek == guiDynamicRankingsRewardTime.DayOfWeek)
            {
                //Do not over-repeat, here.
                if (curTimeForRefresh.Hour != LastDynamicRankingsReward.Hour ||
                    curTimeForRefresh.Minute != LastDynamicRankingsReward.Minute ||
                    curTimeForRefresh.DayOfWeek != LastDynamicRankingsReward.DayOfWeek)
                {
                    CacheManager.DynamicRankingsGiveRewards();
                }
            }
        }

        private static void RefreshTaskWorker(ManualResetEventSlim startupMre)
        {
            //Signal that the task has actually started, only once.
            startupMre?.Set();

            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;

            while(!CacheManager.CancellationTokenSource.IsCancellationRequested)
            {
                if (guiCfg.EnableDynamicRanking)
                    CacheManager.CacheWorkerProcessDynamicRanking();

                Thread.Sleep(CacheRefreshPassIntervalMs);
            }
        }

        //NOTE: This method runs synchronously, althrough db calls are actually async methods.
        public static void RefreshDynamicRankings()
        {
            CacheManager.OnDynamicRankingsRefreshStarted?.Invoke();

            //TODO: Call sql stuff.
            DbManager.FilterDB.RefreshDynamicRankings(DynamicRankingType.Gear);
            DbManager.FilterDB.RefreshDynamicRankings(DynamicRankingType.Uniques);
            DbManager.FilterDB.RefreshDynamicRankings(DynamicRankingType.Alchemy);
            DbManager.FilterDB.RefreshDynamicRankings(DynamicRankingType.JobTrader);
            DbManager.FilterDB.RefreshDynamicRankings(DynamicRankingType.JobThief);
            DbManager.FilterDB.RefreshDynamicRankings(DynamicRankingType.Guild);
            DbManager.FilterDB.RefreshDynamicRankings(DynamicRankingType.Honor);

            //Fetch the newly updated data from db to local cache repository.
            foreach (DynamicRankingType type in Enum.GetValues<DynamicRankingType>())
            {
                List<DynamicRankDbRecord> records = DbManager.FilterDB.GetDynamicRankDbRecords(type);

                CacheManager.DynamicRankings[type] = records;
            }

            //Update last refresh time.
            var curTime = DateTime.Now;
            var curTimeForRefresh = new RefreshTime(curTime.Hour, curTime.Minute, (int)curTime.DayOfWeek);

            //Update last dynamic ranking refresh time.
            CacheManager.LastDynamicRankingsRefresh = curTimeForRefresh;

            CacheManager.OnDynamicRankingsRefreshCompleted?.Invoke();

            Logger.Info($"{nameof(RefreshDynamicRankings)} - complete.");
        }

        //NOTE: This method runs synchronously, althrough db calls are actually async methods.
        public static void ResetDynamicRankings()
        {
            CacheManager.OnDynamicRankingsResetStarted?.Invoke();

            DbManager.FilterDB.ResetDynamicRankings();

            //Update last reset time.
            var curTime = DateTime.Now;
            var curTimeForRefresh = new RefreshTime(curTime.Hour, curTime.Minute, (int)curTime.DayOfWeek);

            //Update last dynamic rankings reset time.
            CacheManager.LastDynamicRankingsReset = curTimeForRefresh;

            CacheManager.OnDynamicRankingsResetCompleted?.Invoke();

            Logger.Info($"{nameof(ResetDynamicRankings)} - complete.");
        }


        public static void DynamicRankingsGiveRewards()
        {
            CacheManager.OnDynamicRankingsRewardStarted?.Invoke();

            DbManager.FilterDB.DynamicRankingsGiveRewards();

            //Update last reset time.
            var curTime = DateTime.Now;
            var curTimeForRefresh = new RefreshTime(curTime.Hour, curTime.Minute, (int)curTime.DayOfWeek);

            //Update last dynamic rankings reward time.
            CacheManager.LastDynamicRankingsReward = curTimeForRefresh;

            CacheManager.OnDynamicRankingsRewardCompleted?.Invoke();

            Logger.Info($"{nameof(DynamicRankingsGiveRewards)} - complete.");
        }
    }
}
