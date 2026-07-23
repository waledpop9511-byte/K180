using NLog;
using Phoenix.Data.Config;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    sealed class LogoutMsgHandler : AgentNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public LogoutMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
            engine.MsgHandlerManager.SetHandler(
                this,
               AgentMsgID.Client.LogoutRequest
               );
        }

#pragma warning disable CS1998 // Async method lacks 'await' operators and will run synchronously
        public override ProxyMsgResult Execute(
#pragma warning restore CS1998 // Async method lacks 'await' operators and will run synchronously
                  ProxyEndpoint source, AgentSession session, Message msg)
        {
            if (msg.ID == AgentMsgID.Client.LogoutRequest)
                return HandleLogoutRequest(session);

            Logger.Debug($"{nameof(LogoutMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleLogoutRequest(AgentSession session)
        {
            if (!session.State.IsSpawned)
            {
                Logger.Warn($"Someone trying to send logout req before spawned ingame. Remote address [{session.RemoteAddress}].");
                return ProxyMsgResult.Disconnect;
            }

            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            if (CooldownManager.IsOnBattleState(session))
            {
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ActionNotAllowed);
                return ProxyMsgResult.Block;
            }
            return ProxyMsgResult.PassThrough;
        }
    }
}