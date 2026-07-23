using NLog;
using Phoenix.Data.Config;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    sealed class ExchangeMsgHandler : AgentNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public ExchangeMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
            engine.MsgHandlerManager.SetHandler(this, AgentMsgID.Client.ExchangeStartRequest);
            engine.MsgHandlerManager.SetHandler(this, AgentMsgID.Client.ExchangeApproveRequest);
            engine.MsgHandlerManager.SetHandler(this, AgentMsgID.Client.ExchangeConfirmRequest);
        }

        public override ProxyMsgResult Execute(
            ProxyEndpoint source, AgentSession session, Message msg)
        {
            if (msg.ID == AgentMsgID.Client.ExchangeStartRequest)
                return HandleExchangeStartRequest(session);

            if (msg.ID == AgentMsgID.Client.ExchangeApproveRequest)
                return HandleExchangeApproveRequest(session);

            if (msg.ID == AgentMsgID.Client.ExchangeConfirmRequest)
                return HandleExchangeConfirmRequest(session);

            Logger.Debug($"{nameof(ExchangeMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleExchangeStartRequest(AgentSession session)
        {
            if (ConfigManager.Misc.EnableAccountLockSys && session.State.IsAccountLocked)
            {
                FilterClientMsgBuilder.SendTopMsg(
                    session, ConfigManager.MessageStrings.YourAccountLocked, AutoTopMsgType.Warning
                    );

                return ProxyMsgResult.Block;
            }


            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
            if (CooldownManager.IsOnBattleState(session))
            {
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ActionNotAllowed);
                return ProxyMsgResult.Block;
            }
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleExchangeApproveRequest(AgentSession session)
        {
            if(ConfigManager.Misc.EnableAccountLockSys && session.State.IsAccountLocked)
            {
                FilterClientMsgBuilder.SendTopMsg(
                    session, ConfigManager.MessageStrings.YourAccountLocked, AutoTopMsgType.Warning
                    );

                return ProxyMsgResult.Block;
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleExchangeConfirmRequest(AgentSession session)
        {
            if (ConfigManager.Misc.EnableAccountLockSys && session.State.IsAccountLocked)
            {
                FilterClientMsgBuilder.SendTopMsg(
                    session, ConfigManager.MessageStrings.YourAccountLocked, AutoTopMsgType.Warning
                    );

                return ProxyMsgResult.Block;
            }

            return ProxyMsgResult.PassThrough;
        }
    }
}