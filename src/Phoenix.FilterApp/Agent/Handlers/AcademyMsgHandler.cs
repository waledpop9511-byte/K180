using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config.Agent;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;
using System;
using System.Reflection;
using System.Linq;
using Phoenix.FilterApp.Agent.Session.Academy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    public class AcademyMemberInfo
    {
        public uint AcademyID;
        public uint CharID;
        public uint RefObjID;
        public string CharName;
        public byte MemberClass;
        public byte CharJoinedLevel;
        public byte[] JoinDate = new byte[16];
        public byte CharCurLevel;
        public byte CharMaxLevel;
        public uint HonorPoint;
        public bool IsOffline;
        public uint WorldLayer;
        public ushort RegionID;
        public ushort OffsetX;
        public ushort OffsetY;
        public ushort OffsetZ;
        public string Name;

        public bool TryParse(Message msg)
        {
            bool result = false;
            try
            {
                msg.Read(out this.AcademyID);
                msg.Read(out this.CharID);
                msg.Read(out this.RefObjID);
                this.CharName = msg.ReadStringASCII();
                msg.Read(out this.MemberClass);
                msg.Read(out this.CharJoinedLevel);
                msg.Read<byte>(this.JoinDate);
                msg.Read(out this.CharCurLevel);
                msg.Read(out this.CharMaxLevel);
                msg.Read(out this.HonorPoint);
                msg.Read(out this.IsOffline);
                msg.Read(out this.WorldLayer);
                msg.Read(out this.RegionID);
                msg.Read(out this.OffsetX);
                msg.Read(out this.OffsetY);
                msg.Read(out this.OffsetZ);
                this.Name = msg.ReadStringASCII();
                result = true;
            }
            catch(Exception ex)
            {

            }
            return result;
        }
    }

    class AcademyMsgHandler : AgentNetMsgHandler
    {
        private const int MaxAcademyMatchingTitleTextLen = 100;

        private const int MaxAcademyCommentTitleLen = 100;
        private const int MaxAcademyCommentTextLen = 1023;

        private class AcademyMatchingUpdateReqInfo
        {
            public uint MatchingID;
            public uint AcademyID;
            public byte MemberClass;
            public string TitleText;

            public bool TryParse(Message msg)
            {
                bool result = false;

                try
                {
                    msg.Read(out MatchingID);
                    msg.Read(out AcademyID);
                    msg.Read(out MemberClass);
                    TitleText = msg.ReadStringASCII();
                    result = true;
                }
                catch
                {
                }

                return result;
            }
        }

        private enum AcademyUpdateType : byte
        {
            Disband = 1,
            AddMember = 2,
            DelMember = 3,
            Graduate = 4,
            MemberInfo = 5,
            Comment = 7,
            Created = 10,
            MemberPosition = 13,
        }


        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public AcademyMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
            engine.MsgHandlerManager.SetHandler(
                this,
                AgentMsgID.Client.AcademyCreateRequest,
                AgentMsgID.Client.AcademyInviteRequest,
                AgentMsgID.Client.AcademyMatchingJoinRequest,
                AgentMsgID.Remote.AcademyRankingInfo,
                AgentMsgID.Remote.AcademyInfo,

                AgentMsgID.Client.AcademyMatchingCreateRequest,
                AgentMsgID.Client.AcademyMatchingUpdateRequest,

                AgentMsgID.Client.AcademyUpdateCommentRequest,

                AgentMsgID.Remote.AcademyUpdate
                );
        }

        public override ProxyMsgResult Execute(ProxyEndpoint source, AgentSession session, Message msg)
        {
            if (msg.ID == AgentMsgID.Client.AcademyCreateRequest)
                return HandleAcademyCreateRequest();

            if (msg.ID == AgentMsgID.Client.AcademyInviteRequest)
                return HandleAcademyInviteRequest();

            if (msg.ID == AgentMsgID.Client.AcademyMatchingJoinRequest)
                return HandleAcademyMatchingJoinRequest();

            if (msg.ID == AgentMsgID.Remote.AcademyRankingInfo)
                return HandleAcademyRankingInfo(session, msg);

            if (msg.ID == AgentMsgID.Remote.AcademyInfo)
                return HandleAcademyInfo(session, msg);

            if (msg.ID == AgentMsgID.Client.AcademyMatchingCreateRequest)
                return HandleAcademyMatchingCreateRequest(session, msg);

            if (msg.ID == AgentMsgID.Client.AcademyMatchingUpdateRequest)
                return HandleAcademyMatchingUpdateRequest(session, msg);

            if (msg.ID == AgentMsgID.Client.AcademyUpdateCommentRequest)
                return HandleAcademyUpdateCommentRequest(session, msg);

            if (msg.ID == AgentMsgID.Remote.AcademyUpdate)
                return HandleAcademyUpdate(session, msg);

            if (msg.ID == AgentMsgID.Remote.AcademyLeaveResponse)
                return HandleAcademyLeaveResponse(session, msg);

            Logger.Debug($"{nameof(AcademyMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleAcademyUpdate(AgentSession session, Message msg)
        {
            msg.Read(out AcademyUpdateType updateType);
            if(updateType == AcademyUpdateType.AddMember)
            {
                var memberInfo = new AcademyMemberInfo();
                bool parsed = memberInfo.TryParse(msg);
                if(!parsed)
                {
                    Logger.Warn("Failed to parse academy member info (add member)");
                    return ProxyMsgResult.PassThrough;
                }

                lock(session.State.AcademyInfo.Lock)
                    session.State.AcademyInfo.Members.Add(memberInfo);

                return ProxyMsgResult.PassThrough;
            }

            if(updateType == AcademyUpdateType.DelMember)
            {
                msg.Read(out uint charID);
                msg.Read(out byte leaveReason);

                lock(session.State.AcademyInfo.Lock)
                {
                    session.State.AcademyInfo.Members.Remove(
                       session.State.AcademyInfo.Members.FirstOrDefault(member => member.CharID == charID)
                       );
                }
            }

            if(updateType == AcademyUpdateType.Disband)
            {
                msg.Read(out byte result);
                if (result != 0x02)
                {
                    session.State.AcademyInfo.Reset();
                }
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleAcademyLeaveResponse(AgentSession session, Message msg)
        {
            msg.Read(out byte result);

            if (result != 0x02)
                session.State.AcademyInfo.Reset();

            return ProxyMsgResult.PassThrough;
        }
        private ProxyMsgResult HandleAcademyUpdateCommentRequest(AgentSession session, Message msg)
        {
            string title = msg.ReadStringASCII();
            string comment = msg.ReadStringASCII();

            if (title.Length > MaxAcademyCommentTitleLen || comment.Length > MaxAcademyCommentTextLen)
            {
                Logger.Warn(
                    $"{nameof(HandleAcademyUpdateCommentRequest)} - title / comment text len over max. Player will be disconnected. CharName = {session.State.CharName}."
                    );

                return ProxyMsgResult.Disconnect;
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleAcademyInfo(AgentSession session, Message msg)
        {
            MiscConfig miscCfg = ConfigManager.Misc;
            //Console.WriteLine(msg.GetBytes().GetHexDump());

            //means the old info is not valid anymore
            session.State.AcademyInfo.Reset();

            msg.Read(out uint academyId);
            byte[] createTimeSpan = new byte[16];
            msg.Read<byte>(createTimeSpan);
            msg.Read(out byte rank);
            string commentTitle = msg.ReadStringASCII();
            string commentText = msg.ReadStringASCII();
            msg.Read(out byte memberCount);

            var newMsg = new Message(AgentMsgID.Remote.AcademyInfo);

            newMsg.Write<uint>(academyId);
            newMsg.Write<byte>(createTimeSpan);
            newMsg.Write<byte>(rank);
            newMsg.WriteStringASCII(commentTitle);
            newMsg.WriteStringASCII(commentText);
            newMsg.Write<byte>(memberCount);

            for (int i = 0; i < memberCount; i++)
            {
                var memberInfo = new AcademyMemberInfo();
                memberInfo.TryParse(msg);

                if(session.State.DBID == memberInfo.CharID && miscCfg.EnableCustomAcademyRankings)
                {
                    CustomAcademyRankDbRecord dbRecord = DbManager.FilterDB.GetCustomAcademyRankDbRecord(
                        session.State.CharName
                    );
                    memberInfo.HonorPoint = (uint)dbRecord.Points;
                }

                newMsg.Write<uint>(memberInfo.AcademyID);
                newMsg.Write<uint>(memberInfo.CharID);
                newMsg.Write<uint>(memberInfo.RefObjID);
                newMsg.WriteStringASCII(memberInfo.CharName);
                newMsg.Write<byte>(memberInfo.MemberClass);
                newMsg.Write<byte>(memberInfo.CharJoinedLevel);
                newMsg.Write<byte>(memberInfo.JoinDate);
                newMsg.Write<byte>(memberInfo.CharCurLevel);
                newMsg.Write<byte>(memberInfo.CharMaxLevel);
                newMsg.Write<uint>(memberInfo.HonorPoint);
                newMsg.Write<bool>(memberInfo.IsOffline);
                newMsg.Write<uint>(memberInfo.WorldLayer);
                newMsg.Write<ushort>(memberInfo.RegionID);
                newMsg.Write<ushort>(memberInfo.OffsetX);
                newMsg.Write<ushort>(memberInfo.OffsetY);
                newMsg.Write<ushort>(memberInfo.OffsetZ);
                newMsg.WriteStringASCII(memberInfo.Name);

                lock (session.State.AcademyInfo.Lock)
                    session.State.AcademyInfo.Members.Add(memberInfo);
            }

            Engine.SendMessage(ProxyEndpoint.Client, session, newMsg);

            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleAcademyRankingInfo(AgentSession session, Message msg)
        {
            MiscConfig miscCfg = ConfigManager.Misc;
            if (!miscCfg.EnableCustomAcademyRankings)
                return ProxyMsgResult.PassThrough;

            if (msg.Length == 3)
                return ProxyMsgResult.PassThrough;

            msg.Read(out byte pageNr);
            msg.Read(out byte entryCount);

            

            if (entryCount == 0)
                return ProxyMsgResult.PassThrough;


            var newMsg = new Message(AgentMsgID.Remote.AcademyRankingInfo);
            newMsg.Write<byte>(pageNr);
            newMsg.Write<byte>(entryCount);

            for (int i = 0; i < entryCount; i++)
            {
                msg.Read(out uint rank);
                msg.Read(out byte buff);
                string charName = msg.ReadStringASCII();
                msg.Read(out byte curLevel);
                msg.Read(out byte maxLevel);
                msg.Read(out uint points);
                string guildName = msg.ReadStringASCII();

                CustomAcademyRankDbRecord record = DbManager.FilterDB.GetCustomAcademyRankDbRecord(
                    charName
                );

                if (string.IsNullOrEmpty(record.NickName))
                    record.NickName = "<no job>";

                newMsg.Write<uint>(rank);
                newMsg.Write<byte>(buff);
                newMsg.WriteStringASCII(record.NickName);
                newMsg.Write<byte>(curLevel);
                newMsg.Write<byte>(maxLevel);
                newMsg.Write<int>(record.Points);
                newMsg.WriteStringASCII(guildName);
            }

            Engine.SendMessage(ProxyEndpoint.Client, session, newMsg);
            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleAcademyCreateRequest()
        {
            BasicLimitConfig cfg = ConfigManager.BasicLimits;

            //TODO: Notify player that academy creation is disabled.
            if (cfg.DisableAcademyCreation)
                return ProxyMsgResult.Block;

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleAcademyInviteRequest()
        {
            BasicLimitConfig cfg = ConfigManager.BasicLimits;

            //TODO: Notify player that inviting other players to academy is disabled.
            if (cfg.DisableAcademyJoining)
                return ProxyMsgResult.Block;

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleAcademyMatchingJoinRequest()
        {
            BasicLimitConfig cfg = ConfigManager.BasicLimits;

            //TODO: Notify player that joining academy is currently disabled.
            if (cfg.DisableAcademyJoining)
                return ProxyMsgResult.Block;

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleAcademyMatchingCreateRequest(AgentSession session, Message msg)
        {
            var info = new AcademyMatchingUpdateReqInfo();
            bool parsed = info.TryParse(msg);

            if (!parsed)
            {
                Logger.Warn(
                    $"{nameof(HandleAcademyCreateRequest)} malformed msg. Player will be disconnected. CharName = {session.State.CharName}."
                    );

                return ProxyMsgResult.Disconnect;
            }

            if (info.TitleText.Length > MaxAcademyMatchingTitleTextLen)
            {
                Logger.Warn(
                 $"{nameof(HandleAcademyCreateRequest)} title text len > max (abuser detected). Player will be disconnected. CharName = {session.State.CharName}."
                 );

                return ProxyMsgResult.Disconnect;
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleAcademyMatchingUpdateRequest(AgentSession session, Message msg)
        {
            var info = new AcademyMatchingUpdateReqInfo();
            bool parsed = info.TryParse(msg);

            if (!parsed)
            {
                Logger.Warn(
                    $"{nameof(HandleAcademyMatchingUpdateRequest)} malformed msg. Player will be disconnected. CharName = {session.State.CharName}."
                    );

                return ProxyMsgResult.Disconnect;
            }

            if (info.TitleText.Length > MaxAcademyMatchingTitleTextLen)
            {
                Logger.Warn(
                 $"{nameof(HandleAcademyMatchingUpdateRequest)} title text len > max (abuser detected). Player will be disconnected. CharName = {session.State.CharName}."
                 );

                return ProxyMsgResult.Disconnect;
            }

            return ProxyMsgResult.PassThrough;
        }
    }
}
