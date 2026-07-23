using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Threading;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.Data.Config.Interfaces;
using Phoenix.FilterApp.Agent.Handlers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Managers.IngameEvents
{
    /// <summary>
    /// Custom ingame event types.
    /// </summary>
    public enum CustomIngameEventType : byte
    {
        AlchemyDungeon,
        LuckyParty,
        SurvivalDesert,
        //DownhangCave,
        SurvivalPalace,
        SurvivalArenaScore
    }

    /// <summary>
    /// Custom ingame event manager.
    /// </summary>
    public class IngameEventManager
    {
        //Default: 10000, every 10 seconds
        private const int PlayTimeUpdateIntervalMs = 10000;
        private const int PlayTimeManageIntervalMs = 5000;

        public static readonly CustomIngameEventType[] ManagedEventTypes =
        {
            CustomIngameEventType.SurvivalArenaScore,
            CustomIngameEventType.SurvivalDesert,
            CustomIngameEventType.SurvivalPalace,
            CustomIngameEventType.AlchemyDungeon,
            //CustomIngameEventType.DownhangCave
        };

        private static readonly Dictionary<CustomIngameEventType, RegionType> EventTypeRegionTypeMap =
            new()
            {
                { CustomIngameEventType.SurvivalArenaScore, RegionType.SurvivalArenaScore },
                { CustomIngameEventType.SurvivalDesert, RegionType.SurvivalDesert },
                { CustomIngameEventType.SurvivalPalace, RegionType.SurvivalPalace },
                { CustomIngameEventType.AlchemyDungeon, RegionType.AlchemyDungeon },
               // { CustomIngameEventType.DownhangCave, RegionType.DwCave },
            };

        private static readonly ConcurrentDictionary<CustomIngameEventType, bool> EventRunningStates;
        private static readonly ConcurrentDictionary<CustomIngameEventType, EventPlayTimeInfo> EventPlayTimeInfos;
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();
        private static readonly CancellationTokenSource CancellationTokenSrc;

        private static Task PlayTimeUpdateTask;
        private static Task PlayTimeManageTask;

        public static int LuckyPartyMatchingID { get; set; }

        static IngameEventManager()
        {
            EventRunningStates = new();
            EventPlayTimeInfos = new();
            CancellationTokenSrc = new();

            PlayTimeUpdateTask = default;
            PlayTimeManageTask = default;
        }

        public static void Setup()
        {
            foreach (var evType in Enum.GetValues<CustomIngameEventType>())
            {
                SetEventRunningState(evType, false);
                EventPlayTimeInfos[evType] = new EventPlayTimeInfo();
            }
        }

        public static void Start()
        {
            using var startupMre = new ManualResetEventSlim(initialState: false);
            PlayTimeUpdateTask = Task.Factory.StartNew(
                () => PlayTimeUpdateTaskWorker(startupMre),
                CancellationTokenSrc.Token, TaskCreationOptions.LongRunning, TaskScheduler.Default
                );
            //Wait for the task to actualy start.
            startupMre.Wait();

            startupMre.Reset();

            PlayTimeManageTask = Task.Factory.StartNew(
               () => PlayTimeManageTaskWorker(startupMre),
               CancellationTokenSrc.Token, TaskCreationOptions.LongRunning, TaskScheduler.Default
               );

            startupMre.Wait();
        }

        public static void Shutdown()
        {
            CancellationTokenSrc?.Cancel();
        }

        public static void SetEventRunningState(CustomIngameEventType type, bool running) =>
            IngameEventManager.EventRunningStates[type] = running;

        public static bool GetIsEventRunning(CustomIngameEventType type) =>
            EventRunningStates[type];

        public static EventPlayTimeInfo GetPlayTimeInfo(CustomIngameEventType type) =>
            EventPlayTimeInfos[type];

        //Fired on agent net engine session disconnected event.
        //If player disconnected in event area, sometimes we want to drop out of event zone.
        public static void HandleSessionDisconnected(AgentSession session)
        {
            foreach (var type in ManagedEventTypes)
            {
                IManagedEventZoneConfig managedEvCfg = GetManagedEventZoneConfigByEventType(type);

                if (managedEvCfg == default)
                    continue;


                List<short> evArea = IngameEventManager.GetEventZoneRegions(
                    type
                    );

                if (evArea != default)
                {
                    if (evArea.Contains(session.State.CurRegionID))
                        DbManager.FilterDB.UpdateCurPosToLastRecallPoint(session.State.DBID);
                }
            }

        }

        public static ProxyMsgResult PerformEventZoneJoinCheck(
            CustomIngameEventType type, AgentSession session, bool isUsingReverse = false, 
            ReverseScrollOption reverseOption = ReverseScrollOption.None, int tpRefID = -1
            )
        {
            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            RegionType evRegionType = GetRegionTypeByEventType(type);
            IManagedEventZoneConfig managedEvCfg = GetManagedEventZoneConfigByEventType(type);


            //Unknown ev type or not managed by event manager
            if (evRegionType == RegionType.None || managedEvCfg == default)
                return ProxyMsgResult.PassThrough;

            //If using reverse scroll check return region.
            if (isUsingReverse)
            {
                CharMiscInfoDbRecord miscInfo = DbManager.FilterDB.GetCharMiscInfo(
                    session.State.DBID
                );

                if(reverseOption == ReverseScrollOption.LastRecallPoint)
                {
                    if (managedEvCfg.RegionIDs.Contains(miscInfo.TelRegion))
                    {
                        var respMsg = FilterClientMsgBuilder.BuildTopMsg(msgCfg.ThisPlaceIsCurrentlyClosed, AutoTopMsgType.Warning);
                        session.SendMessage(ProxyEndpoint.Client, respMsg);
                        return ProxyMsgResult.Block;
                    }
                }

                if(reverseOption == ReverseScrollOption.DeathPlace)
                {
                    if (managedEvCfg.RegionIDs.Contains(miscInfo.DiedRegion))
                    {
                        var respMsg = FilterClientMsgBuilder.BuildTopMsg(msgCfg.ThisPlaceIsCurrentlyClosed, AutoTopMsgType.Warning);
                        session.SendMessage(ProxyEndpoint.Client, respMsg);
                        return ProxyMsgResult.Block;
                    }
                }

                /*
                if (managedEvCfg.RegionIDs.Contains(miscInfo.TelRegion) || managedEvCfg.RegionIDs.Contains(miscInfo.DiedRegion))
                {
                    var respMsg = FilterClientMsgBuilder.BuildTopMsg(msgCfg.ThisPlaceIsCurrentlyClosed, AutoTopMsgType.Warning);
                    session.SendMessage(ProxyEndpoint.Client, respMsg);
                    return ProxyMsgResult.Block;
                }
                */
            }

            //If teleport ref id, check if target event zone event is running.
            if (tpRefID != -1)
            {
                List<RegionType> targetType = RefDataManager.GetTeleportTargetRegionTypes(tpRefID);

                if (tpRefID != -1 && targetType.Contains(evRegionType))
                {
                    bool isRunning = IngameEventManager.GetIsEventRunning(type);
                    if (!isRunning)
                    {
                        var limitMsg = FilterClientMsgBuilder.BuildTopMsg(msgCfg.ThisPlaceIsCurrentlyClosed, AutoTopMsgType.Quest);
                        session.SendMessage(ProxyEndpoint.Client, limitMsg);
                        return ProxyMsgResult.Block;
                    }
                }
            }

            //Check event zone daily playtime.
            if (managedEvCfg.EnableDailyPlayTimeLimits && tpRefID != -1)
            {
                List<RegionType> targetType = RefDataManager.GetTeleportTargetRegionTypes(tpRefID);

                if (targetType.Contains(evRegionType))
                {
                    EventPlayTimeInfo playTimeInfo = IngameEventManager.GetPlayTimeInfo(
                        type
                        );


                    TimeSpan totalPlayTime = playTimeInfo.GetTotalPlayTimeForHwid(session.State.Hwid);
                    TimeSpan chPlayTime = playTimeInfo.GetPlayTimeForRace(session.State.Hwid, GameObjRace.China);
                    TimeSpan euPlayTime = playTimeInfo.GetPlayTimeForRace(session.State.Hwid, GameObjRace.Europe);


                    bool restricted = false;

                    if (totalPlayTime.TotalMinutes >= managedEvCfg.HwidDailyPlayTimeLimitMins)
                        restricted = true;
                    else if (chPlayTime.TotalMinutes >= managedEvCfg.ChDailyPlayTimeLimitMins && session.State.IsChinese)
                        restricted = true;
                    else if (euPlayTime.TotalMinutes >= managedEvCfg.EuDailyPlayTimeLimitMins && session.State.IsEuropean)
                        restricted = true;

                    if (restricted)
                    {
                        var limitMsg = FilterClientMsgBuilder.BuildTopMsg(
                            msgCfg.EventPlayTimeLimitReached, AutoTopMsgType.Quest
                            );

                        session.SendMessage(ProxyEndpoint.Client, limitMsg);
                        return ProxyMsgResult.Block;
                    }
                }
            }

            //Check event zone daily join count limit.
            if (managedEvCfg.EnableDailyJoinCountLimits && tpRefID != -1)
            {
                List<RegionType> targetType = RefDataManager.GetTeleportTargetRegionTypes(tpRefID);

                if (targetType.Contains(evRegionType))
                {
                    //First time i did actually find good use for value tuple returns... lol
                    //Gets todays event join count.. 
                    (int chJoinCount, int euJoinCount) = DbManager.FilterDB.GetDailyEventJoinCounts(
                        session.State.Hwid, type
                    );

                    bool isChina = session.State.IsChinese;
                    bool isEuro = !isChina;

                    //Check china join count
                    if (isChina && chJoinCount >= managedEvCfg.ChDailyJoinCountLimit)
                    {
                        var limitMsg = FilterClientMsgBuilder.BuildTopMsg(
                            msgCfg.DailyEventJoinCountLimitReached, AutoTopMsgType.Quest
                            );

                        session.SendMessage(ProxyEndpoint.Client, limitMsg);
                        return ProxyMsgResult.Block;
                    }

                    //Check euro join count
                    if (isEuro && euJoinCount >= managedEvCfg.EuDailyJoinCountLimit)
                    {
                        var limitMsg = FilterClientMsgBuilder.BuildTopMsg(
                            msgCfg.DailyEventJoinCountLimitReached, AutoTopMsgType.Quest
                            );

                        session.SendMessage(ProxyEndpoint.Client, limitMsg);
                        return ProxyMsgResult.Block;
                    }
                }
            }
            return ProxyMsgResult.PassThrough;
        }


        private static void PlayTimeUpdateTaskWorker(ManualResetEventSlim startupMre)
        {
            //Signal that the task has actually started to creator.
            startupMre.Set();

            while (!CancellationTokenSrc.IsCancellationRequested)
            {
                Thread.Sleep(PlayTimeUpdateIntervalMs);

                foreach (var type in ManagedEventTypes)
                {
                    EventPlayTimeInfo playTimeInfo = GetPlayTimeInfo(type);
                    List<AgentSession> sessions = ServiceManager.GetAllAgentSessions();
                    List<short> eventZoneRegions = GetEventZoneRegions(type);

                    //No event zone regions found for this event type.. 
                    //Maybe want to log this ?
                    if (eventZoneRegions == default)
                        continue;

                    var addPlayTime = TimeSpan.FromMilliseconds(PlayTimeUpdateIntervalMs);

                    foreach (var session in sessions)
                    {
                        AgentSessionState state = session.State;

                        //Check if the player is spawned and is in the event zone region.
                        if (state.IsSpawned && eventZoneRegions.Contains(state.CurRegionID))
                        {
                            playTimeInfo.UpdateByHwid(state.Hwid, addPlayTime);

                            GameObjRace race = (state.IsChinese ? GameObjRace.China : GameObjRace.Europe);
                            playTimeInfo.UpdateByRace(state.Hwid, race, addPlayTime);
                            PerformEventZonePlayTimeActions(type, state.Hwid);
                        }
                    }
                }
            }
        }


        private static void PlayTimeManageTaskWorker(ManualResetEventSlim startupMre)
        {
            startupMre.Set();

            while (!CancellationTokenSrc.IsCancellationRequested)
            {
                Thread.Sleep(PlayTimeManageIntervalMs);

                List<ScheduleResetPlayTimeDbRecord> records =
                    DbManager.FilterDB.GetScheduleResetPlayTimeDbRecords();

                foreach (var record in records)
                {
                    EventPlayTimeInfo info = GetPlayTimeInfo(record.EventType);
                    info.ResetByHwid(record.Hwid);


                    // Logger.Info("Playtime reset complete.");
                }

                DbManager.FilterDB.ClearScheduleResetEventPlayTimeRecords();
            }
        }

        private static IManagedEventZoneConfig GetManagedEventZoneConfigByEventType(CustomIngameEventType type)
        {
            IManagedEventZoneConfig result = default;

            SurvivalArenaScoreConfig arenaScoreCfg = ConfigManager.SurvivalArenaScore;
            SurvivalDesertConfig survivalDesertCfg = ConfigManager.SurvivalDesert;
            SurvivalPalaceConfig survivalPalaceCfg = ConfigManager.SurvivalPalace;
            AlchemyDungeonConfig alchemyDungeonCfg = ConfigManager.AlchemyDungeon;
            //DwCaveConfig dwCaveCfg = ConfigManager.DwCave;

            switch (type)
            {
                case CustomIngameEventType.SurvivalArenaScore:
                    result = arenaScoreCfg;
                    break;
                case CustomIngameEventType.SurvivalDesert:
                    result = survivalDesertCfg;
                    break;
                case CustomIngameEventType.SurvivalPalace:
                    result = survivalPalaceCfg;
                    break;
                case CustomIngameEventType.AlchemyDungeon:
                    result = alchemyDungeonCfg;
                    break;
                    /*
                case CustomIngameEventType.DownhangCave:
                    result = dwCaveCfg;
                    break;
                    */
            }

            return result;
        }

        private static RegionType GetRegionTypeByEventType(CustomIngameEventType type)
        {
            RegionType evRegionType = RegionType.None;

            if (EventTypeRegionTypeMap.ContainsKey(type))
                evRegionType = EventTypeRegionTypeMap[type];

            return evRegionType;
        }

        public static List<short> GetEventZoneRegions(CustomIngameEventType type)
        {
            List<short> result = new();

            IManagedEventZoneConfig managedEvCfg = GetManagedEventZoneConfigByEventType(type);

            if (managedEvCfg != default)
                result = managedEvCfg.RegionIDs;

            return result;
        }

        public static bool CheckEventZoneNeedTeleportToTown(CustomIngameEventType type, AgentSession session)
        {
            IManagedEventZoneConfig cfg = GetManagedEventZoneConfigByEventType(type);
            //if not enabled... blabla
            EventPlayTimeInfo playTimeInfo = GetPlayTimeInfo(type);

            TimeSpan totalPlayTime = playTimeInfo.GetTotalPlayTimeForHwid(session.State.Hwid);
            TimeSpan chPlayTime = playTimeInfo.GetPlayTimeForRace(session.State.Hwid, GameObjRace.China);
            TimeSpan euPlayTime = playTimeInfo.GetPlayTimeForRace(session.State.Hwid, GameObjRace.Europe);

            List<short> regions = GetEventZoneRegions(type);

            if (regions.Contains(session.State.CurRegionID))
            {
                if (!GetIsEventRunning(type))
                    return true;

                if (totalPlayTime.TotalMinutes >= cfg.HwidDailyPlayTimeLimitMins)
                    return true;

                if (chPlayTime.TotalMinutes >= cfg.ChDailyPlayTimeLimitMins)
                    return true;

                if (euPlayTime.TotalMinutes >= cfg.EuDailyPlayTimeLimitMins)
                    return true;
            }

            return false;
        }

        private static void PerformEventZonePlayTimeActions(CustomIngameEventType type, string hwid)
        {
            List<AgentSession> sessions = ServiceManager.GetAgentSessionsByHwid(hwid);

            foreach (AgentSession session in sessions)
            {
                if (CheckEventZoneNeedTeleportToTown(type, session))
                    FilterGsMsgBuilder.SendTeleportToTownRequest(session);
            }
        }

    }
}
