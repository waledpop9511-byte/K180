using System.Collections.Concurrent;
using NLog;
using Phoenix.Data.Config.GUI;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Proxy;
using Phoenix.Network.Proxy.Sessions;

namespace Phoenix.FilterApp.Agent.Managers
{
    class FortressManager
    {
        private static readonly Logger Logger;
        private static readonly ConcurrentDictionary<RegionType, bool> FortressRunningStates;

        static FortressManager()
        {
            Logger = LogManager.GetCurrentClassLogger();
            FortressRunningStates = new();
        }

        public static void SetFortressState(RegionType fortType, bool running)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;
            if (!guiCfg.EnableFortressKillRankings)
                return;

            bool wasRunning = IsFortressRunning(fortType);

            if (wasRunning && running == false)
            {
                RankingManager.GetFortressGuildRankingInfo(fortType).Reset();
                RankingManager.GetFortressPlayerRankingInfo(fortType).Reset();

                Logger.Trace($"Fortress {fortType} has ended. Rankings were reset.");

                FilterClientMsgBuilder.BroadcastFortressRankFormVisibility(fortType, false);
            }

            if (!wasRunning && running == true)
            {
                FilterClientMsgBuilder.BroadcastFortressRankFormVisibility(fortType, true);

                Logger.Info($"Fortress {fortType} has started.");
            }

            FortressRunningStates[fortType] = running;
        }

        public static bool IsFortressRunning(RegionType fortType) =>
            (FortressRunningStates.ContainsKey(fortType)) ? FortressRunningStates[fortType] : false;

        public static ProxyMsgResult HandleFortIntroductionMsgUpdateRequest(
            ProxyNetSession session, string msg
            )
        {
            //Protect against SQL injection attempts.
            if (SecurityManager.IsSqlInjectionString(msg))
            {
                Logger.Warn(
                    $"Player attempt to exploit fortress owner guild introduction msg sql injection exploit blocked. Player IP [{session.RemoteAddress}]."
                    );

                //TODO: Ban account probably or perform configured action.
                return ProxyMsgResult.Disconnect;
            }

            return ProxyMsgResult.PassThrough;
        }
    }
}
