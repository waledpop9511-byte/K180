using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Diagnostics;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config.Agent;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session.Academy;
using Phoenix.FilterApp.Agent.Session.Guild;
using Phoenix.FilterApp.Agent.Session.Party;
using Phoenix.FilterApp.Agent.Session.Stall;
using Phoenix.FilterApp.Database.ShardDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Sessions;

namespace Phoenix.FilterApp.Agent.Session
{
    //27.01.2023
    public class AgentItemLinkItemInfo
    {
        public string ItemName;
        public byte SlotIndex;
        public bool IsAvatar;
    }

    //27.01.2023
    public class AgentItemLinkInfo
    {
        public bool HasInfo;
        //Only for private msg
        public string ReceiverName;
        public string MessageText;
        public List<AgentItemLinkItemInfo> Items;

        public AgentItemLinkInfo()
        {
            this.Items = new();
        }

        public void Reset()
        {
            this.HasInfo = false;
            this.Items.Clear();
        }
    }

    public class AgentItemLinkState
    {
        public byte ChatType { get; set; }
        public byte ChatIndex { get; set; }
        public byte ItemNameBeginPos { get; set; }
        public byte ItemNameEndPos { get; set; }
        public byte ItemSlotIndex { get; set; }
        public bool IsAvatar { get; set; }

        public string ItemName { get; set; }

        public AgentItemLinkState()
        {
            Reset();
        }

        public void Reset()
        {
            ChatType = 0;
            ChatIndex = 0;
            ItemNameBeginPos = 0;
            ItemNameEndPos = 0;
            ItemSlotIndex = 0;
            IsAvatar = false;
            ItemName = string.Empty;
        }
    }

    public class AgentSessionState : INetSessionState
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public DateTime LastBattleTime;
        public DateTime LastNonAfkActionTime;
        public DateTime FirstSpawnTime;


        public string CharName;
        public bool IsFirstSpawn;
        public bool IsSpawned;

        //Assigned on login (if successful).
        public int DBID;
        public int GameID;
        public short CurRegionID;
        public short LastTeleportReqRegionID;

        public float LastPosX;
        public float LastPosY;
        public float LastPosZ;

        public bool HasGuild { get; set; }

        public readonly CharDataDbRecord CharDataRecord;
        public GuildInfo GuildInfo { get; set; }
        public UnionInfo UnionInfo { get; set; }

        public PartyInfo PartyInfo { get; set; }

        public AcademyInfo AcademyInfo { get; set; }

        public string Hwid { get; set; }
        public bool IsHwidVerified { get; set; }
        public bool IsUsingExternalTool { get; set; }

        public bool BlockNormalChat { get; set; }
        public bool BlockGlobalChat { get; set; }
        public DateTime BlockChatEndTime { get; set; }

        public uint FellowPetGameID { get; set; }

        //The time when last "init" skill for skill chain block was used.
        public ConcurrentDictionary<int, DateTime> LastSkillChainInitSkillUsageTimes { get; set; }
        public int LastSkillChainSkillRefID { get; set; }

        //08.01.2023 update
        public bool IsInParty => this.PartyInfo.ID != -1;

        public bool IsChinese => RefDataManager.IsChinaRaceRefObjID(CharDataRecord.RefObjID);
        public bool IsEuropean => RefDataManager.IsEuroRaceRefObjID(CharDataRecord.RefObjID);



        //17.10.2021 global chat item link update
        public AgentItemLinkState ChatItemLink;

        //GameID of COS that player is currently riding.
        public int RideCosGameID { get; set; }

        //public ConcurrentDictionary<int, DateTime> RefTeleportUsageTimes;

        public DateTime LastRestrictedTeleportUseTime { get; set; }

        public int LastGlobalChatRefItemID { get; set; }

        public int PartyMatchingID { get; set; }

        public bool IsAfkBubblesShown { get; private set; }


        //27.01.2023
        public AgentItemLinkInfo ChatItemLinkInfo;
        public StallInfo StallInfo;

        //24.03.20223
        public bool IsAccountLocked;

        public AgentSessionState()
        {
            CharDataRecord = new CharDataDbRecord();
            GuildInfo = new GuildInfo();
            UnionInfo = new UnionInfo();
            PartyInfo = new PartyInfo();
            AcademyInfo = new AcademyInfo();

            LastBattleTime = DateTime.MinValue;
            LastNonAfkActionTime = DateTime.MinValue;
            FirstSpawnTime = DateTime.MinValue;

            CharName = string.Empty;
            IsFirstSpawn = true;
            GameID = 0;
            DBID = 0;
            CurRegionID = 0;
            LastTeleportReqRegionID = 0;
            LastPosX = 0;
            LastPosY = 0;
            LastPosZ = 0;
            HasGuild = false;
            Hwid = string.Empty;
            IsHwidVerified = false;
            IsUsingExternalTool = false;
            BlockNormalChat = false;
            BlockGlobalChat = false;
            BlockChatEndTime = DateTime.MinValue;
            FellowPetGameID = 0;
            LastSkillChainInitSkillUsageTimes = new();
            LastSkillChainSkillRefID = 0;
            RideCosGameID = 0;

            ChatItemLink = new AgentItemLinkState();
            LastRestrictedTeleportUseTime = DateTime.MinValue;
            LastGlobalChatRefItemID = -1;
            PartyMatchingID = -1;

            this.ChatItemLinkInfo = new AgentItemLinkInfo();
            this.StallInfo = new StallInfo();

            //If the account lock system is enabled, by default, lock account.
            if (ConfigManager.Misc.EnableAccountLockSys)
            {
                this.IsAccountLocked = true;
            }

            //this.RefTeleportUsageTimes = new ConcurrentDictionary<int, DateTime>();
        }

        public bool TryRefreshCharDataRecord(bool useDbRegion)
        {
            var watch = new Stopwatch();
            watch.Start();

            bool success = DbManager.FilterDB.TryUpdateCharDataRecord(CharDataRecord, DBID);
            if (!success)
            {
                Logger.Warn($"Failed to fetch char data record. Char DBID [{DBID}]");
                return false;
            }

            if (useDbRegion)
                CurRegionID = CharDataRecord.CurRegionID;

            return true;
        }

        public void UpdateAfkState(bool isAfk)
        {
            if(!isAfk && this.IsAfkBubblesShown)
            {
                var msg = FilterClientMsgBuilder.BuildAfkPlayersListUpdateMsg(this.GameID, AfkPlayerListUpdateType.Remove);
                ServiceManager.BroadcastToAllSpawnedAgentClientsInRegion(msg, this.CurRegionID);
                this.IsAfkBubblesShown = false;
                Logger.Info("Update AFK state -> no");
            }
            
            if(isAfk && !this.IsAfkBubblesShown)
            {
                var msg = FilterClientMsgBuilder.BuildAfkPlayersListUpdateMsg(this.GameID, AfkPlayerListUpdateType.Add);
                ServiceManager.BroadcastToAllSpawnedAgentClientsInRegion(msg, this.CurRegionID);
                this.IsAfkBubblesShown = true;
                Logger.Info("Update AFK state -> yes");
            }
        }

        public bool IsAfkForBubbles
        {
            get
            {
                MiscConfig config = ConfigManager.Misc;
                var now = DateTime.Now;
                TimeSpan elapsed = now - this.LastNonAfkActionTime;

                return elapsed.TotalSeconds >= config.AfkBubbleSecsBeforeAppear;
            }
        }
    }
}
