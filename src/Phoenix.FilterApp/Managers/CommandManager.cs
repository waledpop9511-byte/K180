using System;
using System.Collections.Generic;
using System.Diagnostics.SymbolStore;
using System.Linq;
using System.Net;
using System.Net.NetworkInformation;
using System.Security.Cryptography;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using NLog;
using Phoenix.FilterApp.Agent;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Download;
using Phoenix.FilterApp.Gateway;
using Phoenix.FilterApp.Gateway.Session;
using Phoenix.Network;
using Phoenix.Network.Profiling;
using Phoenix.Network.Proxy;
using Phoenix.Shared.Extensions;

namespace Phoenix.FilterApp.Managers
{
    class CommandManager
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public static string GetProxyTrafficInfoDumpString()
        {
            var sb = new StringBuilder();

            sb.AppendLine();

            foreach (DownloadNetEngine engine in ServiceManager.GetDownloadProxies())
            {
                sb.AppendLine();
                sb.AppendCommentLine();

                sb.AppendLine($"Begin traffic dump download server id #{engine.RefServerID}");

                sb.AppendLine();

                sb.AppendLine(GetProxyTrafficInfoString(
                    engine.TrafficMonitor,
                    engine.GetMsgProfiler(ProxyEndpoint.Client), engine.GetMsgProfiler(ProxyEndpoint.Remote)
                    ));
            }

            foreach (GatewayNetEngine engine in ServiceManager.GetGatewayProxies())
            {
                sb.AppendLine();
                sb.AppendCommentLine();

                sb.AppendLine($"Begin traffic dump gateway server id #{engine.RefServerID}");

                sb.AppendLine();

                sb.AppendLine(GetProxyTrafficInfoString(
                    engine.TrafficMonitor,
                    engine.GetMsgProfiler(ProxyEndpoint.Client), engine.GetMsgProfiler(ProxyEndpoint.Remote)
                    ));
            }

            foreach (AgentNetEngine engine in ServiceManager.GetAgentProxies())
            {
                sb.AppendLine();
                sb.AppendCommentLine();

                sb.AppendLine($"Begin traffic dump agent server id #{engine.RefServerID}");

                sb.AppendLine();

                sb.AppendLine(GetProxyTrafficInfoString(
                    engine.TrafficMonitor,
                    engine.GetMsgProfiler(ProxyEndpoint.Client), engine.GetMsgProfiler(ProxyEndpoint.Remote)
                    ));
            }

            return sb.ToString();
        }

        public static string GetProxyTopConnCountDumpString()
        {
            const int AdhocTopCount = 50;

            var sb = new StringBuilder();

            NetworkInterface[] interfaces = NetworkInterface.GetAllNetworkInterfaces();
            IPGlobalProperties ipGlobalProps = IPGlobalProperties.GetIPGlobalProperties();



            var allConns = ipGlobalProps.GetActiveTcpConnections();

            Dictionary<string, int> map = allConns.
                DistinctBy(conn => (conn.RemoteEndPoint as IPEndPoint).Address.ToString())
                .ToDictionary
                (
                conn => (conn.RemoteEndPoint as IPEndPoint).Address.ToString(),
                conn => allConns.Count(inner => inner.RemoteEndPoint.Address.ToString() == conn.RemoteEndPoint.Address.ToString())
                )
                .OrderByDescending(kvp => kvp.Value)
                .Take(AdhocTopCount)
                .ToDictionary(kvp => kvp.Key, kvp => kvp.Value);


            foreach(var kvp in map)
            {
                Logger.Info("{0}\t -> {1}", kvp.Key, kvp.Value);
            }

            return sb.ToString();
        }

        public static string GetProxyTopConnPerMinDumpString()
        {
            const int AdhocTopCount = 50;

            var sb = new StringBuilder();
            sb.AppendLine();
            sb.AppendCommentLine();

            sb.AppendLine("Dumping gateway top conns per last min");
            foreach (var gwNet in ServiceManager.GetGatewayProxies())
            {
                Dictionary<string, int> map = gwNet.GetConnIpConnCountPerMinMap()
                    .OrderByDescending(kvp => kvp.Value)
                    .Take(AdhocTopCount)
                    .ToDictionary(kvp => kvp.Key, kvp => kvp.Value);

                foreach (var kvp in map)
                    sb.AppendLine(string.Format("{0}\t -> {1}", kvp.Key, kvp.Value));
            }

            sb.AppendCommentLine();

            sb.AppendLine("Dumping download top conns per last min");
            foreach (var gwNet in ServiceManager.GetDownloadProxies())
            {
                Dictionary<string, int> map = gwNet.GetConnIpConnCountPerMinMap()
                    .OrderByDescending(kvp => kvp.Value)
                    .Take(AdhocTopCount)
                    .ToDictionary(kvp => kvp.Key, kvp => kvp.Value);

                foreach (var kvp in map)
                    sb.AppendLine(string.Format("{0}\t -> {1}", kvp.Key, kvp.Value));
            }

            sb.AppendCommentLine();

            sb.AppendLine("Dumping agent top conns per last min");
            foreach (var gwNet in ServiceManager.GetAgentProxies())
            {
                Dictionary<string, int> map = gwNet.GetConnIpConnCountPerMinMap()
                    .OrderByDescending(kvp => kvp.Value)
                    .Take(AdhocTopCount)
                    .ToDictionary(kvp => kvp.Key, kvp => kvp.Value);

                foreach (var kvp in map)
                    sb.AppendLine(string.Format("{0}\t -> {1}", kvp.Key, kvp.Value));
            }

            sb.AppendCommentLine();
            return sb.ToString();
        }

        public static string GetProxyTopTrafficInfoDumpString()
        {
            const int AdhocTopCount = 50;
            var sb = new StringBuilder();

            sb.AppendLine("Dumping gateway session top traffic");
            List<GatewaySession> gatewaySessions = ServiceManager.GetAllGatewaySessions();
            gatewaySessions = gatewaySessions.
                OrderByDescending(session => session.TrafficMonitor.GetMetric(NetSessionTrafficMetricType.PacketsSentPerSec)).
                OrderByDescending(session => session.TrafficMonitor.GetMetric(NetSessionTrafficMetricType.BytesSentPerSec)).
                Take(AdhocTopCount).ToList();

            foreach (var session in gatewaySessions)
            {
                sb.AppendFormat($"Session #{session.ID}, RemoteAddr [{session.RemoteAddress}]");
                sb.AppendLine();
                sb.AppendFormat("PPS = [{0:N0}], BPS = [{1:N0}]",
                    session.TrafficMonitor.GetMetric(NetSessionTrafficMetricType.PacketsSentPerSec),
                    session.TrafficMonitor.GetMetric(NetSessionTrafficMetricType.BytesSentPerSec)
                    );
                sb.AppendLine();
            }


            sb.AppendLine("Dumping agent session top traffic");
            List<AgentSession> agentSessions = ServiceManager.GetAllAgentSessions();
            agentSessions = agentSessions.
                OrderByDescending(session => session.TrafficMonitor.GetMetric(NetSessionTrafficMetricType.PacketsSentPerSec)).
                OrderByDescending(session => session.TrafficMonitor.GetMetric(NetSessionTrafficMetricType.BytesSentPerSec)).
                Take(AdhocTopCount).ToList();

            foreach (var session in agentSessions)
            {
                sb.AppendFormat($"Session #{session.ID}, CharName [{session.State.CharName}], RemoteAddr [{session.RemoteAddress}]");
                sb.AppendLine();
                sb.AppendFormat("PPS = [{0:N0}], BPS = [{1:N0}]",
                    session.TrafficMonitor.GetMetric(NetSessionTrafficMetricType.PacketsSentPerSec),
                    session.TrafficMonitor.GetMetric(NetSessionTrafficMetricType.BytesSentPerSec)
                    );

                sb.AppendLine();
            }
            

            return sb.ToString();
        }

        public static string GetGlobalSessionCountString()
        {
            int gwSessionCount = 0, dlSessionCount = 0, agSessionCount = 0;

            ServiceManager.GetGatewayProxies().ForEach(
                server => gwSessionCount += server.SessionManager.SessionCount
                );

            ServiceManager.GetDownloadProxies().ForEach(
                server => dlSessionCount += server.SessionManager.SessionCount
                );

            ServiceManager.GetAgentProxies().ForEach(
                server => agSessionCount += server.SessionManager.SessionCount
                );

            return $"Gateway = [{gwSessionCount:N0}] Download = [{dlSessionCount:N0}], Agent = [{agSessionCount:N0}]";
        }


        private static string GetProxyTrafficInfoString(NetTrafficMonitor trafficMonitor,
            MsgTrafficProfiler clientProfiler, MsgTrafficProfiler remoteProfiler)
        {
            var sb = new StringBuilder();


            //General traffic info.
            sb.AppendFormat("Bytes received [{0:N0}] Segments received [{1:N0}]{2}",
                trafficMonitor.BytesReceived, trafficMonitor.SegmentsReceived,
                Environment.NewLine);

            sb.AppendFormat("Bytes sent [{0:N0}] Segments sent [{1:N0}]{2}",
                trafficMonitor.BytesSent, trafficMonitor.SegmentsSent,
                Environment.NewLine);

            sb.AppendLine();

            //Client->Server.
            sb.AppendLine("<<< CLIENT MSG TRAFFIC INFO >>>");

            sb.AppendLine($"Total msgs handled: [{clientProfiler.GetTotalHandledCount():N0}].");
            sb.AppendLine($"Average msg process time (ticks): [{clientProfiler.GetAverageMsgProcessTimeTicks():N0}].");

            sb.AppendLine();

            IEnumerable<MsgTrafficInfo> clientMsgs = clientProfiler.GetAll().
              OrderByDescending(msgInfo => msgInfo.HandledCount).OrderByDescending(
                msgInfo => msgInfo.ElapsedTicks);

            clientMsgs.ToList().ForEach(
                msgInfo => sb.AppendLine(msgInfo.ToString())
                );

            sb.AppendLine();

            /*
            //Server->Client.
            sb.AppendLine("<<< REMOTE MSG TRAFFIC INFO >>>");

            sb.AppendLine($"Total msgs handled: [{remoteProfiler.GetTotalHandledCount():N0}].");
            sb.AppendLine($"Average msg process time (ticks): [{remoteProfiler.GetAverageMsgProcessTimeTicks():N0}].");

            IEnumerable<MsgTrafficInfo> remoteMsgs = remoteProfiler.GetAll().
                OrderByDescending(msgInfo => msgInfo.ElapsedTicks);

            remoteMsgs.ToList().ForEach(
                msgInfo => sb.AppendLine(msgInfo.ToString())
                );

            */

            return sb.ToString();
        }

        public static void ClearConsole()
        {
            Console.Clear();
            Logger.Info(GetCommandListString());
        }

        public static string GetCommandListString()
        {
            var sb = new StringBuilder();
            sb.AppendLine();
            sb.AppendLine(StringBuilderExtensions.CommentLine);
            sb.AppendLine("<<< AVAILABLE COMMAND LIST >>>");
            sb.AppendLine("/commands - prints the list of available commands");
            sb.AppendLine("/traffic - prints network traffic dump");
            sb.AppendLine("/toptraffic  - prints top traffic users");
            sb.AppendLine("/topconns - prints top conns (sys-wide)");
            sb.AppendLine("/topconnmin - prints ips with most conns made per min");
            sb.AppendLine("/clear - clears the console window");
            sb.AppendLine("/refreshdynrank - reloads cache for rankings etc");
            sb.AppendLine("/resetdynrank - resets dynamic rankings");
            sb.AppendLine("/reloadcfg - reload hwid, protection, captcha, cooldowns, chat, teleport restrictions, region restrictions, basic limits, message strings, gui dependent, debug, ext tools, timed item use, misc, chat item link, dev mode config");

            sb.AppendLine("/exit - exits the app");
            sb.AppendLine(StringBuilderExtensions.CommentLine);
            return sb.ToString();
        }

        public static void RunCommandLoop()
        {
            string cmd;
            while ((cmd = Console.ReadLine()) != "/exit")
            {
                try
                {
                    if (cmd == "/commands")
                    {
                        Logger.Info(CommandManager.GetCommandListString());
                        continue;
                    }

                    if (cmd == "/traffic")
                    {
                        Logger.Info(CommandManager.GetProxyTrafficInfoDumpString());
                        continue;
                    }

                    if(cmd == "/toptraffic")
                    {
                        Logger.Info(CommandManager.GetProxyTopTrafficInfoDumpString());
                        continue;
                    }

                    if(cmd == "/topconns")
                    {
                        Logger.Info(CommandManager.GetProxyTopConnCountDumpString());
                        continue;
                    }

                    if(cmd == "/topconnmin")
                    {
                        Logger.Info(CommandManager.GetProxyTopConnPerMinDumpString());
                        continue;
                    }

                    if (cmd == "/clear")
                    {
                        CommandManager.ClearConsole();
                        Logger.Info("Console cleared");
                        continue;
                    }

                    if (cmd == "/startjg")
                    {
                        FortressManager.SetFortressState(RegionType.JanganFortress, true);
                        Logger.Info("Jangan fortress inner state - start");
                        continue;
                    }

                    if (cmd == "/stopjg")
                    {
                        FortressManager.SetFortressState(RegionType.JanganFortress, false);
                        Logger.Info("Jangan fortress inner state - stop");
                        continue;
                    }

                    if (cmd == "/startht")
                    {
                        FortressManager.SetFortressState(RegionType.HotanFortress, true);
                        Logger.Info("Hotan fortress inner state - start");
                        continue;
                    }


                    if (cmd == "/stopht")
                    {
                        FortressManager.SetFortressState(RegionType.HotanFortress, false);
                        Logger.Info("Jangan fortress inner state - stop");
                        continue;
                    }

                    if (cmd == "/refreshdynrank")
                    {
                        CacheManager.RefreshDynamicRankings();
                        Logger.Info("Dynamic ranking -> refresh complete");
                        continue;
                    }

                    if (cmd == "/resetdynrank")
                    {
                        CacheManager.ResetDynamicRankings();
                        Logger.Info("Dynamic ranking -> reset complete");
                        continue;
                    }

                    if (cmd == "/reloadcfg")
                    {
                        ConfigManager.ReloadConfigs();
                        Logger.Info("Configs reloaded");
                        continue;
                    }
                }
                catch(Exception ex)
                {
                    Logger.Warn(ex, $"Exception occoured while executing command, cmd = {cmd}");
                }

                Logger.Error("Unknown command.");
            }

            //Exit
            ServiceManager.ShutdownServices();
            Logger.Info("All proxy services were shut down.");
            Environment.Exit(0);
        }
    }
}
