using System;
using System.Collections.Generic;
using System.Threading;
using System.Threading.Tasks;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Managers
{

    //New class to fire timed events (todo: move stuff here from other places)..
    public class TimedJobManager
    {
        private static CancellationTokenSource CancellationTokenSrc;
        private static Task PerSecondTask;
        public static event Action OnPerSecondFired;

        static TimedJobManager()
        {
            CancellationTokenSrc = new CancellationTokenSource();

            OnPerSecondFired += OnDisplayEventTimers;
            OnPerSecondFired += OnAfkStateUpdate;
            OnPerSecondFired += OnPartyRestrictionKick;
        }

        public static void Start()
        {
            using var startupMre = new ManualResetEventSlim(initialState: false);
            PerSecondTask = Task.Factory.StartNew(
                () => PerSecondTaskWorker(startupMre),
                CancellationTokenSrc.Token, TaskCreationOptions.LongRunning, TaskScheduler.Default
                );
            startupMre.Wait();
        }

        public static void Shutdown()
        {
            CancellationTokenSrc?.Cancel();
        }

        private static void PerSecondTaskWorker(ManualResetEventSlim startupMre)
        {
            //Signal task started.
            startupMre.Set();
            const int SleepIntervalMs = 1000;

            while(!CancellationTokenSrc.IsCancellationRequested)
            {
                Thread.Sleep(SleepIntervalMs);

                OnPerSecondFired?.Invoke();
            }
        }

        private static void OnDisplayEventTimers()
        {
            List<ShowEventTimerDbRecord> records = DbManager.FilterDB.GetShowEventTimerRecords();

            foreach(var record in records)
            {
                var msg = FilterClientMsgBuilder.BuildArenaTimerWindowMsg(record.DisplayTimeSec);
                ServiceManager.BroadcastToAllSpawnedAgentClientsInRegion(msg, record.RegionID);
            }

            DbManager.FilterDB.ClearShowEventTimerRecords();
        }

        private static void OnAfkStateUpdate()
        {
            if (!ConfigManager.Misc.EnableAfkBubbles)
                return;

            DateTime now = DateTime.Now;

            List<AgentSession> sessions = ServiceManager.GetAllAgentSessions();
            foreach(var session in sessions)
            {
                if (session.State.IsAfkForBubbles)
                    session.State.UpdateAfkState(true);
            }
        }

        private static void OnPartyRestrictionKick()
        {
            List<AgentSession> sessions = ServiceManager.GetAllAgentSessions();
            foreach(var session in sessions)
            {
                bool canBeInParty = PartyManager.CanBeInPartyAtThisTime(session, session);
                if (!canBeInParty && session.State.IsInParty)
                {
                    var leaveReq = new Message(AgentMsgID.Client.PartyLeaveRequest);
                    session.SendMessage(ProxyEndpoint.Remote, leaveReq);
                }
            }
        }
    }
}
