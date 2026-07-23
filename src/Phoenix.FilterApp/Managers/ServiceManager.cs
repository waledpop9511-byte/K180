using System;
using System.Collections.Generic;
using System.Linq;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.Data.Config.Download;
using Phoenix.Data.Config.Gateway;
using Phoenix.FilterApp.Agent;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Managers.IngameEvents;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Download;
using Phoenix.FilterApp.Download.Session;
using Phoenix.FilterApp.Gateway;
using Phoenix.FilterApp.Gateway.Session;
using Phoenix.FilterApp.Master.Session;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;
using Phoenix.Network.Proxy.Sessions;
using Phoenix.FilterApp.Master;
using System.Threading;
using System.Runtime.CompilerServices;

namespace Phoenix.FilterApp.Managers
{
    //NOTE: ServerID is quaranteed to be unique.
    static class ServiceManager
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        //Pairs of ServerID from net engine configs and engines themselves.
        private static readonly Dictionary<int, GatewayNetEngine> GatewayProxies;
        private static readonly Dictionary<int, DownloadNetEngine> DownloadProxies;
        private static readonly Dictionary<int, AgentNetEngine> AgentProxies;
        private static readonly List<int> RegisteredProxyRefServerIDs;

        public static MasterNetEngine MasterNetEngine { get; set; }
        public static MasterSession MasterClientSession { get; set; }


        static ServiceManager()
        {
            //ref server id : net engine
            GatewayProxies = new();
            DownloadProxies = new();
            AgentProxies = new();
            RegisteredProxyRefServerIDs = new();
            ShardDevModeStates = new();
            MasterClientSession = null;
        }

        //shard id : dev mode false / true
        public static Dictionary<ushort, bool> ShardDevModeStates { get; private set; }

        public static List<GatewayNetEngine> GetGatewayProxies() =>
            GatewayProxies.Values.ToList();

        public static List<DownloadNetEngine> GetDownloadProxies() =>
            DownloadProxies.Values.ToList();

        public static List<AgentNetEngine> GetAgentProxies() =>
            AgentProxies.Values.ToList();

        public static GatewayNetEngine GetGatewayProxy(int refServerID) =>
            GatewayProxies[refServerID];

        public static DownloadNetEngine GetDownloadProxy(int refServerID) =>
            DownloadProxies[refServerID];

        public static AgentNetEngine GetAgentProxy(int refServerID) =>
            AgentProxies[refServerID];



        public static ICollection<TEngine> GetProxyEngines<TEngine>()
            where TEngine : ProxyNetEngine<ProxyNetSession>
        {
            if (typeof(TEngine) == typeof(GatewayNetEngine))
                return AgentProxies.Values as ICollection<TEngine>;
            else if (typeof(TEngine) == typeof(DownloadNetEngine))
                return DownloadProxies.Values as ICollection<TEngine>;
            else if (typeof(TEngine) == typeof(AgentNetEngine))
                return AgentProxies.Values as ICollection<TEngine>;
            else throw new ArgumentException(
                $"Trying to obtain engine of unknown type. Type = [{typeof(TEngine).FullName}]."
                );
        }


        public static bool TryGetAgentSessionByGameID(out AgentSession result, int gameID)
        {
            result = null;
            List<AgentNetEngine> agents = GetAgentProxies();

            foreach (var agent in agents)
            {
                if (agent.TryGetSessionByGameID(out result, gameID))
                    return true;
            }

            return false;
        }

        public static List<AgentSession> GetAgentSessionsByPartyMatchingID(int matchingID)
        {
            var result = new List<AgentSession>();
            foreach(var session in GetAllAgentSessions())
            {
                if (session.State.PartyMatchingID == matchingID)
                    result.Add(session);
            }
            return result;
        }

        public static bool TryGetAgentSessionByCharID(out AgentSession result, int charID)
        {
            result = null;
            List<AgentNetEngine> agents = GetAgentProxies();

            foreach (var agent in agents)
            {
                if (agent.TryGetSessionByCharID(out result, charID))
                    return true;
            }

            return false;
        }

        public static List<AgentSession> GetAgentSessionsByUnionID(int unionID)
        {
            var result = new List<AgentSession>();
            List<AgentNetEngine> agents = GetAgentProxies();

            foreach (var agent in agents)
                result.AddRange(agent.GetSessionsByUnionID(unionID));

            return result;
        }

        public static List<AgentSession> GetAgentSessionsByRegionIDs(List<short> regionIDs)
        {
            var result = new List<AgentSession>();
            List<AgentNetEngine> agents = GetAgentProxies();

            //Logger.Info("GetAgentSessionsByRegionIDs agent count {0}", agents.Count);

            foreach (var agent in agents)
                result.AddRange(agent.GetSessionsByRegionIDs(regionIDs));

            return result;
        }

        public static bool TryGetAgentSessionByCharname(out AgentSession result, string charname)
        {
            result = null;

            List<AgentNetEngine> agents = GetAgentProxies();

            foreach (var agent in agents)
            {
                if (agent.TryGetSessionByCharName(out result, charname))
                    break;
            }

            return result != null;
        }

        public static bool TryGetAgentSessionByNickname(out AgentSession result, string nickname)
        {
            result = null;

            List<AgentNetEngine> agents = GetAgentProxies();

            foreach (var agent in agents)
            {
                if (agent.TryGetSessionByNickName(out result, nickname))
                    break;
            }

            return result != null;
        }

        public static List<AgentSession> GetAgentsSessionsByPartyID(int partyID)
        {
            var result = new List<AgentSession>();
            List<AgentNetEngine> agents = GetAgentProxies();

            foreach (var agent in agents)
                result.AddRange(agent.GetSessionsByPartyID(partyID));

            return result;
        }

        public static List<AgentSession> GetAgentSessionsInSameAcademy(AgentSession session)
        {
            var result = new List<AgentSession>();

            List<AgentSession> allSessions = GetAllAgentSessions();
            
            lock(session.State.AcademyInfo.Lock)
            {
                foreach(var member in session.State.AcademyInfo.Members)
                {
                    AgentSession memberSession = allSessions.FirstOrDefault(session => session.State.DBID == member.CharID);
                    if (memberSession != null)
                        result.Add(memberSession);

                }
            }

            return result;
        }

        public static List<AgentSession> GetAgentSessionsByHwid(string hwid)
        {
            var result = new List<AgentSession>();
            List<AgentNetEngine> agents = GetAgentProxies();

            foreach (var agent in agents)
                result.AddRange(agent.GetSessionsByHwid(hwid));

            return result;
        }

        public static List<AgentSession> GetAgentSessionsByStallUniqueID(int uniqueId)
        {
            List<AgentSession> sessions = ServiceManager.GetAllAgentSessions();

            List<AgentSession> result = sessions.Where(
                session => session.State.StallInfo.UniqueID == uniqueId
                ).ToList();

            return result;
        }

        public static int BroadcastToAllAgentClients(Message msg)
        {
            int count = 0;
            List<AgentNetEngine> agents = GetAgentProxies();

            foreach (var agent in agents)
                count += agent.BroadcastMessage(msg);

            return count;
        }


        public static List<AgentSession> GetAgentSessionsInRange(short regionID, float posX, float posY, float dist)
        {
            var result = new List<AgentSession>();

            static double GetDistance(double x1, double y1, double x2, double y2) =>
               Math.Sqrt(Math.Pow((x2 - x1), 2) + Math.Pow((y2 - y1), 2));

            ICollection<AgentSession> allSessions = ServiceManager.GetAllAgentSessions();

            foreach (var cur in allSessions)
            {
                float curDist = (float)GetDistance(posX, posY, cur.State.LastPosX, cur.State.LastPosZ);

                //Logger.Info(
                //    $"Sessions in range, region {cur.State.CurRegionID} x {cur.State.LastPosX}, y {cur.State.LastPosY}, z {cur.State.LastPosZ}, src x {posX} y {posY} |  dist = {curDist}");
                
                if (curDist > dist || cur.State.CurRegionID != regionID)
                    continue;

                result.Add(cur);
            }

            return result;
        }

        public static int BroadcastToAllSpawnedAgentClients(Message msg)
        {
            int count = 0;
            List<AgentNetEngine> agents = GetAgentProxies();

            foreach (var agent in agents)
                count += agent.BroadcastToSpawnedPlayers(msg);

            return count;
        }


        public static int BroadcastToAllSpawnedAgentClientsInRegion(Message msg, short regionID)
        {
            int count = 0;

            List<AgentNetEngine> agents = GetAgentProxies();
            foreach (var agent in agents)
                count += agent.BroadcastToSpawnedPlayersInRegion(msg, regionID);

            return count;
        }

        public static List<GatewaySession> GetAllGatewaySessions()
        {
            var result = new List<GatewaySession>();
            List<GatewayNetEngine> gateways = GetGatewayProxies();

            foreach (var gateway in gateways)
                result.AddRange(gateway.SessionManager.GetAllSessions());

            return result;
        }

        public static List<DownloadSession> GetAllDownloadSessions()
        {
            var result = new List<DownloadSession>();
            List<DownloadNetEngine> dlServers = GetDownloadProxies();

            foreach (var server in dlServers)
                result.AddRange(server.SessionManager.GetAllSessions());

            return result;
        }

        public static List<AgentSession> GetAllAgentSessions()
        {
            var result = new List<AgentSession>();
            List<AgentNetEngine> agents = GetAgentProxies();

            foreach (var agent in agents)
                result.AddRange(agent.SessionManager.GetAllSessions());

            return result;
        }

        public static List<ProxyNetSession> GetAllSessions()
        {
            var result = new List<ProxyNetSession>();
            result.AddRange(GetAllGatewaySessions());
            result.AddRange(GetAllDownloadSessions());
            result.AddRange(GetAllAgentSessions());
            return result;
        }

        public static List<int> GetAfkBubbleSessionGameIDs()
        { 
            var result = new List<int>();

            if (!ConfigManager.Misc.EnableAfkBubbles)
                return result;

            MiscConfig config = ConfigManager.Misc;

            var now = DateTime.Now;

            List<AgentSession> afkSessions = GetAllAgentSessions().Where(
                session => 
                ((now - session.State.LastNonAfkActionTime).TotalSeconds) > config.AfkBubbleSecsBeforeAppear).ToList();

            afkSessions.ForEach(session => result.Add(session.State.GameID));
            return result;
        }

        public static bool StartServices()
        {
            GameServerManager.Start();
            SilkPerHourManager.Start();
            AutoChatMsgManager.Start();
            IngameEventManager.Setup();
            IngameEventManager.Start();
            ScheduleManager.Start();
            CacheManager.Initialize();
            CacheManager.StartRefreshThread();
            CacheManager.RefreshDynamicRankings();
            CharNameColorManager.Start();
            TimedJobManager.Start();

            if(!RegisterMasterClientService())
            {
                Logger.Fatal("Failed to register master client service.");
                return false;
            }

            if(!StartMasterClientService())
            {
                Logger.Fatal("Failed to start master client service.");
                return false;
            }

            if (!RegisterProxyServices())
            {
                Logger.Fatal($"Failed to register one or multiple proxy net services.");
                return false;
            }


            if (!StartProxyServices())
            {
                Logger.Fatal($"Failed to start one or multiple proxy net services.");
                return false;
            }

            return true;
        }

        public static void ShutdownServices()
        {
            GetGatewayProxies().ForEach(engine => engine.Shutdown());
            GetDownloadProxies().ForEach(engine => engine.Shutdown());
            GetAgentProxies().ForEach(engine => engine.Shutdown());

            GameServerManager.Shutdown();
            SilkPerHourManager.Shutdown();
            AutoChatMsgManager.Shutdown();
            IngameEventManager.Shutdown();
            CharNameColorManager.Shutdown();
            TimedJobManager.Shutdown();

            ShutdownMasterClientService();

            DbManager.CloseConnections();
        }

        private static bool RegisterProxyServices()
        {
            foreach (GatewayProxyConfig config in ConfigManager.GatewayProxyConfigsList)
            {
                var engine = new GatewayNetEngine(config.Network, config);

                if (RegisteredProxyRefServerIDs.Contains(engine.RefServerID))
                {
                    Logger.Fatal($"Failed to register gateway server (ServerID must be unique).");
                    return false;
                }

                GatewayProxies.Add(config.RefServerID, engine);
            }


            foreach (DownloadProxyConfig config in ConfigManager.DownloadProxyConfigsList)
            {
                var engine = new DownloadNetEngine(config.Network, config);

                if (RegisteredProxyRefServerIDs.Contains(engine.RefServerID))
                {
                    Logger.Fatal($"Failed to register download server (ServerID must be unique).");
                    return false;
                }

                DownloadProxies.Add(config.RefServerID, engine);
            }


            foreach (AgentProxyConfig config in ConfigManager.AgentProxyConfigsList)
            {
                var engine = new AgentNetEngine(config.Network, config);

                if (RegisteredProxyRefServerIDs.Contains(engine.RefServerID))
                {
                    Logger.Fatal($"Failed to register agent server (ServerID must be unique).");
                    return false;
                }

                AgentProxies.Add(config.RefServerID, engine);
            }

            return true;
        }

        private static bool StartProxyServices()
        {
            foreach (GatewayNetEngine engine in GetGatewayProxies())
            {
                ProxyNetConfig config = engine.NetConfig;

                if (!engine.Start())
                {
                    Logger.Fatal(
                        $"Failed to start gateway proxy net engine #{engine.RefServerID} on address [{config.BindAddress}] port [{config.BindPort}].");

                    return false;
                }
            }

            foreach (DownloadNetEngine engine in GetDownloadProxies())
            {
                ProxyNetConfig config = engine.NetConfig;

                if (!engine.Start())
                {
                    Logger.Fatal(
                        $"Failed to start download proxy net engine #{engine.RefServerID} on address [{config.BindAddress}] port [{config.BindPort}].");

                    return false;
                }
            }


            foreach (AgentNetEngine engine in GetAgentProxies())
            {
                ProxyNetConfig config = engine.NetConfig;

                if (!engine.Start())
                {
                    Logger.Fatal(
                        $"Failed to start gateway agent net engine #{engine.RefServerID} on address [{config.BindAddress}] port [{config.BindPort}].");

                    return false;
                }
            }

            return true;
        }

        private static bool RegisterMasterClientService()
        {
            if (!ConfigManager.MasterClientConfig.Enable)
                return true;

            var netEng = new MasterNetEngine(
              ConfigManager.MasterClientNetConfig, ConfigManager.MasterClientConfig
              );

            ServiceManager.MasterNetEngine = netEng;

            return true;
        }

        private static bool StartMasterClientService()
        {
            if (!ConfigManager.MasterClientConfig.Enable)
                return true;

            ServiceManager.ConnectToMasterServer();

            return true;
        }

     

        private static void ShutdownMasterClientService()
        {
            if (!ConfigManager.MasterClientConfig.Enable)
                return;

            MasterNetEngine?.Shutdown();
        }

        public static bool ConnectToMasterServer()
        {
            if (!ConfigManager.MasterClientConfig.Enable)
                return true;

            using var connectOpCompletedMre = new ManualResetEventSlim(initialState: false);

            if (!MasterNetEngine.Start())
                return false;

            MasterSession masterSession = MasterNetEngine.StartConnect(connectOpCompletedMre);

            connectOpCompletedMre.Wait();

            if (!masterSession.IsConnected)
            {
                Logger.Fatal("Failed to establish master server connection.");
                return false;
            }

            Logger.Info("Master server connection established.");

            ServiceManager.MasterClientSession = masterSession;

            Message masterAuthReq = MasterNetMsgBuilder.BuildAuthReqMsg(
                ConfigManager.MasterClientConfig.RefClientID,
                ConfigManager.MasterClientConfig.VersionNr,
                ConfigManager.MasterClientConfig.ModuleName,
                ConfigManager.MasterClientConfig.ApiKey
                );

            ServiceManager.MasterClientSession?.SendMessage(masterAuthReq);
            return true;
        }
    }
}
