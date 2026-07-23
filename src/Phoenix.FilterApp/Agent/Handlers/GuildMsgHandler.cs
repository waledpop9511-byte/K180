using System;
using System.Linq;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Agent.Session.Guild;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;
using Phoenix.Shared.Extensions;

namespace Phoenix.FilterApp.Agent.Handlers
{
    public enum GuildUpdateType : byte
    {
        //Basic member operations.
        Disband = 1,
        AddMember = 2,
        RemoveMember = 3,
        GuildInfo = 5,
        MemberInfo = 6,

        //Guild alliance system.
        AddUnionMember = 13,
        UnionMemberInfo = 14,
        UnionInfo = 18,

        LeadershipTransfer = 22,

        //Guild war system,.
        GuildWarStart = 25,
        GuildWarLost = 26,
        GuildWarWon = 27,
        GuildWarEnd = 28,
        GuildWarScore = 29,
        GuildWarTime = 31,
    }

    public enum UnionInfoType : byte
    {
        Left = 1,
        Banned = 2,
        Broken = 3
    }

    sealed class GuildMsgHandler : AgentNetMsgHandler
    {
        private const int MasterCommentMaxTitleLen = 100;
        private const int MasterCommentMaxTextLen = 1023;

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public GuildMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
            engine.MsgHandlerManager.SetHandler(
                this,
                AgentMsgID.Client.GuildInviteRequest,
                AgentMsgID.Client.UnionInviteRequest,
                AgentMsgID.Remote.GuildInfo,
                AgentMsgID.Remote.GuildCreateResponse,
                AgentMsgID.Remote.GuildUpdate,
                AgentMsgID.Remote.UnionInfo,

                AgentMsgID.Client.GuildUpdateMasterNoticeRequest
          );
        }

        public override ProxyMsgResult Execute(
           ProxyEndpoint source, AgentSession session, Message msg)
        {
            if (msg.ID == AgentMsgID.Client.GuildInviteRequest)
                return HandleGuildInviteRequest(session, msg);

            if (msg.ID == AgentMsgID.Client.UnionInviteRequest)
                return HandleUnionInviteRequest(session, msg);

            if (msg.ID == AgentMsgID.Remote.GuildInfo)
                return HandleGuildDataInfo(session, msg);

            if (msg.ID == AgentMsgID.Remote.GuildCreateResponse)
                return HandleGuildCreateResponse(session, msg, source);

            if (msg.ID == AgentMsgID.Remote.GuildUpdate)
                return HandleGuildInfoUpdate(session, msg);

            if (msg.ID == AgentMsgID.Remote.UnionInfo)
                return HandleUnionInfo(session, msg);

            if (msg.ID == AgentMsgID.Client.GuildUpdateMasterNoticeRequest)
                return HandleGuildMasterNoticeUpdateRequest(session, msg);

            Logger.Debug($"{nameof(GuildMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        private UnionInfo ParseUnionInfo(Message msg)
        {
            var result = new UnionInfo();
            msg.Read(out result.ID);
            msg.Read(out result.CurCrestRev);
            msg.Read(out result.LeadGuildID);
            msg.Read(out result.MemberCount);
            return result;
        }

        private UnionMemberInfo ParseUnionMemberInfo(Message msg)
        {
            var result = new UnionMemberInfo();
            msg.Read(out result.ID);
            result.Name = msg.ReadStringASCII();
            msg.Read(out result.Level);
            result.MasterName = msg.ReadStringASCII();
            msg.Read(out result.RefObjID);
            msg.Read(out result.MemberCount);
            return result;
        }

        private ProxyMsgResult HandleUnionInfo(AgentSession session, Message msg)
        {
            session.State.UnionInfo = ParseUnionInfo(msg);
            for (int i = 0; i < session.State.UnionInfo.MemberCount; i++)
                session.State.UnionInfo.Members.Add(ParseUnionMemberInfo(msg));
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleGuildInfoUpdate(AgentSession session, Message msg)
        {
            msg.Read(out GuildUpdateType updateType);

            if (updateType == GuildUpdateType.Disband)
            {
                lock (session.State.GuildInfo.Lock)
                {
                    session.State.HasGuild = false;
                    session.State.GuildInfo = new GuildInfo();
                }
                return ProxyMsgResult.PassThrough;
            }

            if (updateType == GuildUpdateType.AddMember)
            {
                lock (session.State.GuildInfo.Lock)
                {
                    session.State.GuildInfo.Members.Add(ParseGuildMemberInfo(msg));
                }
            }

            if (updateType == GuildUpdateType.RemoveMember)
            {
                msg.Read(out int charID);
                msg.Read(out byte reason);

                lock (session.State.GuildInfo.Lock)
                {
                    GuildMemberInfo memberInfo = session.State.GuildInfo.Members.FirstOrDefault(
                        member => member.CharID == charID
                        );

                    if (memberInfo != null)
                    {
                        //Make sure the players (who got kicked) HasGuild flag is set to false after this.
                        if (ServiceManager.TryGetAgentSessionByCharID(out AgentSession memberSession, memberInfo.CharID))
                            memberSession.State.HasGuild = false;

                        session.State.GuildInfo.Members.Remove(memberInfo);
                    }
                }
            }

            if (updateType == GuildUpdateType.AddUnionMember)
            {
                lock (session.State.UnionInfo.Lock)
                {
                    session.State.UnionInfo.Members.Add(ParseUnionMemberInfo(msg));
                }
            }

            if (updateType == GuildUpdateType.UnionInfo)
            {
                msg.Read(out UnionInfoType type);

                lock (session.State.UnionInfo.Lock)
                {
                    if (type == UnionInfoType.Left || type == UnionInfoType.Banned)
                    {
                        msg.Read(out int guildID);
                        UnionMemberInfo memberInfo = session.State.UnionInfo.Members.FirstOrDefault(
                            member => member.ID == guildID
                            );

                        if (memberInfo != null)
                        {
                            session.State.UnionInfo.Members.Remove(memberInfo);
                        }
                    }

                    if (type == UnionInfoType.Broken)
                    {
                        //Kicked.. well.. union disbanded !
                        session.State.UnionInfo = new UnionInfo();
                    }
                }
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleGuildDataInfo(AgentSession session, Message msg)
        {
            try
            {
                session.State.HasGuild = true;
                session.State.GuildInfo = ParseGuildInfoAndMembers(msg);
            }
            catch (Exception ex)
            {
                Logger.Warn(ex, "Exception occoured while reading guild info.");
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleGuildCreateResponse(AgentSession session, Message msg, ProxyEndpoint source)
        {
            if(source == ProxyEndpoint.Client)
            {
                Logger.Warn($"Someone (dbid {session.State.DBID}) trying to send guild create response... Dump = {msg.GetBytes().GetHexDump()}.");
                return ProxyMsgResult.Block;
            }

            try
            {
                msg.Read(out byte success);

                if (success == 1)
                {
                    session.State.GuildInfo = ParseGuildInfoAndMembers(msg);
                    session.State.HasGuild = true;
                }
            }
            catch (Exception ex)
            {
                Logger.Warn(ex, "Exception occoured while reading guild create response. Dumping.");
                Logger.Warn(msg.GetBytes().GetHexDump());
            }
            return ProxyMsgResult.PassThrough;
        }


        private ProxyMsgResult HandleGuildInviteRequest(AgentSession session, Message msg)
        {
            //TODO: Notify user that he cannot invite other players to guild while on battle state.
            if (CooldownManager.IsOnBattleState(session))
                return ProxyMsgResult.Block;

            BasicLimitConfig cfg = ConfigManager.BasicLimits;
            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            session.State.TryRefreshCharDataRecord(useDbRegion: false);

            //TODO: Notify userr that he cannot invite other players to guild because max guild member count reached.
            if (session.State.CharDataRecord.GuildMemberCount >= cfg.MaxGuildMembers)
            {
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.GuildMaxMembersLimitReached);
                return ProxyMsgResult.Block;
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleUnionInviteRequest(AgentSession session, Message msg)
        {
            //TODO: Notify user that he cannot invite other players to union while on battle state.
            if (CooldownManager.IsOnBattleState(session))
                return ProxyMsgResult.Block;

            BasicLimitConfig cfg = ConfigManager.BasicLimits;
            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            session.State.TryRefreshCharDataRecord(useDbRegion: false);

            //TODO: Notify userr that he cannot invite other players to union because max union guild count reached.
            if (session.State.CharDataRecord.UnionMemberCount >= cfg.MaxUnionMembers)
            {
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.UnionMaxMembersLimitReached);
                return ProxyMsgResult.Block;
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleGuildMasterNoticeUpdateRequest(AgentSession session, Message msg)
        {
            string title = msg.ReadStringASCII();
            string text = msg.ReadStringASCII();

            if (title.Length > MasterCommentMaxTitleLen || text.Length > MasterCommentMaxTextLen)
            {
                Logger.Warn(
                    $"{nameof(HandleGuildMasterNoticeUpdateRequest)} - title or text len > max. Player will be disconnected. CharName = {session.State.CharName}."
                    );

                return ProxyMsgResult.Disconnect;
            }

            return ProxyMsgResult.PassThrough;
        }

        private static GuildMemberInfo ParseGuildMemberInfo(Message msg)
        {
            var memberInfo = new GuildMemberInfo();

            msg.Read(out memberInfo.CharID);
            memberInfo.Name = msg.ReadStringASCII();
            msg.Read(out memberInfo.MemberClass);
            msg.Read(out memberInfo.Level);
            msg.Read(out memberInfo.DonatedGP);
            msg.Read(out memberInfo.Permission);
            msg.Read(out memberInfo.Contribution);
            msg.Read(out memberInfo.GuildWarKill);
            msg.Read(out memberInfo.GuildWarKilled);
            memberInfo.Nickname = msg.ReadStringASCII();
            msg.Read(out memberInfo.RefObjID);
            msg.Read(out memberInfo.SiegeAuthority);
            msg.Read(out memberInfo.IsOffline);

            return memberInfo;
        }

        private static GuildInfo ParseGuildInfo(Message msg)
        {
            var guildInfo = new GuildInfo();
            msg.Read(out guildInfo.ID);
            guildInfo.Name = msg.ReadStringASCII();
            msg.Read(out guildInfo.Level);
            msg.Read(out guildInfo.GatheredSP);
            guildInfo.MasterCommentTitle = msg.ReadStringASCII();
            guildInfo.MasterCommentText = msg.ReadStringASCII();
            msg.Read(out guildInfo.CurCrestRev);
            msg.Read(out guildInfo.MercenaryAttr);
            msg.Read(out guildInfo.MemberCount);
            return guildInfo;
        }

        private static GuildInfo ParseGuildInfoAndMembers(Message msg)
        {
            var guildInfo = ParseGuildInfo(msg);
            for (int i = 0; i < guildInfo.MemberCount; i++)
                guildInfo.Members.Add(ParseGuildMemberInfo(msg));
            return guildInfo;
        }
    }
}