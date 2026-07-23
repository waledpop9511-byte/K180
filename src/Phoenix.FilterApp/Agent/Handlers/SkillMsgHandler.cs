using NLog;
using Phoenix.Data.Config;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    class SkillMsgHandler : AgentNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public SkillMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
            engine.MsgHandlerManager.SetHandler(
                this,
                AgentMsgID.Client.SkillMasteryLearnRequest
                );
        }

        public override ProxyMsgResult Execute(
            ProxyEndpoint source, AgentSession session, Message msg
            )
        {
            if (msg.ID == AgentMsgID.Client.SkillMasteryLearnRequest)
                return HandleSkillMasteryLearnRequest(session, msg);

            Logger.Debug($"{nameof(SkillMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        //C -> S 0x70A2
        private ProxyMsgResult HandleSkillMasteryLearnRequest(AgentSession session, Message msg)
        {

            //Can use discard here for mastery id, just left here for explicitness.
            msg.Read(out uint masteryID);
            msg.Read(out byte level);

            if (level != 1)
            {
                Logger.Warn($"Skill mastery learn exploit abuser detected. Remote address = [{session.RemoteAddress}].");
                MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ExploitAbuserNotification);
                return ProxyMsgResult.Disconnect;
            }

            return ProxyMsgResult.PassThrough;
        }
    }
}
