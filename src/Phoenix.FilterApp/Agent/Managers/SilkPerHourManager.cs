using System;
using System.Collections.Generic;
using System.Linq;
using System.Threading;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.FilterApp.Agent.Handlers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Managers
{
    public static class SilkPerHourManager
    {
        private const int MinsInHour = 60;

        private static readonly CancellationTokenSource CancellationTokenSrc;
        private static readonly Logger Logger;

        private static Task UpdateTask;

        static SilkPerHourManager()
        {
            UpdateTask = null;
            CancellationTokenSrc = new CancellationTokenSource();
            Logger = LogManager.GetCurrentClassLogger();
        }

        public static void Start()
        {
            SilkPerHourConfig cfg = ConfigManager.SilkPerHour;
            if (!cfg.Enabled)
                return;

            using var startupMRE = new ManualResetEventSlim(initialState: false);

            UpdateTask = Task.Factory.StartNew(
                () => SilkPerHourManager.UpdateWorker(startupMRE),
                CancellationTokenSrc.Token, TaskCreationOptions.LongRunning, TaskScheduler.Default
                );

            //Wait for the update task to actually start.
            startupMRE.Wait();
        }

        public static void Shutdown()
        {
            SilkPerHourConfig cfg = ConfigManager.SilkPerHour;
            if (!cfg.Enabled)
                return;

            CancellationTokenSrc?.Cancel();
        }

        //Gets the map of hwid : List<AgentSession> that we *could* deliver silk to.
        private static bool TryGetHwidSessionMapForUpdate(out Dictionary<string, List<AgentSession>> res)
        {
            res = new Dictionary<string, List<AgentSession>>();
            SilkPerHourConfig cfg = ConfigManager.SilkPerHour;

            try
            {
                List<AgentSession> sessions = ServiceManager.GetAllAgentSessions();

                foreach (var session in sessions)
                {
                    //Sessions with same hwid as current.
                    List<AgentSession> hwidSessions = SecurityManager.GetAgentSessionsByHwid(
                        session.State.Hwid
                        );

                    //Save some cpu cycles...
                    if (res.ContainsKey(session.State.Hwid))
                        continue;

                    //Sessions that match the level requirement, from "oldest" spawn time to "newest".
                    hwidSessions = hwidSessions.Where(
                        sess => sess.State.IsSpawned &&
                        sess.State.CharDataRecord.CurLevel >= cfg.PlayerLevelReq
                        ).ToList().OrderBy(sess => sess.State.FirstSpawnTime).ToList();

                    //We will only give silk to sessions that logged in last, so remove the "oldest" logged in sessions.
                    int toRemove = (hwidSessions.Count - cfg.HwidLimit);

                    if (toRemove > 0)
                        hwidSessions.RemoveRange(0, toRemove);

                    res[session.State.Hwid] = hwidSessions;
                }
            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured on {nameof(TryGetHwidSessionMapForUpdate)}.");
                return false;
            }

            return true;
        }

        private static bool TryUpdateSilkInfo(List<AgentSession> sessions)
        {
            SilkPerHourConfig cfg = ConfigManager.SilkPerHour;
            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            //hwid : list of sessions, fully ready to deliver silk in case the playtime is ok.
            foreach (var session in sessions)
            {
                try
                {
                    int curPlayTimeMins = DbManager.FilterDB.SilkPerHourGetPlayTimeMinutes(
                        session.State.DBID
                    );

                    if ((curPlayTimeMins + cfg.UpdateIntervalMins) >= MinsInHour)
                    {
                        //Give silk to the player.
                        DbManager.FilterDB.SilkPerHourAddSilk(
                            session.State.DBID, cfg.SilkOwnPerHour, cfg.SilkGiftPerHour, cfg.SilkPointPerHour
                        );

                        //Send the notification msg, does not have to be instant.
                        var noticeMsg = new Message(AgentMsgID.Remote.ChatUpdate);
                        noticeMsg.Write(ChatType.Notice);
                        noticeMsg.WriteStringASCII(msgCfg.YouHaveGainedYourHourlySilkReward);
                        session.SendMessage(ProxyEndpoint.Client, noticeMsg);

                        //Reset the playtime so it starts from 0 minutes again.
                        DbManager.FilterDB.SilkPerHourResetPlayTime(session.State.DBID);
                    }
                    else
                    {
                        DbManager.FilterDB.SilkPerHourUpdatePlayTime(session.State.DBID, cfg.UpdateIntervalMins);
                    }
                }
                catch (Exception ex)
                {
                    //Logger.Error(ex, $"Exception occoured in {nameof(TryUpdateSilkInfoAsync)}.");
                    return false;
                }
            }

            return true;
        }

        private static void UpdateWorker(ManualResetEventSlim startupMre)
        {
            //Notify caller that the task has started.
            startupMre.Set();

            SilkPerHourConfig cfg = ConfigManager.SilkPerHour;

            while (!CancellationTokenSrc.IsCancellationRequested)
            {
                //Calculate ms (minutes * 60 seconds * 1000 milliseconds).
 
                Thread.Sleep(cfg.UpdateIntervalMins * 60 * 1000);
                //Logger.Trace("The silk per hour delivery worker task is ticking...");

                //Get the map of hwid : list of sessions to update silk info.
                bool gotSessionMap = TryGetHwidSessionMapForUpdate(
                    out Dictionary<string, List<AgentSession>> hwidSessionMap
                    );

                if (!gotSessionMap)
                {
                    Logger.Info("Silk per hour failed to get hwid session map for silk info update.");
                    continue;
                }

                //Now try to do the actual silk info update.
                //hwid : List<AgentSession>
                foreach (var kvp in hwidSessionMap)
                {
                    bool isUpdated = TryUpdateSilkInfo(kvp.Value);

                    if (!isUpdated)
                        Logger.Error("Silk per hour failed to update silk info.");
                }
            }

            Logger.Trace("The silk per hour update worker task will now exit (left cts check loop).");
        }
    }
}
