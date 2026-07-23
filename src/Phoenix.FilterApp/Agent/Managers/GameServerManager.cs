using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Threading;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config.GUI;
using Phoenix.FilterApp.Agent.Handlers;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.FilterApp.Agent.Managers
{
    //Manager for stuff coming from the gameserver addon.
    class GameServerManager
    {
        private const int UniqueDmgDisplayQueuePollIntervalMs = 1000;
        private const int UniqueDmgDisplayTimeMs = 5000;
        private const int UniqueDmgMaxRecordCount = 15;

        private static readonly Logger Logger;
        private static readonly ConcurrentQueue<UniqueDamageInfo> UniqueDmgDisplayQueue;
        private static Task UniqueDmgDisplayTask;
        private static readonly CancellationTokenSource CancellationTokenSource;

        static GameServerManager()
        {
            Logger = LogManager.GetCurrentClassLogger();
            UniqueDmgDisplayQueue = new();
            UniqueDmgDisplayTask = null;
            CancellationTokenSource = new();
        }


        private static void UniqueDmgDisplayTaskWorker(ManualResetEventSlim startupMRE)
        {
            startupMRE.Set();

            while (!CancellationTokenSource.IsCancellationRequested)
            {
                if (UniqueDmgDisplayQueue.Count == 0)
                {
                    Thread.Sleep(UniqueDmgDisplayQueuePollIntervalMs);
                    continue;
                }

                while (UniqueDmgDisplayQueue.TryDequeue(out UniqueDamageInfo record))
                {
                    BroadcastUniqueDmgInfo(record);
                    Thread.Sleep(UniqueDmgDisplayTimeMs);
                }

                //Hide the window 10 seconds after broadcast of unique dmg info completes.
                var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                msg.Write(FilterClientAckMsgType.HideUniqueDamageForm);

                ServiceManager.BroadcastToAllSpawnedAgentClients(msg);
            }
        }


        public static void Start()
        {
            var mre = new ManualResetEventSlim(initialState: false);

            UniqueDmgDisplayTask = Task.Factory.StartNew(
                () => UniqueDmgDisplayTaskWorker(mre),
                CancellationTokenSource.Token,
                TaskCreationOptions.LongRunning, TaskScheduler.Default);

            mre.Wait();
        }

        public static void Shutdown()
        {
            CancellationTokenSource?.Cancel();
        }

        public static void HandleUniqueDamageInfo(UniqueDamageInfo record) =>
            UniqueDmgDisplayQueue.Enqueue(record);

        private static void BroadcastUniqueDmgInfo(UniqueDamageInfo record)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;

            if (!guiCfg.EnableUniqueDamage)
                return;

            var uniqueInfoMsg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            uniqueInfoMsg.Write(FilterClientAckMsgType.UniqueDamageInfo);

            uniqueInfoMsg.WriteStringUnicode(record.Name);

            //Only take limited count of records (top dmg).
            Dictionary<int, UniqueDamagePlayerInfo> records = record.GetSorted(UniqueDmgMaxRecordCount);

            uniqueInfoMsg.Write<int>(records.Count);

            foreach (var kvp in records)
            {
                uniqueInfoMsg.WriteStringASCII(kvp.Value.CharName);
                uniqueInfoMsg.Write<int>(kvp.Value.GameID);
                uniqueInfoMsg.Write<int>(kvp.Value.Damage);
            }

            ServiceManager.BroadcastToAllSpawnedAgentClients(uniqueInfoMsg);
        }
    }
}
