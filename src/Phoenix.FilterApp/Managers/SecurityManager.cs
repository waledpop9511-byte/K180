using System.Collections.Generic;
using System.Linq;
using System.Net.NetworkInformation;
using System.Security.Cryptography;
using System.Text;
using NLog;
using Phoenix.FilterApp.Agent.Session;

namespace Phoenix.FilterApp.Managers
{
    public class SecurityManager
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private static readonly char[] ForbiddenGuildIntroMsgSymbols = new char[] { '\'', '\"', ';' };

        public static bool IsSqlInjectionString(in string str) =>
            str.Any(symbol => ForbiddenGuildIntroMsgSymbols.Contains(symbol));

        public static int GetTotalPlayersByHwid(string hwid)
        {
            List<AgentSession> sessions = ServiceManager.GetAllAgentSessions();

            int count = sessions.Count(
                session => session.State.Hwid == hwid && session.State.IsSpawned
                );

            //Logger.Info($"{nameof(GetTotalPlayersByHwid)} - session count [{count}].");
            return count;
        }


        public static int GetTotalPlayersOnJobByHwid(string hwid)
        {
            List<AgentSession> sessions = ServiceManager.GetAllAgentSessions();

            int count = sessions.Count(
                session => session.State.Hwid == hwid && session.State.CharDataRecord.IsOnJob
                );

            //Logger.Info($"{nameof(GetTotalPlayersOnJobByHwid)} - session count [{count}].");
            return count;
        }

        public static int GetTotalPlayersOnRegionsByHwid(string hwid, List<short> regionIDs)
        {
            List<AgentSession> sessions = ServiceManager.GetAgentSessionsByRegionIDs(
                regionIDs
                );

            int count = sessions.Count(session => session.State.Hwid == hwid);


            //Logger.Info("(GetTotalPlayersOnRegionsByHwid, sessions count {0} matching {1}", sessions.Count, count);

            //Logger.Info($"{nameof(GetTotalPlayersOnRegionsByHwid)} - session count on regions [{count}].");

            return count;
        }


        public static List<AgentSession> GetAgentSessionsByHwid(string hwid) =>
            ServiceManager.GetAllAgentSessions().Where(session => session.State.Hwid == hwid).ToList();

        public static int GetTotalConnsFromRemoteAddress(string address)
        {
            int result = 0;

            IPGlobalProperties ipGlobalProps = IPGlobalProperties.GetIPGlobalProperties();
            TcpConnectionInformation[] tcpConns = ipGlobalProps.GetActiveTcpConnections();
            foreach (TcpConnectionInformation connInfo in tcpConns)
            {
                if (connInfo.State == TcpState.Established)
                {
                    if (connInfo.RemoteEndPoint.Address.ToString() == address)
                        ++result;
                }
            }

            return result;
        }

        //https://www.godo.dev/tutorials/csharp-md5/
        public static string GetHashStringMD5(string text)
        {
            MD5CryptoServiceProvider md5 = new();

            //compute hash from the bytes of text  
            md5.ComputeHash(ASCIIEncoding.ASCII.GetBytes(text));

            //get hash result after compute it  
            byte[] result = md5.Hash;

            StringBuilder strBuilder = new();
            for (int i = 0; i < result.Length; i++)
            {
                //change it into 2 hexadecimal digits  
                //for each byte  
                strBuilder.Append(result[i].ToString("x2"));
            }

            return strBuilder.ToString();
        }
    }
}