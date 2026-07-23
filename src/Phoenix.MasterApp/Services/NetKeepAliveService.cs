using Phoenix.MasterApp.Managers;
using Phoenix.MasterApp.Session;

namespace Phoenix.MasterApp.Services
{
    internal class NetKeepAliveService
    {
        private static int PingReqIntervalMs;
        private static int KeepAliveTaskIntervalMs = 50;

        private static CancellationTokenSource CancellationTokenSrc;
        private static Task KeepAliveTask;

        public static bool Start(int pingIntervalMs)
        {
            PingReqIntervalMs = pingIntervalMs;
            CancellationTokenSrc = new CancellationTokenSource();

            var startupMre = new ManualResetEventSlim(initialState: false);

            KeepAliveTask = Task.Factory.StartNew(
                () => KeepAliveTaskWorkerAsync(startupMre), 
                CancellationTokenSrc.Token,
                TaskCreationOptions.LongRunning, TaskScheduler.Default);

            startupMre.Wait();

            return true;
        }

        public static void Shutdown()
        {
            CancellationTokenSrc?.Cancel();
        }

        private static async void KeepAliveTaskWorkerAsync(ManualResetEventSlim startupMre)
        {
            startupMre.Set();

            while(!CancellationTokenSrc.IsCancellationRequested)
            {
                await Task.Delay(KeepAliveTaskIntervalMs).ConfigureAwait(false);

                ICollection<MasterSession> sessions = ServiceManager.MasterNetEngine.SessionManager.
                    GetAllSessions();

                foreach(var session in sessions)
                {
                    //No reason to ping non-authenticated sessions.
                    if (!session.State.IsAuthValid)
                        continue;

                    //This is the first time ping request is sent (don't check for timeout yet).
                    if(session.State.LastPingAckTime == DateTime.MinValue)
                    {
                        var firstPingReq = MasterClientMsgBuilder.BuildPingRequestMsg();
                        session.SendMessage(firstPingReq);
                        continue;
                    }

                    TimeSpan elapsed = DateTime.Now.Subtract(session.State.LastPingAckTime);
                    if(elapsed.TotalMilliseconds >= PingReqIntervalMs)
                    {
                        var pingReq = MasterClientMsgBuilder.BuildPingRequestMsg();
                        session.SendMessage(pingReq);
                        continue;
                    }
                }
            }
        }
    }
}
