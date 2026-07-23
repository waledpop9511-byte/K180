using System.Collections.Generic;
using System.Linq;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.Data.Config.EventBot;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Managers.IngameEvents;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Agent.Session.Party;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    public enum PartyUpdateType : byte
    {
        Dismissed = 1,
        Joined = 2,
        Leave = 3,
        Member = 6,
        Leader = 9
    }

    class PartyMsgHandler : AgentNetMsgHandler
    {
        private const int MaxPartyMatchingTitleTextLength = 250;

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public PartyMsgHandler(AgentNetEngine engine) : base(engine)
        {
            engine.MsgHandlerManager.SetHandler(this,
                AgentMsgID.Client.PartyCreateRequest,
                AgentMsgID.Client.PartyInviteRequest,
                AgentMsgID.Client.PartyMatchingFormRequest,
                AgentMsgID.Client.PartyMatchingChangeRequest,
                AgentMsgID.Client.PartyMatchingJoinRequest,
                AgentMsgID.Remote.PartyMatchingFormResponse,
                AgentMsgID.Remote.PartyCreateFromMatching,
                AgentMsgID.Client.PartyMatchingDeleteRequest,
                AgentMsgID.Client.PartyLeaveRequest,
                AgentMsgID.Remote.PartyUpdate,
                AgentMsgID.Remote.PartyCreate,
                AgentMsgID.Remote.PartyMatchingDeleteResponse);
        }

        private ProxyMsgResult HandlePartyCreateRequest(AgentSession session, Message msg)
        {
            msg.Read(out int gameID);
            bool foundSession = ServiceManager.TryGetAgentSessionByGameID(out AgentSession targetSession, gameID);

            if (!foundSession)
            {
                Logger.Warn("party create found session == false ???");
                return ProxyMsgResult.PassThrough;
            }


            if (!PartyManager.CanBeInPartyAtThisTime(session, targetSession, true))
                return ProxyMsgResult.Block;

            return ProxyMsgResult.PassThrough;
        }


        private ProxyMsgResult HandlePartyMatchingJoinRequest(AgentSession session, Message msg)
        {
            msg.Read(out int matchingID);
            List<AgentSession> sameMatchingSessions = ServiceManager.GetAgentSessionsByPartyMatchingID(
                matchingID
                );

            if (sameMatchingSessions.Count == 0)
            {
                //Logger.Warn("sameMatchingSessions.Count == 0 ???");
                return ProxyMsgResult.PassThrough;
            }

            AgentSession firstSessionInMatching = sameMatchingSessions[0];

            if (!PartyManager.CanBeInPartyAtThisTime(firstSessionInMatching, session, true))
            {
                var resp = new Message(0xB06D, encrypted: false, massive: false);
                resp.Write<byte>(2);
                resp.Write<short>(0);
                session.SendMessage(ProxyEndpoint.Client, resp);

                FilterClientMsgBuilder.SendTopMsg(session, "Can not join this party at this moment", AutoTopMsgType.Quest);
                return ProxyMsgResult.Block;
            }

            return ProxyMsgResult.PassThrough;
        }

        public override ProxyMsgResult Execute(ProxyEndpoint source, AgentSession session, Message msg)
        {
            if(msg.ID == AgentMsgID.Client.PartyCreateRequest)
            {
                //Check if the party creation / invitation / matching join is allowed in current region.
                bool isRestricted = PartyManager.IsPartyDisabledInCurRegion(session.State.CurRegionID);

                if (isRestricted)
                {
                    MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ActionNotAllowed);
                    return ProxyMsgResult.Block;
                }

                return HandlePartyCreateRequest(session, msg);
            }

            if (msg.ID == AgentMsgID.Client.PartyMatchingJoinRequest)
            {
                if (source == ProxyEndpoint.Client)
                {
                    //Check if the party creation / invitation / matching join is allowed in current region.
                    bool isRestricted = PartyManager.IsPartyDisabledInCurRegion(session.State.CurRegionID);

                    if (isRestricted)
                    {
                        MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                        FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ActionNotAllowed);
                        return ProxyMsgResult.Block;
                    }
                }

                return HandlePartyMatchingJoinRequest(session, msg);
            }

            if (msg.ID == AgentMsgID.Client.PartyInviteRequest)
                return HandlePartyInviteRequest(session, msg);

            if (msg.ID == AgentMsgID.Client.PartyLeaveRequest)
                return HandlePartyLeaveRequest(session, msg);

            if (msg.ID == AgentMsgID.Client.PartyMatchingDeleteRequest)
                return HandlePartyMatchingDeleteRequest(session, msg);

            if (msg.ID == AgentMsgID.Remote.PartyUpdate && source == ProxyEndpoint.Remote)
                return HandlePartyUpdate(session, msg);

            if (
                msg.ID == AgentMsgID.Client.PartyMatchingFormRequest ||
                msg.ID == AgentMsgID.Client.PartyMatchingChangeRequest
                )
            {
                //On req, MatchingID is always 0 ? That's pretty weird.. check server side handler later.
                return HandlePartyMatchingFormOrChangeRequest(session, msg);
            }

            if (msg.ID == AgentMsgID.Remote.PartyMatchingFormResponse && source == ProxyEndpoint.Remote)
                return HandlePartyMatchingFormResponse(session, msg);

            if (msg.ID == AgentMsgID.Remote.PartyCreate || msg.ID == AgentMsgID.Remote.PartyCreateFromMatching)
                return HandlePartyCreateResponse(session, msg);

            if (msg.ID == AgentMsgID.Remote.PartyMatchingDeleteResponse)
                return HandlePartyMatchingDeleteResponse(session, msg);

#if TRUE==FALSE
            //NOTE: Experimental feature, disable on production.
            if (msg.ID == AgentMsgID.Remote.PartyCreateFromMatching && source == ProxyEndpoint.Remote)
                return await this.HandlePartyCreateFromMatchingAsync(session, msg).ConfigureAwait(false);
#endif

            Logger.Debug($"{nameof(PartyMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        //From matching or normal - identical.
        private ProxyMsgResult HandlePartyCreateResponse(AgentSession session, Message msg)
        {
            var ptInfo = ParsePartyInfo(msg);

            for (int i = 0; i < ptInfo.MemberCount; i++)
            {
                lock (ptInfo.Lock) 
                    ptInfo.Members.Add(ParsePartyMemberInfo(msg));
            }

            session.State.PartyInfo = ptInfo;
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandlePartyMatchingDeleteResponse(AgentSession session, Message msg)
        {
            msg.Read(out byte result);
            if (result != 1)
                return ProxyMsgResult.PassThrough;

            msg.Read(out int matchingID);
            RefDataManager.PartyMatchInfoMap.TryRemove(matchingID, out _);

            Logger.Info("matching delete resp - remain count in list {0}", RefDataManager.PartyMatchInfoMap.Count);

            return ProxyMsgResult.PassThrough;

        }
        private ProxyMsgResult HandlePartyLeaveRequest(AgentSession session, Message msg)
        {
            //Logger.Info($"{session.State.CharName} IsInParty update to false, because sent leave request");
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandlePartyMatchingDeleteRequest(AgentSession session, Message msg)
        {
            PartyManager.ResetPartyMatchingIDs(session.State.PartyMatchingID);
            //Logger.Info($"{session.State.CharName} IsInParty update to false, because sent leave request");
            return ProxyMsgResult.PassThrough;
        }

        private PartyInfo ParsePartyInfo(Message msg)
        {
            var res = new PartyInfo();
            msg.Read(out res.UnkFirst);
            msg.Read(out res.ID);
            msg.Read(out res.MasterIndex);
            msg.Read(out res.SettingsFlag);
            msg.Read(out res.MemberCount);
            return res;
        }

        private PartyMemberInfo ParsePartyMemberInfo(Message msg)
        {
            var result = new PartyMemberInfo();

            msg.Read(out result.UnkFirst);
            msg.Read(out result.Index);
            result.Name = msg.ReadStringASCII();
            msg.Read(out result.RefObjID);
            msg.Read(out result.Level);
            msg.Read(out result.HealthMana);

            //Position
            msg.Read(out result.RegionID);

            //NOTE: Exact positions are NOT currently assigneD !
            if (result.RegionID < short.MaxValue)
            {
                msg.Read(out ushort tmpOffsetX);
                msg.Read(out ushort tmpOffsetY);
                msg.Read(out ushort tmpOffsetZ);

                //Logger.Info("PosInfo: < short.MaxValue");
            }
            else
            {

                msg.Read(out float tmpOffsetX);
                msg.Read(out float tmpOffsetY);
                msg.Read(out float tmpOffsetZ);
                //Logger.Info("PosInfo: >= short.MaxValue");
            }

            msg.Read(out result.WorldID);
            msg.Read(out result.WorldLayerID);

            result.GuildName = msg.ReadStringASCII();
            msg.Read(out result.UnkSecond);
            msg.Read(out result.PrimaryMastery);
            msg.Read(out result.SecondaryMastery);

            return result;
        }
        private ProxyMsgResult HandlePartyUpdate(AgentSession session, Message msg)
        {
            msg.Read(out PartyUpdateType updateType);

            if (updateType == PartyUpdateType.Dismissed)
            {
                lock (session.State.PartyInfo.Lock)
                {
                    session.State.PartyInfo.Reset();
                    PartyManager.ResetPartyMatchingIDs(session.State.PartyMatchingID);
                }

                //Logger.Info($"{session.State.CharName} IsInParty update to false, because party dismissed");
            }

            if (updateType == PartyUpdateType.Joined)
            {
                lock (session.State.PartyInfo.Lock)
                {
                    session.State.PartyInfo.Members.Add(ParsePartyMemberInfo(msg));
                    ++session.State.PartyInfo.MemberCount;
                }
            }

            if (updateType == PartyUpdateType.Leave)
            {
                msg.Read(out int memberIndex);
                msg.Read(out byte reason);

                lock (session.State.PartyInfo.Lock)
                {
                    PartyMemberInfo member = session.State.PartyInfo.Members.FirstOrDefault(
                        item => item.Index == memberIndex);

                    //20.11.2021 - ConcurrentBag<T> update.
                    //session.State.PartyInfo.Members.TryTake(out PartyMemberInfo _);
                    session.State.PartyInfo.Members.Remove(member);
                    --session.State.PartyInfo.MemberCount;

                    //NOTE: Temporal bugfix. (Party info of player who left pt forcebly for whatever reason needs to be cleared).
                    if (member != null)
                    {
                        AgentSession memberSession = null;
                        if (ServiceManager.TryGetAgentSessionByCharname(out memberSession, member.Name))
                            memberSession.State.PartyInfo.Reset();
                        else if (ServiceManager.TryGetAgentSessionByNickname(out memberSession, member.Name))
                            memberSession.State.PartyInfo.Reset();
                    }
                }
            }


            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandlePartyInviteRequest(AgentSession session, Message msg)
        {
            //Check global party invitation restriction for this region.
            bool isRestricted = PartyManager.IsPartyDisabledInCurRegion(session.State.CurRegionID);

            if (isRestricted)
            {
                MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ActionNotAllowed);
                return ProxyMsgResult.Block;
            }

            msg.Read(out int candidateGameID);
            bool bHasCandidate = ServiceManager.TryGetAgentSessionByGameID(
                out AgentSession candidateSession, candidateGameID
                );

            if (!PartyManager.CanBeInPartyAtThisTime(session, candidateSession, true))
                return ProxyMsgResult.Block;

            /*
            RegionRestrictionConfig cfg = ConfigManager.RegionRestrictions;

            msg.Read(out int targetGameID);

            bool joinSameRaceRestricted = cfg.RegionRestrictions.Any(
                   def => def.RegionID == session.State.CurRegionID &&
                   def.DisableJoinPartyOfOtherRace
                );

            if (joinSameRaceRestricted)
            {
                if (!ServiceManager.TryGetAgentSessionByGameID(out AgentSession targetSession, targetGameID))
                    return ProxyMsgResult.PassThrough;

                bool isInviterChina = session.State.IsChinese;
                bool isTargetChina = targetSession.State.IsChinese;

                //Check ch.
                if (isInviterChina && isTargetChina)
                    return ProxyMsgResult.Block;

                //Check eu... if both not china but same race means they both are eu.
                if (!isInviterChina && !isTargetChina)
                    return ProxyMsgResult.Block;
            }*/

            return ProxyMsgResult.PassThrough;
        }

        #region Test party force leave on join system, unused

#if (TRUE == FALSE)
        private ProxyMsgResult HandlePartyCreateFromMatchingAsync(AgentSession session, Message msg)
        {
            //Logger.Info($"{session.State.CharName} IsInParty update to true, because joined party");

            msg.Read(out byte unkByte0);
            msg.Read(out uint partyID);
            msg.Read(out uint masterIndex);
            msg.Read(out byte settingsFlag);
            msg.Read(out byte memberCount);

     
            var sb = new StringBuilder();

            int chMemberCount = 0;
            int euMemberCount = 0;

            for(int i = 0; i < memberCount; i++)
            {
                msg.Read(out byte unkByte1);
                msg.Read(out uint memberIndex);
                string memberName = msg.ReadStringASCII();
                msg.Read(out int memberRefObjID);
                msg.Read(out byte memberLvl);
                msg.Read(out byte memberHpMp);
                msg.Read(out ushort memberRegionID);
                msg.Read(out ushort memberPosOffsetX);
                msg.Read(out ushort memberPosOffsetY);
                msg.Read(out ushort memberPosOffsetZ);
                msg.Read(out ushort memberWorldID);
                msg.Read(out ushort memberWorldLayerID);
                string memberGuildName = msg.ReadStringASCII();
                msg.Read(out byte unkByte2);
                msg.Read(out uint memberPrimaryMasteryID);
                msg.Read(out uint memberSecondaryMasteryID);

        #region Unused
                /*
                sb.AppendLine("=================================");

                sb.AppendFormat("unkByte1 = 0x{0:X}, idx = {1}, name = {2}, refObjID = {3}, lvl = {4}",
                    unkByte1, memberIndex, memberName, memberRefObjID, memberLvl);
                sb.AppendLine();

                sb.AppendFormat("hpmp = 0x{0:X}, RegionID = {1}, OffsetX = {2}, OffsetY = {3}, OffsetZ = {4}",
                    memberHpMp, memberRegionID, memberPosOffsetX, memberPosOffsetY, memberPosOffsetZ);
                sb.AppendLine();

                sb.AppendFormat("worldID = {0}, worldLayerID = {1}",
                    memberWorldID, memberWorldLayerID);
                sb.AppendLine();

                sb.AppendFormat("guildName = {0}, unkByte2 = 0x{1:X}, primaryMasteryID = {2}, secondaryMasteryID = {3}",
                    memberGuildName, unkByte2, memberPrimaryMasteryID, memberSecondaryMasteryID);
                sb.AppendLine();
                sb.AppendLine("=================================");*/

        #endregion

                //No need to call IsEuropeRaceRefObjId..
                bool isChina = RefDataManager.IsChinaRaceRefObjID(memberRefObjID);

                if (isChina)
                    ++chMemberCount;
                else ++euMemberCount;
            }


            RegionRestrictionConfig cfg = ConfigManager.GetRegionRestrictionsConfig();

            msg.Read(out int targetGameID);

            bool joinSameRaceRestricted = cfg.RegionRestrictions.Any(
                   def => def.RegionID == session.State.CurRegionID &&
                   def.RestrictionType.HasFlag(RegionRestrictionType.DisableJoinPartyOfOtherRace)
                );

            if (joinSameRaceRestricted)
            {
                //Don't need to check if eu, we alredy know this.. if the player is china :)
                bool isPlayerChina = session.State.IsChinese;
                bool hasSameRaceMembers = (isPlayerChina ? (chMemberCount > 1) : (euMemberCount > 1));

                if (hasSameRaceMembers)
                {
                    //Logger.Info("More than 1 player of same race in pt, leaving.");
                    var leaveReq = new Message(0x7061);
                    this.Engine.SendMessage(ProxyEndpoint.Remote, session, leaveReq, true);
                    return ProxyMsgResult.PassThrough;
                }
            }

            //Logger.Warn(sb.ToString());
            return ProxyMsgResult.PassThrough;
        }

#endif
        #endregion


        private ProxyMsgResult HandlePartyMatchingFormOrChangeRequest(AgentSession session, Message msg)
        {
            try
            {
                msg.Read(out int matchingID);
                msg.Read(out uint partyID);
                msg.Read(out byte settingsFlag);
                msg.Read(out byte purpose);
                msg.Read(out byte lvlRangeMin);
                msg.Read(out byte lvlRangeMax);
                string title = msg.ReadStringASCII();

                if (msg.RemainRead > 0)
                    title = msg.ReadStringUnicode();

                if (title.Length < 0 || title.Length >= MaxPartyMatchingTitleTextLength)
                {
                    MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ExploitAbuserNotification);
                    return ProxyMsgResult.Disconnect;
                }

                bool isRestricted = PartyManager.IsPartyDisabledInCurRegion(session.State.CurRegionID);

                if (isRestricted)
                {
                    MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ActionNotAllowed);
                    return ProxyMsgResult.Block;
                }

                int id = (matchingID != 0) ? matchingID : PartyManager.LastFormedPartyID + 1;

                //Logger.Info("MatchingID = {0}, PartyID = {1}, tmp id = {2}", matchingID, partyID, id);
                if (RefDataManager.PartyMatchInfoMap.ContainsKey(id))
                    RefDataManager.PartyMatchInfoMap[id].Title = title;
                else RefDataManager.PartyMatchInfoMap.TryAdd(id, new PartyMatchCustomInfo(title));

                var updateMsg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                updateMsg.Write(FilterClientAckMsgType.PartyMatchInfoUpdate);
                updateMsg.Write<int>(id);
                updateMsg.WriteStringUnicode(title);

                ServiceManager.BroadcastToAllAgentClients(updateMsg);
            }
            catch
            {
                //Ignore (unibot bug etc).
            }
            return ProxyMsgResult.PassThrough;
        }



        private ProxyMsgResult HandlePartyMatchingFormResponse(AgentSession session, Message msg)
        {
            EvLuckyPartyConfig luckyPartyCfg = ConfigManager.EvLuckyParty;


            byte result = msg.Read<byte>();

            //Check if forming party @ matching succeeded.
            if (result != 0x01)
                return ProxyMsgResult.PassThrough;

            msg.Read(out int matchingID);
            session.State.PartyMatchingID = matchingID;
            msg.Read(out int partyID);

            //Logger.Info($"Formed party matching id = {matchingID}");

            PartyManager.LastFormedPartyID = matchingID;

            //If the event is running and the id of party is lucky one we can give rewards.

            if (luckyPartyCfg.Enabled)
            {
                bool isEventRunning = IngameEventManager.GetIsEventRunning(CustomIngameEventType.LuckyParty);

                if (isEventRunning && matchingID == IngameEventManager.LuckyPartyMatchingID)
                {
                    //The event is finished, scheduler needs to know about this before OnEnded event fired..
                    IngameEventManager.SetEventRunningState(CustomIngameEventType.LuckyParty, false);

                    //TODO: Notify schedule manager that the event is over.
                    DbManager.FilterDB.EvLuckyPartyGiveReward(session.State.DBID);

                    Logger.Info($"Lucky party - given reward to CharID {session.State.DBID}, notifying event end.");

                    //Notify players that the event has started.
                    MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

                    var winnerNotice = new Message(AgentMsgID.Remote.ChatUpdate);
                    winnerNotice.Write(ChatType.Notice);

                    string noticeMsg =
                        msgCfg.LuckyPartyEventEndedWithWinner
                        .Replace("{charname}", session.State.CharName)
                        .Replace("{party_matching_nr}", matchingID.ToString()
                        );

                    winnerNotice.WriteStringASCII(noticeMsg);

                    ServiceManager.BroadcastToAllSpawnedAgentClients(winnerNotice);
                }
            }


            return ProxyMsgResult.PassThrough;
        }
    }
}
