using System.Collections.Generic;
using System.Threading;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config.GUI;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.FilterApp.Agent.Managers
{
    public class CharNameColorManager
    {
        private const int UpdateIntervalMs = 100;

        private static readonly Logger Logger;
        private static readonly CancellationTokenSource CancellationTokenSrc;
        private static Task UpdateTask;

        static CharNameColorManager()
        {
            UpdateTask = null;
            CancellationTokenSrc = new CancellationTokenSource();
            Logger = LogManager.GetCurrentClassLogger();
        }


        public static void Start()
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;
            if (!guiCfg.EnableCharnameColorsByDB)
                return;

            using var startupMRE = new ManualResetEventSlim(initialState: false);

            UpdateTask = Task.Factory.StartNew(
                () => CharNameColorManager.UpdateWorker(startupMRE),
                CancellationTokenSrc.Token, TaskCreationOptions.LongRunning, TaskScheduler.Default
                );

            //Wait for the update task to actually start.
            startupMRE.Wait();
        }

        public static void Shutdown()
        {
            CancellationTokenSrc?.Cancel();
        }

        private static void UpdateWorker(ManualResetEventSlim startupMre)
        {
            startupMre.Set();

            while (!CancellationTokenSrc.IsCancellationRequested)
            {
                Thread.Sleep(UpdateIntervalMs);
     
                //Select records that have 'IsUpdated' = false, means need to notify players.
                List<CharNameColorDbRecord> records = DbManager.FilterDB.GetCharNameColors(onlyNonUpdated: true);

                if (records.Count == 0)
                    continue;

                var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                msg.Write(FilterClientAckMsgType.CharNameColors);

                msg.Write<int>(records.Count);

                foreach (CharNameColorDbRecord record in records)
                {
                    msg.WriteStringASCII(record.CharName);
                    msg.Write<byte>(record.ColorR);
                    msg.Write<byte>(record.ColorG);
                    msg.Write<byte>(record.ColorB);

                    if (ServiceManager.TryGetAgentSessionByCharname(out AgentSession updateSession, record.CharName))
                        DbManager.AddonDB.ScheduleCharDataReload(updateSession.State.DBID);
                }

                //Set IsUpdated = true to all records @ charname colors, since all players were notified.
                DbManager.FilterDB.SetCharNameColorsUpdated();

                ServiceManager.BroadcastToAllSpawnedAgentClients(msg);

                //Now, schedule char reload.
            }
        }
    }
}
