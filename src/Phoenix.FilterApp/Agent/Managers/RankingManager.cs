using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Linq;
using NLog;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;

namespace Phoenix.FilterApp.Agent.Managers
{
    #region Fortress ranking information storage

    class FortressRankingInfo
    {
        private readonly ConcurrentDictionary<string, int> _records;

        public FortressRankingInfo()
        {
            _records = new();
        }

        public void RegisterKill(string name)
        {
            if (_records.ContainsKey(name))
                ++_records[name];
            else
                _records[name] = 1;
        }


        public Dictionary<string, int> GetTop(int maxRecords)
        {
            IOrderedEnumerable<KeyValuePair<string, int>> sorted =
                _records.OrderByDescending(kvp => kvp.Value);

            //Only take maximum of defined records. The rest wont 
            //be displayed at client, so no need to return more.
            int count = (sorted.Count() > maxRecords) ?
                maxRecords : sorted.Count();

            Dictionary<string, int> sortedDict = sorted.ToDictionary(
                kvp => kvp.Key, kvp => kvp.Value
                );

            return sortedDict.Take(count).ToDictionary(kvp => kvp.Key, kvp => kvp.Value);
        }


        public void Reset() => _records.Clear();
    }

    #endregion

    class RankingManager
    {
        private static readonly ConcurrentDictionary<RegionType, FortressRankingInfo> FortressGuildRankings;
        private static readonly ConcurrentDictionary<RegionType, FortressRankingInfo> FortressPlayerRankings;
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        static RankingManager()
        {
            FortressGuildRankings = new();
            FortressPlayerRankings = new();

            FortressGuildRankings[RegionType.HotanFortress] = new FortressRankingInfo();
            FortressGuildRankings[RegionType.JanganFortress] = new FortressRankingInfo();
            FortressGuildRankings[RegionType.BanditFortress] = new FortressRankingInfo();

            FortressPlayerRankings[RegionType.HotanFortress] = new FortressRankingInfo();
            FortressPlayerRankings[RegionType.JanganFortress] = new FortressRankingInfo();
            FortressPlayerRankings[RegionType.BanditFortress] = new FortressRankingInfo();
        }

        public static FortressRankingInfo GetFortressGuildRankingInfo(RegionType fortType) =>
            FortressGuildRankings[fortType];

        public static FortressRankingInfo GetFortressPlayerRankingInfo(RegionType fortType) =>
            FortressPlayerRankings[fortType];

        public static void RegisterFortressKill(RegionType fortType, int killerGameID)
        {
            if (fortType == RegionType.None)
                return;

            bool gotKillerSess = ServiceManager.TryGetAgentSessionByGameID(
                out AgentSession killerSession, killerGameID
                );

            if (!gotKillerSess)
            {
                Logger.Error("Failed to reigster fortress kill (failed to get killer session by GID).");
                return;
            }

            AgentSessionState state = killerSession.State;

            if (state.HasGuild)
                FortressGuildRankings[fortType].RegisterKill(state.GuildInfo.Name);

            FortressPlayerRankings[fortType].RegisterKill(state.CharName);
        }
    }
}
