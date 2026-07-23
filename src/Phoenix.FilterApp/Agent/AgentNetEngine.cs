using System;
using System.Collections.Generic;
using System.Linq;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.FilterApp.Agent.Handlers;
using Phoenix.FilterApp.Agent.Managers.IngameEvents;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent
{
    public class AgentNetEngine : ProxyNetEngine<AgentSession>
    {
        private static readonly Logger Logger =
            LogManager.GetCurrentClassLogger();

        public readonly AgentProxyConfig Config;

        public AgentNetEngine(ProxyNetConfig netConfig, AgentProxyConfig config) :
            base(config.RefServerID, netConfig)
        {
            Config = config;

            //Disconnect is 'soft', done by filter logic. 
            this.OnSessionDisconnected += AgentNetEngine_OnSessionDisconnected;
            //This one is more 'brutal'. Done by net engine.
            this.SessionManager.SessionDestroyed += SessionManager_OnSessionDestroyed;
        }

        private void SessionManager_OnSessionDestroyed(AgentSession session)
        {
            DbManager.FilterDB.UpdatePlayerOnlineState(
                session.State.DBID, session.State.CharName, isOnline: false
                );
        }

        protected override void SetupMsgHandlers()
        {
            new ExchangeMsgHandler(this);
            new StallMsgHandler(this);
            new GuildMsgHandler(this);
            new LogoutMsgHandler(this);
            new MovementMsgHandler(this);
            new FortressMsgHandler(this);
            new SkillMsgHandler(this);
            new ChatMsgHandler(this);
            new ItemMsgHandler(this);
            new CharSelectionMsgHandler(this);
            new CommunityMsgHandler(this);
            new MiscMsgHandler(this);
            new AcademyMsgHandler(this);
            new AlchemyMsgHandler(this);
            new MagicOptionMsgHandler(this);
            new CosMsgHandler(this);
            new PartyMsgHandler(this);
            new FlagWorldMsgHandler(this);
            new BattleArenaMsgHandler(this);
            new AgentFilterMsgHandler(this);
            new EntityMsgHandler(this);
            new GameServerMsgHandler(this);
            //new PremiumMsgHandler(this);

            MsgHandlerManager.SetDefaultHandler(new ProxyDefaultMsgHandler<AgentSession>(this));

            Logger.Trace("Agent proxy message handlers are set.");
        }

        public bool TryGetSessionByGameID(out AgentSession session, int gameID)
        {
            session = null;

            ICollection<AgentSession> allSessions = SessionManager.GetAllSessions();
            session = allSessions.FirstOrDefault(item => item.State.GameID == gameID);

            return (session != null);
        }

        public bool TryGetSessionByCharID(out AgentSession session, int charID)
        {
            session = null;

            ICollection<AgentSession> allSessions = SessionManager.GetAllSessions();
            session = allSessions.FirstOrDefault(item => item.State.DBID == charID);

            return (session != null);
        }

        public ICollection<AgentSession> GetSessionsByRegionID(short regionID)
        {
            ICollection<AgentSession> allSessions = SessionManager.GetAllSessions();
            return allSessions.Where(session => session.State.CurRegionID == regionID).ToList();
        }

        public ICollection<AgentSession> GetSessionsByRegionIDs(List<short> regionIDs)
        {
            ICollection<AgentSession> allSessions = SessionManager.GetAllSessions();
            ICollection<AgentSession> result = new List<AgentSession>();

            foreach (var session in allSessions)
            {
                foreach (var regionID in regionIDs)
                {
                    if (session.State.CurRegionID == regionID)
                        result.Add(session);
                }
            }

            return result;
        }

        public ICollection<AgentSession> GetSessionsByUnionID(int unionID)
        {
            ICollection<AgentSession> allSessions = SessionManager.GetAllSessions();
            return allSessions.Where(session => session.State.UnionInfo.ID == unionID).ToList();
        }

        public bool TryGetSessionByCharName(out AgentSession result, string charname)
        {
            ICollection<AgentSession> allSessions = SessionManager.GetAllSessions();
            result = allSessions.FirstOrDefault(session => session.State.CharName == charname);
            return result != null;
        }

        //TODO
        public bool TryGetSessionByNickName(out AgentSession result, string nickname)
        {
            ICollection<AgentSession> allSessions = SessionManager.GetAllSessions();
            result = allSessions.FirstOrDefault(session => session.State.CharDataRecord.NickName == nickname);
            return result != null;
        }

        public List<AgentSession> GetSessionsByPartyID(int partyID)
        {
            var result = new List<AgentSession>();
            ICollection<AgentSession> allSessions = SessionManager.GetAllSessions();
            result = allSessions.Where(session => session.State.PartyInfo.ID == partyID).ToList();
            return result;
        }


        public List<AgentSession> GetSessionsByHwid(string hwid)
        {
            var result = new List<AgentSession>();
            ICollection<AgentSession> allSessions = SessionManager.GetAllSessions();
            result = allSessions.Where(session => session.State.Hwid == hwid).ToList();
            return result;
        }


        public int BroadcastToSpawnedPlayers(Message msg)
        {
            int successCount = 0;

            try
            {
                List<AgentSession> sessions = SessionManager.GetAllSessions().
                  Where(session => session.State.IsSpawned).
                  ToList();

                foreach (AgentSession session in sessions)
                {
                    session.SendMessage(ProxyEndpoint.Client, msg);
                    ++successCount;
                }
            }
            catch (Exception ex)
            {
                Logger.Warn(ex, $"Exception occoured while broadcasting msg to spawned players.");
            }
            return successCount;
        }

        public int BroadcastToSpawnedPlayersInRegion(Message msg, short regionID)
        {
            int successCount = 0;

            try
            {
                List<AgentSession> sessions = SessionManager.GetAllSessions().
                  Where(session => session.State.IsSpawned && session.State.CurRegionID == regionID).
                  ToList();

                foreach (AgentSession session in sessions)
                {
                    session.SendMessage(ProxyEndpoint.Client, msg);
                    ++successCount;
                }
            }
            catch (Exception ex)
            {
                Logger.Warn(ex, $"Exception occoured while broadcasting msg to spawned players.");
            }
            return successCount;
        }

        private void AgentNetEngine_OnSessionDisconnected(AgentSession session)
        {
            DebugConfig debugCfg = ConfigManager.Debug;

            IngameEventManager.HandleSessionDisconnected(session);

            if (debugCfg.LogLastPacketsBeforeDisconnect)
            {
                DbManager.FilterDB.DebugLogLastMsgs(session, session.State.DBID);

                /* Outdated, raw dump to console.
                if(session.LastMsgFromClient != null)
                {
                    Logger.Warn($"Last msg received from client, ID = {session.LastMsgFromClient.ID}");
                    Logger.Warn(session.LastMsgFromClient.GetBytes().GetHexDump());
                }

                if(session.LastMsgFromRemote != null)
                {
                    Logger.Warn($"Last msg received from remote, ID = {session.LastMsgFromRemote.ID}");
                    Logger.Warn(session.LastMsgFromRemote.GetBytes().GetHexDump());
                }*/
            }

            //await DbManager.FilterDB.UpdatePlayerOnlineStateAsync(session.State.DBID, session.State.CharName, isOnline: false);
        }
    }
}
