using System.Diagnostics;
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
    public enum BattleArenaStateUpdateType : byte
    {
        Finished = 0x05,
        //For CTF there is 10 min display, but for ba "Battle Arena registration is now open".
        RegistrationStarted = 0x02,
        //Registration completed.??
        JoinCompleted = 0x03,

        Started = 0x08,
        ResultMsg = 0xFF
    }

    public enum BattleArenaRegisterType : byte
    {
        Register = 1,
        Unregister = 2,
    }

    public enum BattleArenaResultMsgType : byte
    {
        JoinStateChange = 0x00,
        GameCanceled = 0x06,
    }

    class BattleArenaMsgHandler : AgentNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public BattleArenaMsgHandler(AgentNetEngine engine) : base(engine)
        {

            engine.MsgHandlerManager.SetHandler(
                this,
                AgentMsgID.Client.BattleArenaJoinLeaveRequest,
                AgentMsgID.Remote.BattleArenaUpdateState);

        }

        public override ProxyMsgResult Execute(ProxyEndpoint source, AgentSession session, Message msg)
        {
            if (msg.ID == AgentMsgID.Remote.BattleArenaUpdateState && source == ProxyEndpoint.Client)
                return ProxyMsgResult.Block;


            if (msg.ID == AgentMsgID.Remote.BattleArenaUpdateState && source == ProxyEndpoint.Remote)
                return ProxyMsgResult.PassThrough;

            if (msg.ID == AgentMsgID.Client.BattleArenaJoinLeaveRequest)
                return ProxyMsgResult.PassThrough;

            Logger.Debug($"{nameof(BattleArenaMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        //Actually, Register / Unregister.
        private ProxyMsgResult HandleArenaJoinLeaveRequest(AgentSession session, Message msg)
        {
            msg.Read(out BattleArenaRegisterType regType);

            if (regType == BattleArenaRegisterType.Register)
            {
                BasicLimitConfig basicLimitCfg = ConfigManager.BasicLimits;
                MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                HwidLimitsConfig hwidCfg = ConfigManager.Hwid;

                session.State.TryRefreshCharDataRecord(useDbRegion: true);

                //HWID check.
                int countAppliedForArena = EventWorldManager.GetAppliedCount(
                    EventWorldType.BattleArena, session.State.Hwid
                );

                if (countAppliedForArena >= hwidCfg.MaxPlayersOnBattleArenaPerPC)
                {
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.BattleArenaHwidLimitReached);
                    return ProxyMsgResult.Block;
                }

                if (session.State.CharDataRecord.CurLevel < basicLimitCfg.BattleArenaMinEntryLevel)
                {
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.BattleArenaLevelTooLow);
                    return ProxyMsgResult.Block;
                }
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleBattleArenaUpdateState(AgentSession session, Message msg)
        {
            const int LagDetectionMs = 5000;

            var watch = new Stopwatch();
            watch.Start();

            msg.Read(out BattleArenaStateUpdateType updateType);

            if (updateType == BattleArenaStateUpdateType.RegistrationStarted)
            {
                if (EventWorldManager.GetIsStateClearRequired(EventWorldType.BattleArena))
                {
                    EventWorldManager.SetIsStateClearRequired(EventWorldType.BattleArena, false);
                    EventWorldManager.ResetApplicationAndJoinStates(EventWorldType.BattleArena);

                    Logger.Info("Battle arena state clear complete.");
                }

                watch.Stop();

                if (watch.ElapsedMilliseconds > LagDetectionMs)
                    Logger.Warn($"It took over {LagDetectionMs} ms to exec ba query (RegistrationStarted).");

                return ProxyMsgResult.PassThrough;
            }

            if (updateType == BattleArenaStateUpdateType.Started ||
                 updateType == BattleArenaStateUpdateType.Finished)
            {
                //Schedule clearing the applications / join states on next registration start.
                EventWorldManager.SetIsStateClearRequired(EventWorldType.BattleArena, true);

                watch.Stop();
                if (watch.ElapsedMilliseconds > LagDetectionMs)
                    Logger.Warn($"It took over {LagDetectionMs} ms to exec ba query (Started/Finished).");

                return ProxyMsgResult.PassThrough;
            }

            if (updateType == BattleArenaStateUpdateType.ResultMsg)
            {
                msg.Read(out BattleArenaResultMsgType msgType);

                if (msgType == BattleArenaResultMsgType.JoinStateChange)
                {
                    msg.Read(out BattleArenaRegisterType stateChangeType);

                    switch (stateChangeType)
                    {
                        case BattleArenaRegisterType.Register:
                            EventWorldManager.RegisterApplication(
                                EventWorldType.BattleArena, session.State.Hwid
                            );

                            watch.Stop();
                            if (watch.ElapsedMilliseconds > LagDetectionMs)
                                Logger.Warn($"It took over {LagDetectionMs} ms to exec ba query (Registered).");

                            break;

                        case BattleArenaRegisterType.Unregister:
                            EventWorldManager.UnregisterApplication(
                                EventWorldType.BattleArena, session.State.Hwid
                            );

                            watch.Stop();
                            if (watch.ElapsedMilliseconds > LagDetectionMs)
                                Logger.Warn($"It took over {LagDetectionMs} ms to exec ba query (Unregistered).");
                            break;
                    }
                }

                if (msgType == BattleArenaResultMsgType.GameCanceled)
                {
                    //Schedule clearing the applications / join states on next registration start.
                    EventWorldManager.SetIsStateClearRequired(EventWorldType.BattleArena, true);

                    watch.Stop();
                    if (watch.ElapsedMilliseconds > LagDetectionMs)
                        Logger.Warn($"It took over {LagDetectionMs} ms to exec ba query (Game canceled).");
                }
            }

            return ProxyMsgResult.PassThrough;
        }
    }
}
