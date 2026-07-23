using System.Diagnostics;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.Data.Config.Protection;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    public enum FlagWorldStateUpdateType : byte
    {
        StartInTenMinutes = 0x02,
        StartInFiveMinutes = 0x0D,
        StartInOneMinute = 0x0E,

        Started = 0x04,
        Finished = 0x09,

        ResultMsg = 0xFF,
    }

    public enum FlagWorldResultMsgType : byte
    {
        //Join or canceled...
        JoinStateChange = 0x00,
        GameStartNotEnter = 0x04,
        GameJoinLevelError = 0x05,
        GameCancel = 0x06
    }

    class FlagWorldMsgHandler : AgentNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public FlagWorldMsgHandler(AgentNetEngine engine) : base(engine)
        {
            engine.MsgHandlerManager.SetHandler(
                this,
                AgentMsgID.Client.FlagWorldJoinLeaveRequest,
                AgentMsgID.Remote.FlagWorldUpdateState
                );
        }

        public override ProxyMsgResult Execute(ProxyEndpoint source, AgentSession session, Message msg)
        {
            if (msg.ID == AgentMsgID.Remote.FlagWorldUpdateState && source == ProxyEndpoint.Client)
                return ProxyMsgResult.Block;

            return ProxyMsgResult.PassThrough;

            if (msg.ID == AgentMsgID.Client.FlagWorldJoinLeaveRequest)
                return HandleFlagWorldJoinLeaveRequest(session, msg);

            if (msg.ID == AgentMsgID.Remote.FlagWorldUpdateState && source == ProxyEndpoint.Remote)
                return HandleFlagWorldUpdateState(session, msg);

            Logger.Debug($"{nameof(FlagWorldMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleFlagWorldUpdateState(AgentSession session, Message msg)
        {
            const int LagDetectionMs = 5000;

            var watch = new Stopwatch();
            watch.Start();

            msg.Read(out FlagWorldStateUpdateType updateType);


            if (updateType == FlagWorldStateUpdateType.StartInTenMinutes)
            {
                if (EventWorldManager.GetIsStateClearRequired(EventWorldType.FlagWorld))
                {
                    EventWorldManager.SetIsStateClearRequired(EventWorldType.FlagWorld, false);
                    EventWorldManager.ResetApplicationAndJoinStates(EventWorldType.FlagWorld);

                    Logger.Info("Flag world state clear complete.");
                }

                watch.Stop();
                if (watch.ElapsedMilliseconds > LagDetectionMs)
                    Logger.Warn($"It took over {LagDetectionMs} ms to exec ctf query (StartInTenMinutes).");

                return ProxyMsgResult.PassThrough;
            }

            if (updateType == FlagWorldStateUpdateType.Started ||
                updateType == FlagWorldStateUpdateType.Finished)
            {
                //Schedule clearing the applications / join states on next registration start.
                EventWorldManager.SetIsStateClearRequired(EventWorldType.FlagWorld, true);

                watch.Stop();
                if (watch.ElapsedMilliseconds > LagDetectionMs)
                    Logger.Warn($"It took over {LagDetectionMs} ms to exec ctf query (Started/Finished).");

                return ProxyMsgResult.PassThrough;
            }

            if (updateType == FlagWorldStateUpdateType.ResultMsg)
            {
                msg.Read(out FlagWorldResultMsgType resultMsgType);

                if (resultMsgType == FlagWorldResultMsgType.JoinStateChange)
                {
                    bool applied = EventWorldManager.GetJoinState(
                        EventWorldType.FlagWorld, session.State.DBID
                    );

                    if (!applied)
                    {
                        //The player has not yet applied for the event.
                        EventWorldManager.RegisterApplication(
                            EventWorldType.FlagWorld, session.State.Hwid
                        );
                    }
                    else
                    {
                        //The player was already applied for the event.
                        EventWorldManager.UnregisterApplication(
                            EventWorldType.FlagWorld, session.State.Hwid
                        );
                    }

                    //Update the join state to opposite to what it used to be.
                    EventWorldManager.SetJoinState(
                        EventWorldType.FlagWorld, session.State.DBID, !applied
                    );


                    watch.Stop();
                    if (watch.ElapsedMilliseconds > LagDetectionMs)
                        Logger.Warn($"It took over {LagDetectionMs} ms to exec ctf query (ResultMsg).");
                }

                if (resultMsgType == FlagWorldResultMsgType.GameCancel)
                {
                    //Schedule clearing the applications / join states on next registration start.
                    EventWorldManager.SetIsStateClearRequired(EventWorldType.FlagWorld, true);

                    watch.Stop();
                    if (watch.ElapsedMilliseconds > LagDetectionMs)
                        Logger.Warn($"It took over {LagDetectionMs} ms to exec ctf query (GameCancel).");
                }
            }

            return ProxyMsgResult.PassThrough;
        }


        //Actually, register/unregister, state managed internally nothing @ packet.
        private ProxyMsgResult HandleFlagWorldJoinLeaveRequest(AgentSession session, Message msg)
        {
            BasicLimitConfig basicLimitCfg = ConfigManager.BasicLimits;
            HwidLimitsConfig hwidLimitCfg = ConfigManager.Hwid;

            session.State.TryRefreshCharDataRecord(useDbRegion: false);

            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            //TODO: Notify player that he can not register to CTF at this level.
            if (session.State.CharDataRecord.CurLevel < basicLimitCfg.FlagWorldMinEntryLevel)
            {
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.FlagWorldLevelTooLow);
                return ProxyMsgResult.Block;
            }

            bool isCancelling = EventWorldManager.GetJoinState(
                EventWorldType.FlagWorld, session.State.DBID
            );

            bool isRegistering = !isCancelling;

            //This player has not yet applied for ctf meaning he *may* apply if the hwid limit isnt reached.
            if (isRegistering)
            {
                //HWID check.
                int countAppliedForCtf = EventWorldManager.GetAppliedCount(
                    EventWorldType.FlagWorld, session.State.Hwid
                );

                if (countAppliedForCtf >= hwidLimitCfg.MaxPlayersOnCtfPerPC)
                {
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.FlagWorldHwidLimitReached);
                    return ProxyMsgResult.Block;
                }
            }

            return ProxyMsgResult.PassThrough;
        }
    }
}