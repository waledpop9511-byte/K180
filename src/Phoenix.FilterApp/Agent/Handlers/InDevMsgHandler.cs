using System.Threading.Tasks;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    class InDevMsgHandler : AgentNetMsgHandler
    {
        public InDevMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
            //engine.MsgHandlerManager.SetHandler(this,
            //    new MessageID(0x705C)
            //    );
        }

#pragma warning disable CS1998 // Async method lacks 'await' operators and will run synchronously
        public override ProxyMsgResult Execute(ProxyEndpoint source, AgentSession session, Message msg)
#pragma warning restore CS1998 // Async method lacks 'await' operators and will run synchronously
        {
            return ProxyMsgResult.Block;
        }
    }
}