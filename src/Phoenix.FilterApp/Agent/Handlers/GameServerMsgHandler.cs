using System.Collections.Generic;
using System.Linq;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config.GUI;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    class UniqueDamagePlayerInfo
    {
        public readonly int GameID;
        public readonly int Damage;
        public readonly string CharName;

        public UniqueDamagePlayerInfo(int gameID, int damage, string charname)
        {
            GameID = gameID;
            Damage = damage;
            CharName = charname;
        }
    }

    class UniqueDamageInfo
    {
        public readonly string Name;
        public readonly int RefObjID;
        public readonly short RegionID;

        private readonly Dictionary<int, UniqueDamagePlayerInfo> _damageInfos;

        public UniqueDamageInfo(string name, int refObjID, short regionID)
        {
            Name = name;
            RefObjID = refObjID;
            RegionID = regionID;
            _damageInfos = new();
        }

        public void AddRecord(int gid, UniqueDamagePlayerInfo playerInfo) => _damageInfos[gid] = playerInfo;

        // public Dictionary<int, int> GetRecords() => _damageInfos;


        public Dictionary<int, UniqueDamagePlayerInfo> GetSorted(int maxRecords)
        {
            IOrderedEnumerable<KeyValuePair<int, UniqueDamagePlayerInfo>> sorted =
                _damageInfos.OrderByDescending(kvp => kvp.Value.Damage);

            //Only take maximum of defined records. The rest wont 
            //be displayed at client, so no need to return more.
            int count = (sorted.Count() > maxRecords) ?
                maxRecords : sorted.Count();

            Dictionary<int, UniqueDamagePlayerInfo> sortedDict = sorted.ToDictionary(
                kvp => kvp.Key, kvp => kvp.Value
                );

            return sortedDict.Take(count).ToDictionary(kvp => kvp.Key, kvp => kvp.Value);
        }
    }

    class GameServerMsgHandler : AgentNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public GameServerMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
            engine.MsgHandlerManager.SetHandler(
                this,
                FilterGsMsgID.Client.FilterGsReq,
                FilterGsMsgID.Remote.FilterGsResp);
        }

        public override ProxyMsgResult Execute(ProxyEndpoint source, AgentSession session, Message msg)
        {
            if (source == ProxyEndpoint.Client)
            {
                Logger.Warn($"Someone trying to send filter framework msg. Remote address [{session.RemoteAddress}].");
                return ProxyMsgResult.Disconnect;
            }

            if (msg.ID == FilterGsMsgID.Remote.FilterGsResp)
            {
                msg.Read(out FilterGsAckMsgType type);

                switch (type)
                {
                    case FilterGsAckMsgType.CurrentRegion:
                        return HandleCurrentRegionInfo(session, msg);
                    case FilterGsAckMsgType.UniqueDamageInfo:
                        return HandleUniqueMonsterDamageInfo(session, msg);
                    case FilterGsAckMsgType.ReportPlayerKill:
                        return HandlePlayerKillReport(session, msg);
                    case FilterGsAckMsgType.RelayMsg:
                        return HandleRelayMsg(session, msg);
                    case FilterGsAckMsgType.TopNoticeMsg:
                        FilterClientMsgBuilder.SendTopMsg(session, msg.ReadStringASCII(), AutoTopMsgType.GameMaster);
                        break;
                    case FilterGsAckMsgType.TopWarningMsg:
                        FilterClientMsgBuilder.SendTopMsg(session, msg.ReadStringASCII(), AutoTopMsgType.Warning);
                        break;
                    case FilterGsAckMsgType.TopQuestMsg:
                        FilterClientMsgBuilder.SendTopMsg(session, msg.ReadStringASCII(), AutoTopMsgType.Quest);
                        break;
                    case FilterGsAckMsgType.RightMsg:
                        FilterClientMsgBuilder.SendSysMsg(session, msg.ReadStringASCII(), msg.Read<uint>(), msg.Read<int>());
                        break;
                }
            }

            return ProxyMsgResult.Block;
        }


        private ProxyMsgResult HandleRelayMsg(AgentSession session, Message msg)
        {
            msg.Read(out bool isEncrypted);
            msg.Read(out ushort opcode);

            byte[] data = new byte[msg.RemainRead];
            msg.Read<byte>(data);


            //TODO: Maybe, add relay msg type switch.
            var newMsg = new Message(opcode, isEncrypted);
            newMsg.Write<byte>(data);

            session.SendMessage(ProxyEndpoint.Remote, newMsg);

            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleCurrentRegionInfo(AgentSession session, Message msg)
        {
            //short
            msg.Read(out session.State.CurRegionID); //ushort
            msg.Read(out session.State.LastPosX); //float 
            msg.Read(out session.State.LastPosY); //float
            msg.Read(out session.State.LastPosZ); //float

            session.State.LastPosX /= 10;
            session.State.LastPosY /= 10;
            session.State.LastPosZ /= 10;

            //16.11.2021 update - more correct checks.
            ProxyMsgResult res = SpawnManager.PerformOnCharSpawnActions(Engine, session, session.State.IsFirstSpawn);

            if (res != ProxyMsgResult.PassThrough)
                return res;

            //Logger.Info("Obtained region from gs: {0}", session.State.CurRegionID);
            return ProxyMsgResult.Block;
        }


        private ProxyMsgResult HandleUniqueMonsterDamageInfo(AgentSession session, Message msg)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;

            if (!guiCfg.EnableUniqueDamage)
                return ProxyMsgResult.Block;

            string uniqueName = msg.ReadStringUnicode();
            msg.Read(out short regionID);
            msg.Read(out int recordCount);

            var info = new UniqueDamageInfo(uniqueName, -1, regionID);

            for (int i = 0; i < recordCount; i++)
            {
                msg.Read(out int gid);
                msg.Read(out int dmg);

                string charname = "[Dummy]";

                if (ServiceManager.TryGetAgentSessionByGameID(out AgentSession playerSession, gid))
                    charname = playerSession.State.CharName;

                info.AddRecord(gid, new UniqueDamagePlayerInfo(gid, dmg, charname));
            }

            GameServerManager.HandleUniqueDamageInfo(info);

            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandlePlayerKillReport(AgentSession session, Message msg)
        {
            short regionID = msg.Read<short>();
            int killerGameID = msg.Read<int>();

            RegionType regionType = RegionType.None;

            if (RefDataManager.IsRegionOfType(RegionType.JanganFortress, regionID))
                regionType = RegionType.JanganFortress;
            else if (RefDataManager.IsRegionOfType(RegionType.BanditFortress, regionID))
                regionType = RegionType.BanditFortress;
            else if (RefDataManager.IsRegionOfType(RegionType.HotanFortress, regionID))
                regionType = RegionType.HotanFortress;


            switch (regionType)
            {
                case RegionType.JanganFortress:
                case RegionType.BanditFortress:
                case RegionType.HotanFortress:
                    if (FortressManager.IsFortressRunning(regionType))
                        RankingManager.RegisterFortressKill(regionType, killerGameID);
                    break;
                default:
                    Logger.Warn($"Unknown player kill report region type (regionID = {regionID})");
                    break;
            }

            //Unknown region type, nothing to broadcast.
            if (regionType == RegionType.None)
                return ProxyMsgResult.Block;

            //The FW is not running, nothing to broadcast.
            if (!FortressManager.IsFortressRunning(regionType))
                return ProxyMsgResult.Block;

            //TODO: Only send if fw running !.
            FilterClientMsgBuilder.BroadcastFortressKillRankInfo(regionType);
            return ProxyMsgResult.Block;
        }
    }
}
