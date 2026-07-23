using Phoenix.FilterApp.Agent.Session;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent
{
    abstract class AgentNetMsgHandler : ProxyNetMsgHandler<AgentNetEngine, AgentSession>
    {
        protected AgentNetMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
        }
    }
}
