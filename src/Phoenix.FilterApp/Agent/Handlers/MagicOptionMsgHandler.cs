using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    class MagicOptionMsgHandler : AgentNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public MagicOptionMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
            engine.MsgHandlerManager.SetHandler(this,
                AgentMsgID.Client.MagicOptionGrantRequest
                );
        }

#pragma warning disable CS1998 // Async method lacks 'await' operators and will run synchronously
        public override ProxyMsgResult Execute(ProxyEndpoint source, AgentSession session, Message msg)
#pragma warning restore CS1998 // Async method lacks 'await' operators and will run synchronously
        {
            if (msg.ID == AgentMsgID.Client.MagicOptionGrantRequest)
                return HandleMagicOptionGrantRequest(session, msg);

            Logger.Debug($"{nameof(MagicOptionMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleMagicOptionGrantRequest(AgentSession session, Message msg)
        {
            const int AdhocMaxCodenameLen = 128;

            msg.Read(out byte slotIndex);
            string codename = msg.ReadStringASCII();

            //Fix possible exploit (does not seem to happen on vsro, but lets keep it).
            if (codename.Length > AdhocMaxCodenameLen)
            {
                Logger.Warn($"Someone ({session.State.CharName}, {session.RemoteAddress}) attempt to exploit avatar grant opt codename len.");
                return ProxyMsgResult.Disconnect;
            }

            if (!codename.Contains("AVATAR"))
            {
                MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

                Logger.Warn($"Someone to assign non-avatar magic option. Abuser IP [{session.RemoteAddress}].");

                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ExploitAbuserNotification);
                return ProxyMsgResult.Disconnect;
            }

            return ProxyMsgResult.PassThrough;
        }
    }
}
