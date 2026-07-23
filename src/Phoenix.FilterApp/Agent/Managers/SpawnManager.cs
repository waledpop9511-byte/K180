using System;
using System.Collections.Generic;
using System.Linq;
using System.Threading;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.Data.Config.GUI;
using Phoenix.Data.Config.Protection;
using Phoenix.FilterApp.Agent.Managers.IngameEvents;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Managers
{
    //TODO: Maybe, pick a better name for this one but should be ok.
    class SpawnManager
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        //performs all actions that need to be performed once player spawns..
        public static ProxyMsgResult PerformOnCharSpawnActions(AgentNetEngine engine, AgentSession session, bool isFirstSpawn)
        {
            session.State.LastNonAfkActionTime = DateTime.Now;
            session.State.UpdateAfkState(false);

            //Only update current region id by db if it's the first spawn.
            session.State.TryRefreshCharDataRecord(useDbRegion: isFirstSpawn);

            //HWID check.
            HwidLimitsConfig hwidCfg = ConfigManager.Hwid;
            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            bool isHwidBlocked = DbManager.FilterDB.GetHwidIsBlocked(session.State.Hwid);

            if (isHwidBlocked)
            {
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.HwidBlocked);
                return ProxyMsgResult.Disconnect;
            }

            //The current char also counts
            int loggedInCount = SecurityManager.GetTotalPlayersByHwid(session.State.Hwid);

            if (loggedInCount > hwidCfg.MaxPlayersPerPC)
            {
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.HwidLimitReached);
                return ProxyMsgResult.Disconnect;
            }

            //29.05.2022 - update to set max hwid limit with bots enabled.
            int loggedInWithExtToolCount = ServiceManager.GetAgentSessionsByHwid(session.State.Hwid).Where(
                session => session.State.IsUsingExternalTool && session.State.IsSpawned).Count();

            if (loggedInWithExtToolCount > hwidCfg.MaxPlayersPerPcWithExtTools)
            {
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.HwidLimitReached);
                return ProxyMsgResult.Disconnect;
            }

            if (session.State.CharDataRecord.IsOnJob)
            {
                int countOnJob = SecurityManager.GetTotalPlayersOnJobByHwid(session.State.Hwid);

                //We have refreshed the char data record, so the currently logged in char
                //counts as beign on job, so the comparison must be > not >= !
                if (countOnJob > hwidCfg.MaxPlayersOnJobPerPC)
                {
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.JobHwidLimitReached);
                    return ProxyMsgResult.Disconnect;
                }
            }

            RegionRestrictionConfig regionRestrictionCfg = ConfigManager.RegionRestrictions;

            RegionRestrictionDef regionRestrictionDef = regionRestrictionCfg.RegionRestrictions.FirstOrDefault(
                restriction => restriction.RegionID == session.State.CurRegionID);

            if (regionRestrictionDef != null)
            {
                int nTotalHwidOnThisRegion = SecurityManager.GetTotalPlayersOnRegionsByHwid(session.State.Hwid,
                    new List<short>() { regionRestrictionDef.RegionID });

                if (nTotalHwidOnThisRegion > regionRestrictionDef.HwidLimitNormal)
                {
                    var limitMsg = FilterClientMsgBuilder.BuildTopMsg(msgCfg.HwidLimitReached, AutoTopMsgType.Quest);
                    session.SendMessage(ProxyEndpoint.Client, limitMsg);
                    return ProxyMsgResult.Disconnect;
                }

                if (regionRestrictionDef.RequireJobSuit && !session.State.CharDataRecord.IsOnJob)
                {
                    var limitMsg = FilterClientMsgBuilder.BuildTopMsg(msgCfg.JobSuitRequiredInThisPlace, AutoTopMsgType.Quest);
                    session.SendMessage(ProxyEndpoint.Client, limitMsg);
                    return ProxyMsgResult.Disconnect;
                }
            }

            if (RefDataManager.IsRegionOfType(RegionType.Fortress, session.State.CurRegionID))
            {
                int countOnRegion = SecurityManager.GetTotalPlayersOnRegionsByHwid(
                    session.State.Hwid, RefDataManager.GetRegionIDs(RegionType.Fortress)
                    );

                //We have refreshed the char data record, so the currently logged in char
                //counts as beign on job, so the comparison must be > not >= !
                if (countOnRegion > hwidCfg.MaxPlayersOnFortPerPC)
                {
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.FortressHwidLimitReached);
                    return ProxyMsgResult.Disconnect;
                }
            }

            if (RefDataManager.IsRegionOfType(RegionType.RocNest, session.State.CurRegionID))
            {
                int countOnRegion = SecurityManager.GetTotalPlayersOnRegionsByHwid(
                    session.State.Hwid, RefDataManager.GetRegionIDs(RegionType.RocNest)
                    );

                //We have refreshed the char data record, so the currently logged in char
                //counts as beign on job, so the comparison must be > not >= !
                if (countOnRegion > hwidCfg.MaxPlayersOnRocPerPC)
                {
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.RocHwidLimitReached);
                    return ProxyMsgResult.Disconnect;
                }
            }

            if (RefDataManager.IsRegionOfType(RegionType.BattleArena, session.State.CurRegionID))
            {
                int countOnRegion = SecurityManager.GetTotalPlayersOnRegionsByHwid(
                  session.State.Hwid, RefDataManager.GetRegionIDs(RegionType.BattleArena)
                  );

                //We have refreshed the char data record, so the currently logged in char
                //counts as beign on job, so the comparison must be > not >= !
                if (countOnRegion > hwidCfg.MaxPlayersOnBattleArenaPerPC)
                {
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.BattleArenaHwidLimitReached);
                    return ProxyMsgResult.Disconnect;
                }
            }

            if (RefDataManager.IsRegionOfType(RegionType.FlagWorld, session.State.CurRegionID))
            {
                int countOnRegion = SecurityManager.GetTotalPlayersOnRegionsByHwid(
                  session.State.Hwid, RefDataManager.GetRegionIDs(RegionType.FlagWorld)
                  );

                //We have refreshed the char data record, so the currently logged in char
                //counts as beign on job, so the comparison must be > not >= !
                if (countOnRegion > hwidCfg.MaxPlayersOnCtfPerPC)
                {
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.FlagWorldHwidLimitReached);
                    return ProxyMsgResult.Disconnect;
                }
            }


            if (RefDataManager.IsRegionOfType(RegionType.SurvivalDesert, session.State.CurRegionID))
            {
                int countOnRegion = SecurityManager.GetTotalPlayersOnRegionsByHwid(
                  session.State.Hwid, RefDataManager.GetRegionIDs(RegionType.SurvivalDesert)
                  );

                //We have refreshed the char data record, so the currently logged in char
                //counts as beign on job, so the comparison must be > not >= !
                if (countOnRegion > hwidCfg.MaxPlayersOnSurvivalDesertPerPC)
                {
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.HwidLimitReached);
                    return ProxyMsgResult.Disconnect;
                }
            }


            if (RefDataManager.IsRegionOfType(RegionType.SurvivalPalace, session.State.CurRegionID))
            {
                int countOnRegion = SecurityManager.GetTotalPlayersOnRegionsByHwid(
                  session.State.Hwid, RefDataManager.GetRegionIDs(RegionType.SurvivalPalace)
                  );

                //We have refreshed the char data record, so the currently logged in char
                //counts as beign on job, so the comparison must be > not >= !
                if (countOnRegion > hwidCfg.MaxPlayersOnSurvivalPalacePerPC)
                {
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.HwidLimitReached);
                    return ProxyMsgResult.Disconnect;
                }
            }


            if (RefDataManager.IsRegionOfType(RegionType.SurvivalArenaScore, session.State.CurRegionID))
            {
                int countOnRegion = SecurityManager.GetTotalPlayersOnRegionsByHwid(
                  session.State.Hwid, RefDataManager.GetRegionIDs(RegionType.SurvivalArenaScore)
                  );

                //We have refreshed the char data record, so the currently logged in char
                //counts as beign on job, so the comparison must be > not >= !
                if (countOnRegion > hwidCfg.MaxPlayersOnBattleArenaScorePerPC)
                {
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.HwidLimitReached);
                    return ProxyMsgResult.Disconnect;
                }
            }

            bool isPartyDisabledInRegion = PartyManager.IsPartyDisabledInCurRegion(
                session.State.CurRegionID
                );

            if (isPartyDisabledInRegion)
            {
                var ptLeaveReq = new Message(AgentMsgID.Client.PartyLeaveRequest);
                engine.SendMessage(ProxyEndpoint.Remote, session, ptLeaveReq);
            }

            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;

            if (guiCfg.EnableFortressKillRankings)
            {
                RegionType fortRegionType = RefDataManager.GetFortressRegionType(session.State.CurRegionID);

                if (fortRegionType != RegionType.None && FortressManager.IsFortressRunning(fortRegionType))
                {
                    FilterClientMsgBuilder.SendFortressRankFormVisibility(
                        engine, session, fortRegionType, true
                        );

                    FilterClientMsgBuilder.SendFortressRankInfo(engine, session, fortRegionType);
                }
            }

            ChatManager.UpdateChatBlockInfo(session);

            ExtToolsConfig extToolsCfg = ConfigManager.ExtTools;

            if (extToolsCfg.EnableSystem && session.State.IsUsingExternalTool)
            {
                bool isExcludedRegion = extToolsCfg.ExtToolCheckExcludedRegions.Contains(
                      session.State.CurRegionID
                      );

                if (!extToolsCfg.AllowJobbingWithExtTool && session.State.CharDataRecord.IsOnJob)
                {
                    if (!isExcludedRegion)
                    {
                        FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.JobbingNotAllowedWhileUsingExtTools);
                        return ProxyMsgResult.Block;
                    }
                }

                if (extToolsCfg.EnableExtToolRegionRestrictions)
                {
                    if (!isExcludedRegion)
                    {
                        if (extToolsCfg.RestrictedRegionIDs.Contains(session.State.CurRegionID))
                        {
                            FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ExtToolsNotAllowedInCurRegion);
                            return ProxyMsgResult.Disconnect;
                        }
                    }
                }
            }


            /*
            //if (isFirstSpawn)
            {
                MiscConfig miscCfg = ConfigManager.GetMiscConfig();
                if (miscCfg.EnableHideClothRegionSys)
                {
                    List<short> hideClothRegionIDs = RefDataManager.GetHideClothRegionIDs();
                    //Now send own game id to players in same region.
                    if (RefDataManager.IsHideClothRegion(session.State.CurRegionID))
                    {
                        var clothMsg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                        clothMsg.Write<FilterClientAckMsgType>(FilterClientAckMsgType.HideClothRegionIDs);
                        clothMsg.Write(RefDataManager.GetHideClothRegionIDs().Count);
                        foreach (short regionID in RefDataManager.GetHideClothRegionIDs())
                            clothMsg.Write<short>(regionID);
                        engine.SendMessage(ProxyEndpoint.Client, session, clothMsg);
                    }
                    //Logger.Trace("Hide cloth region ids sent.");
                }
            }
            */

            FilterClientMsgBuilder.SendCharIconInfoMsgs(session);
            FilterClientMsgBuilder.SendCharNameColors(session, onlyNonUpdated: false);
            FilterClientMsgBuilder.SendHideMapRegionIDs(session);
            FilterClientMsgBuilder.SendHidePlayerInfoRegions(session);
            FilterClientMsgBuilder.SendStallInfoList(session);
            FilterClientMsgBuilder.SendPartyMatchInfoList(session);

            FilterClientMsgBuilder.SendAfkPlayersListMsg(session);
            FilterClientMsgBuilder.SendPinnedTopMsg(session);
            FilterClientMsgBuilder.SendAskBeforeUseItemIDs(session);

            AccountLockManager.OnCharSpawnPerformActions(session);

            //Get 'pinned' top msgs and show for n duration

            List<AutoBottomMsgDbRecord> bottomsMsgs =
                DbManager.FilterDB.GetAutoBottomMsgRecords();
            
            foreach(var record in bottomsMsgs)
            {
                int realRemainSec = (int)(DateTime.Now - record.StartTime).TotalSeconds;
                if (realRemainSec > 0)
                {
                    FilterClientMsgBuilder.SendShowBottomCooldownMsg(
                        engine, session, record.Text, realRemainSec
                        );
                }
            }

            DbManager.FilterDB.DeleteExpiredBottomAutoMsgs();

            foreach (var evType in IngameEventManager.ManagedEventTypes)
            {
                //Kicks player out of event area (into town), if restricted
                bool needTeleport = IngameEventManager.CheckEventZoneNeedTeleportToTown(
                    evType, session
                    );

                if (needTeleport)
                    FilterGsMsgBuilder.SendTeleportToTownRequest(session);

                //Player entered the region 'properly' (using a teleport gate). Update join count.
                if (!needTeleport && !session.State.IsFirstSpawn)
                {
                    List<short> regions = IngameEventManager.GetEventZoneRegions(evType);
                    if (regions != default)
                    {
                        if (regions.Contains(session.State.CurRegionID))
                        {
                            DbManager.FilterDB.UpdateDailyEventJoinCount(
                                session.State.Hwid, evType, session.State.IsChinese, session.State.IsEuropean
                            );
                        }
                    }
                }
            }

            if(!PartyManager.CanBeInPartyAtThisTime(session, session))
            {
                var partyLeaveReq = new Message(AgentMsgID.Client.PartyLeaveRequest);
                session.SendMessage(ProxyEndpoint.Remote, partyLeaveReq);
            }

            return ProxyMsgResult.PassThrough;
        }
    }
}
