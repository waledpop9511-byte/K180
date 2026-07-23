using Phoenix.Network.Proxy.Sessions;

namespace Phoenix.FilterApp.Agent.Session
{
    public class AgentSession : ProxyNetSession
    {
        public readonly AgentSessionState State;

        public AgentSession() : base()
        {
            this.State = new();
            
        }
    }
}
