#define USE_NEW_TOP_MSG_SYSTEM
#define USE_NEW_SYS_MSG_SYSTEM
using System;
using System.Collections.Generic;
using System.Linq;
using System.Threading;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config.Agent;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Managers
{
    class AutoChatMsgManager
    {
        private static readonly CancellationTokenSource CancellationTokenSrc;
        private static readonly Logger Logger;

        private static Task UpdateTask;

        static AutoChatMsgManager()
        {
            UpdateTask = null;
            CancellationTokenSrc = new CancellationTokenSource();
            Logger = LogManager.GetCurrentClassLogger();
        }

        public static void Start()
        {
            AutoChatMsgConfig cfg = ConfigManager.AutoChatMsg;
            if (!cfg.Enabled)
                return;

            using var startupMRE = new ManualResetEventSlim(initialState: false);

            UpdateTask = Task.Factory.StartNew(
                () => AutoChatMsgManager.UpdateWorker(startupMRE),
                CancellationTokenSrc.Token, TaskCreationOptions.LongRunning, TaskScheduler.Default
                );

            //Wait for the update task to actually start.
            startupMRE.Wait();
        }

        public static void Shutdown()
        {
            AutoChatMsgConfig cfg = ConfigManager.AutoChatMsg;
            if (!cfg.Enabled)
                return;

            CancellationTokenSrc?.Cancel();
        }

        private static void UpdateWorker(ManualResetEventSlim startupMre)
        {
            //Notify caller that the task has started.
            startupMre.Set();

            AutoChatMsgConfig cfg = ConfigManager.AutoChatMsg;
            int dbPollIntervalMs = cfg.UpdateIntervalSecs * 1000;
            int msgDisplayIntervalMs = cfg.MsgIntervalSecs * 1000;

            while (!CancellationTokenSrc.IsCancellationRequested)
            {
                Thread.Sleep(dbPollIntervalMs);

                List<AutoTopMsgDbRecord> topMsgGlobal = DbManager.FilterDB.GetAutoTopMsgRecords();
                List<AutoTopMsgByCharIdDbRecord> topMsgsPerCharID = DbManager.FilterDB.GetAutoTopMsgByCharIdRecords();
                List<AutoBottomMsgDbRecord> bottomMsgs = DbManager.FilterDB.GetAutoBottomMsgRecords();
                List<TopMsgPinDbRecord> pinNotices = DbManager.FilterDB.GetTopMsgPinDbRecords();

                bottomMsgs = bottomMsgs.Where(msg => !msg.IsBroadcasted).ToList();
                DbManager.FilterDB.DeleteExpiredBottomAutoMsgs();

#if USE_NEW_TOP_MSG_SYSTEM

                foreach (AutoTopMsgDbRecord record in topMsgGlobal)
                {
                    var msg = FilterClientMsgBuilder.BuildTopMsg(record.Text, record.Type);
                    ServiceManager.BroadcastToAllSpawnedAgentClients(msg);

                    Thread.Sleep(msgDisplayIntervalMs);
                }

                foreach (AutoTopMsgByCharIdDbRecord record in topMsgsPerCharID)
                {
                    bool isPlayerOnline = ServiceManager.TryGetAgentSessionByCharID(
                        out AgentSession targetSession, record.CharID
                        );

                    if (isPlayerOnline)
                    {
                        var msg = FilterClientMsgBuilder.BuildTopMsg(record.Text, record.Type);
                        targetSession.SendMessage(ProxyEndpoint.Client, msg);
                    }
                }

                foreach(AutoBottomMsgDbRecord record in bottomMsgs)
                {
                    var msg = FilterClientMsgBuilder.BuildShowBottomCooldownMsg(record.Text, record.DurationSec);
                    ServiceManager.BroadcastToAllSpawnedAgentClients(msg);

                    DbManager.FilterDB.UpdateBottomMsgIsBroadcasted(record.ID);

                }

                TopMsgPinDbRecord pinNotice = pinNotices.FirstOrDefault();

                if (pinNotice != null)
                {
                    if (!pinNotice.IngameNotified)
                    {
                        //update db
                        DbManager.FilterDB.UpdateTopMsgPinIngameNotified(pinNotice.ID);

                        var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                        msg.Write<FilterClientAckMsgType>(FilterClientAckMsgType.PinnedTopMsg);

                        TimeSpan remainDuration = pinNotice.EndTime - pinNotice.StartTime;

                        msg.WriteStringUnicode(pinNotice.Text);
                        msg.Write<int>((int)remainDuration.TotalSeconds);

                        ServiceManager.BroadcastToAllSpawnedAgentClients(msg);
                    }
                }




#else
                foreach (AutoTopMsgDbRecord record in topMsgs)
                {
                    var msg = new Message(AgentMsgID.Remote.ChatUpdate);
                    msg.Write(ChatType.Notice);
                    msg.WriteStringASCII(record.Text);

                    ServiceManager.BroadcastToAllSpawnedAgentClients(msg);

                    await Task.Delay(msgDisplayIntervalMs);
                }
#endif


                List<AutoSysMsgDbRecord> sysMsgs = DbManager.FilterDB.GetAutoSysMsgRecords();

#if USE_NEW_SYS_MSG_SYSTEM

                foreach (AutoSysMsgDbRecord record in sysMsgs)
                {
                    var msg = FilterClientMsgBuilder.BuildSysMsg(record.Text, record.Color, record.FontType);

                    ServiceManager.BroadcastToAllSpawnedAgentClients(msg);
                    Thread.Sleep(msgDisplayIntervalMs);
                }
#endif
            }

            Logger.Trace("The auto-notice/sys msg task will now exit (left cts check loop).");
        }
    }
}
