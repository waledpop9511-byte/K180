//#define USE_STATIC_CONFIG

using System;
using System.Collections.Generic;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.Data.Config.EventBot;
using Phoenix.Data.Config.Schedule;
using Phoenix.FilterApp.Agent;
using Phoenix.FilterApp.Agent.Handlers;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Managers.IngameEvents;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Shared.Scheduler;

namespace Phoenix.FilterApp.Managers
{
    //TODO: May want to use filter msg builder for notice..
    public static class ScheduleManager
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();
        private static Scheduler Scheduler;
        private static Random Random;

        public static void Start()
        {
            ScheduleManager.Scheduler = new Scheduler();
            ScheduleManager.Random = new Random((int)DateTime.Now.Ticks);
            ScheduleManager.RegisterSchedules();
            ScheduleManager.Scheduler.Start();

            Logger.Info("Schedule manager has started.");
        }

        public static void RegisterSchedules()
        {
            ScheduleManager.RegisterAlchemyDungeon();
            ScheduleManager.RegisterLuckyParty();
            ScheduleManager.RegisterSurvivalDesert();
            ScheduleManager.RegisterDownwhangCave();
            ScheduleManager.RegisterSurvivalPalace();
            ScheduleManager.RegisterSurvivalArenaScore();

            ScheduleManager.ResetDailyEventMetrics();

        }

        static List<HourlySchedulerItem> GetHourlySchedulerItems(List<HourlyScheduleConfigDef> configs)
        {
            var items = new List<HourlySchedulerItem>();

            configs.ForEach(
                cfg => items.Add(
                    new HourlySchedulerItem(cfg.StartHour, cfg.StartMinute, cfg.EndHour, cfg.EndMinute
                    )
            ));

            return items;
        }

        private static void RegisterDayOfWeekScheduleDefs(IEnumerable<DayOfWeekScheduleConfigDef> cfgDef, Action onStarted, Action onEnded)
        {
            foreach (DayOfWeekScheduleConfigDef schedule in cfgDef)
            {
                foreach (DayOfWeek weekDay in schedule.DaysOfWeek)
                {
                    var def = new DayOfWeekSchedulerItem(weekDay);
                    def.HourlySchedules.AddRange(GetHourlySchedulerItems(schedule.TimeDefs));

                    def.OnStarted += onStarted;
                    def.OnEnded += onEnded;
                    def.BindEvents();

                    ScheduleManager.Scheduler.AddDayOfWeekItem(def);
                }
            }
        }

        private static void RegisterAlchemyDungeon()
        {
            AlchemyDungeonConfig cfg = ConfigManager.AlchemyDungeon;

            if (!cfg.Enabled)
            {
                Logger.Info("Alchemy dungeon event is disabled, no schedule items were registered.");
                return;
            }

            ScheduleManager.RegisterDayOfWeekScheduleDefs(
                cfg.ScheduleDefinitions,
                OnAlchemyDungeonEventStarted, OnAlchemyDungeonEventEnded
                );

            Logger.Info($"Alchemy dungeon schedule items have been registered (count = {cfg.ScheduleDefinitions.Count}).");
        }

        private static void RegisterLuckyParty()
        {
            EvLuckyPartyConfig cfg = ConfigManager.EvLuckyParty;

            if (!cfg.Enabled)
            {
                Logger.Info("Lucky party event is disabled, no schedule items were registered.");
                return;
            }

            ScheduleManager.RegisterDayOfWeekScheduleDefs(
                cfg.ScheduleDefinitions,
                OnLuckyPartyEventStarted, OnLuckyPartyEventEnded
                );

            Logger.Info($"Lucky party schedule items have been registered (count = {cfg.ScheduleDefinitions.Count}).");
        }


        private static void RegisterSurvivalDesert()
        {
            SurvivalDesertConfig cfg = ConfigManager.SurvivalDesert;

            if (!cfg.Enabled)
            {
                Logger.Info("Survival desert is disabled, no schedule items were registered.");
                return;
            }

            ScheduleManager.RegisterDayOfWeekScheduleDefs(
                cfg.ScheduleDefinitions,
                OnSurvivalDesertEventStarted, OnSurvivalDesertEventEnded
                );

            Logger.Info($"Survival desert schedule items have been registered (count = {cfg.ScheduleDefinitions.Count}).");
        }

        private static void RegisterDownwhangCave()
        {
            /*
            DwCaveConfig cfg = ConfigManager.DwCave;

            if (!cfg.Enabled)
            {
                Logger.Info("Downwhang cave event is disabled, no schedule items were registered.");
                return;
            }

            ScheduleManager.RegisterDayOfWeekScheduleDefs(
                            cfg.ScheduleDefinitions,
                            OnDownwhangCaveEventStarted, OnDownwhangCaveEventEnded
                            );

            Logger.Info($"Downwhang cave schedule items have been registered (count = {cfg.ScheduleDefinitions.Count}).");
            */
        }


        private static void RegisterSurvivalPalace()
        {
            SurvivalPalaceConfig cfg = ConfigManager.SurvivalPalace;

            if (!cfg.Enabled)
            {
                Logger.Info("Survival palace event is disabled, no schedule items were registered.");
                return;
            }

            ScheduleManager.RegisterDayOfWeekScheduleDefs(
                   cfg.ScheduleDefinitions,
                   OnSurvivalPalaceEventStarted, OnSurvivalPalaceEventEnded
                   );

            Logger.Info($"Survival palace schedule items have been registered (count = {cfg.ScheduleDefinitions.Count}).");
        }

        private static void RegisterSurvivalArenaScore()
        {
            SurvivalArenaScoreConfig cfg = ConfigManager.SurvivalArenaScore;

            if (!cfg.Enabled)
            {
                Logger.Info("Survival arena score event is disabled, no schedule items were registered.");
                return;
            }

            ScheduleManager.RegisterDayOfWeekScheduleDefs(
                cfg.ScheduleDefinitions,
                OnSurvivalArenaScoreEventStarted, OnSurvivalArenaScoreEventEnded
                );

            Logger.Info($"Survival Arena (Score) schedule items have been registered (count = {cfg.ScheduleDefinitions.Count}).");
        }

        private static void ResetDailyEventMetrics()
        {
            //00:01
            var scheduleItem = new HourlySchedulerItem(0, 1, 0, 2);
            scheduleItem.OnStarted += ScheduleManager.OnResetDailyEventMetricsStarted;

            ScheduleManager.Scheduler.AddHourlyItem(scheduleItem);

            Logger.Info("Daily event metrics reset registered.");
        }

        #region Alchemy dungeon event handlers

        private static void OnAlchemyDungeonEventStarted()
        {
            //No more throwing players out of location is needed.
            IngameEventManager.SetEventRunningState(CustomIngameEventType.AlchemyDungeon, true);

            Logger.Info("Alchemy dungeon has started.");

            AlchemyDungeonConfig cfg = ConfigManager.AlchemyDungeon;

            var tpOpenNotice = new Message(AgentMsgID.Remote.ChatUpdate);
            tpOpenNotice.Write(ChatType.Notice);
            tpOpenNotice.WriteStringASCII(cfg.OpenedMsg);

            ServiceManager.BroadcastToAllSpawnedAgentClients(tpOpenNotice);

            foreach (short regionID in cfg.RegionIDs)
                DbManager.AddonDB.ClearTeleportAllToTownRecords(regionID);
        }

        private static void OnAlchemyDungeonEventEnded()
        {
            //No more throwing players out of location on spawn is needed.
            IngameEventManager.SetEventRunningState(CustomIngameEventType.AlchemyDungeon, false);

            Logger.Info("Alchemy dungeon has ended.");

            AlchemyDungeonConfig cfg = ConfigManager.AlchemyDungeon;

            var tpClosedNotice = new Message(AgentMsgID.Remote.ChatUpdate);
            tpClosedNotice.Write(ChatType.Notice);
            tpClosedNotice.WriteStringASCII(cfg.ClosedMsg);

            ServiceManager.BroadcastToAllSpawnedAgentClients(tpClosedNotice);

            foreach (short regionID in cfg.RegionIDs)
                DbManager.AddonDB.ScheduleTeleportAllToTown(regionID);
        }

        #endregion

        #region Lucky party event handlers

        private static void OnLuckyPartyEventStarted()
        {
            IngameEventManager.SetEventRunningState(CustomIngameEventType.LuckyParty, true);

            Logger.Info("Lucky party event started.");
            EvLuckyPartyConfig cfg = ConfigManager.EvLuckyParty;

            //Generate random lucky party id.
            int rnd = Random.Next(cfg.MinRandomPartyIdRange, cfg.MaxRandomPartyIdRange);
            int luckyPartyMatchingID = PartyManager.LastFormedPartyID + rnd;

            IngameEventManager.LuckyPartyMatchingID = luckyPartyMatchingID;
            Logger.Info($"Lucky party id assigned, id = {IngameEventManager.LuckyPartyMatchingID}");

            //Notify players that the event has started.
            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            var startNotice = new Message(AgentMsgID.Remote.ChatUpdate);
            startNotice.Write(ChatType.Notice);

            startNotice.WriteStringASCII(
                msgCfg.LuckyPartyEventStarted.Replace("{party_matching_nr}", luckyPartyMatchingID.ToString())
                );

            ServiceManager.BroadcastToAllSpawnedAgentClients(startNotice);
        }

        //NOTE: This only gets fired so we can notify players that the event has finished in case
        //there was no winner of this event during the event time period... The reward is given by PartyMsgHandler once
        //party with 'lucky' party matching ID is formed (it sets ScheduleManager.IsLuckyPartyEventRunning to false, that's how we find
        //out that there was a winner before time period end).
        private static void OnLuckyPartyEventEnded()
        {
            if (!IngameEventManager.GetIsEventRunning(CustomIngameEventType.LuckyParty))
            {
                Logger.Info("The lucky party event was not running (was finished before time expired, meaning winner already rewarded).");
                return;
            }

            IngameEventManager.SetEventRunningState(CustomIngameEventType.LuckyParty, false);

            Logger.Info("Lucky party event ended with no winner, no reward has been given.");

            //Notify players that the event has ended.
            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            var notice = new Message(AgentMsgID.Remote.ChatUpdate);
            notice.Write(ChatType.Notice);
            notice.WriteStringASCII(msgCfg.LuckyPartyEventEndedWithNoWinner);

            ServiceManager.BroadcastToAllSpawnedAgentClients(notice);
        }

        #endregion

        #region Survival desert event handlers
        private static void OnSurvivalDesertEventStarted()
        {
            //No more throwing players out of location is needed.
            IngameEventManager.SetEventRunningState(CustomIngameEventType.SurvivalDesert, true);

            Logger.Info("Survival Desert event has started.");

            SurvivalDesertConfig cfg = ConfigManager.SurvivalDesert;

            var tpOpenNotice = FilterClientMsgBuilder.BuildTopMsg(
                cfg.OpenedMsg, AutoTopMsgType.Quest
                );

            ServiceManager.BroadcastToAllSpawnedAgentClients(tpOpenNotice);

            foreach (short regionID in cfg.RegionIDs)
                DbManager.AddonDB.ClearTeleportAllToTownRecords(regionID);

        }

        private static void OnSurvivalDesertEventEnded()
        {
            //No more throwing players out of location on spawn is needed.
            IngameEventManager.SetEventRunningState(CustomIngameEventType.SurvivalDesert, false);

            Logger.Info("Survival Desert event has ended.");

            SurvivalDesertConfig cfg = ConfigManager.SurvivalDesert;

            var tpClosedNotice = FilterClientMsgBuilder.BuildTopMsg(
                cfg.ClosedMsg, AutoTopMsgType.Quest);

            ServiceManager.BroadcastToAllSpawnedAgentClients(tpClosedNotice);

            foreach (short regionID in cfg.RegionIDs)
                DbManager.AddonDB.ScheduleTeleportAllToTown(regionID);
        }

        #endregion


        #region Downgwhang cave desert event handlers
        
        /*
        private static async void OnDownwhangCaveEventStarted()
        {
            //No more throwing players out of location is needed.
            IngameEventManager.SetEventRunningState(CustomIngameEventType.DownhangCave, true);

            Logger.Info("Downgwhang cave event has started.");

            DwCaveConfig cfg = ConfigManager.DwCave;

            var tpOpenNotice = FilterClientMsgBuilder.BuildTopMsg(
                cfg.OpenedMsg, AutoTopMsgType.Quest
                );

            ServiceManager.BroadcastToAllSpawnedAgentClients(tpOpenNotice);

            foreach (short regionID in cfg.RegionIDs)
                await DbManager.AddonDB.ClearTeleportAllToTownRecords(regionID);

        }

        private static async void OnDownwhangCaveEventEnded()
        {
            //No more throwing players out of location on spawn is needed.
            IngameEventManager.SetEventRunningState(CustomIngameEventType.DownhangCave, false);

            Logger.Info("Downwhang cave event has ended.");

            DwCaveConfig cfg = ConfigManager.DwCave;

            var tpClosedNotice = FilterClientMsgBuilder.BuildTopMsg(
                cfg.ClosedMsg, AutoTopMsgType.Quest);

            ServiceManager.BroadcastToAllSpawnedAgentClients(tpClosedNotice);

            foreach (short regionID in cfg.RegionIDs)
                await DbManager.AddonDB.ScheduleTeleportAllToTown(regionID);
        }
        */

        #endregion


        #region Survival palace event handlers
        private static void OnSurvivalPalaceEventStarted()
        {
            //No more throwing players out of location is needed.
            IngameEventManager.SetEventRunningState(CustomIngameEventType.SurvivalPalace, true);

            Logger.Info("Survival Palace event has started.");

            SurvivalPalaceConfig cfg = ConfigManager.SurvivalPalace;

            var tpOpenNotice = FilterClientMsgBuilder.BuildTopMsg(
                cfg.OpenedMsg, AutoTopMsgType.Quest
                );

            ServiceManager.BroadcastToAllSpawnedAgentClients(tpOpenNotice);

            foreach (short regionID in cfg.RegionIDs)
                DbManager.AddonDB.ClearTeleportAllToTownRecords(regionID);

        }

        private static void OnSurvivalPalaceEventEnded()
        {
            //No more throwing players out of location on spawn is needed.
            IngameEventManager.SetEventRunningState(CustomIngameEventType.SurvivalPalace, false);
            Logger.Info("Survival Palace event has ended.");

            SurvivalPalaceConfig cfg = ConfigManager.SurvivalPalace;

            var tpClosedNotice = FilterClientMsgBuilder.BuildTopMsg(
                cfg.ClosedMsg, AutoTopMsgType.Quest);

            ServiceManager.BroadcastToAllSpawnedAgentClients(tpClosedNotice);

            foreach (short regionID in cfg.RegionIDs)
                DbManager.AddonDB.ScheduleTeleportAllToTown(regionID);
        }

        #endregion

        #region Survival Arena (Score) event handlers
        private static void OnSurvivalArenaScoreEventStarted()
        {
            //No more throwing players out of location is needed.
            IngameEventManager.SetEventRunningState(CustomIngameEventType.SurvivalArenaScore, true);

            Logger.Info("Survival Arena (Score) event has started.");

            SurvivalArenaScoreConfig cfg = ConfigManager.SurvivalArenaScore;

            var tpOpenNotice = FilterClientMsgBuilder.BuildTopMsg(
                cfg.OpenedMsg, AutoTopMsgType.Quest
                );

            ServiceManager.BroadcastToAllSpawnedAgentClients(tpOpenNotice);

            foreach (short regionID in cfg.RegionIDs)
                DbManager.AddonDB.ClearTeleportAllToTownRecords(regionID);

        }

        private static void OnSurvivalArenaScoreEventEnded()
        {
            //No more throwing players out of location on spawn is needed.
            IngameEventManager.SetEventRunningState(CustomIngameEventType.SurvivalArenaScore, false);

            Logger.Info("Survival Arena (Score) event has ended.");

            SurvivalArenaScoreConfig cfg = ConfigManager.SurvivalArenaScore;

            var tpClosedNotice = FilterClientMsgBuilder.BuildTopMsg(
                cfg.ClosedMsg, AutoTopMsgType.Quest);

            ServiceManager.BroadcastToAllSpawnedAgentClients(tpClosedNotice);

            foreach (short regionID in cfg.RegionIDs)
                DbManager.AddonDB.ScheduleTeleportAllToTown(regionID);
        }

        #endregion

        #region Daily event metrics

        private static void OnResetDailyEventMetricsStarted()
        {
            DbManager.FilterDB.ResetDailyEventJoinCount();

            //Reset playtime for relivant event types.
            foreach (var type in IngameEventManager.ManagedEventTypes)
                IngameEventManager.GetPlayTimeInfo(type).Reset();

            Logger.Info("Daily event metrics reset complete.");
        }

        #endregion
    }
}
