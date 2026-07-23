using System.Threading.Tasks;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy.Sessions;

namespace Phoenix.Network.Proxy
{
    public abstract class ProxyNetMsgHandler<TNetEngine, TSession> : IProxyNetMsgHandler<TSession>
        where TNetEngine : ProxyNetEngine<TSession>
        where TSession : ProxyNetSession, new()
    {
        protected readonly TNetEngine Engine;

        protected ProxyNetMsgHandler(TNetEngine engine)
        {
            Engine = engine;
        }

        //Force ctor with args usage.
        private ProxyNetMsgHandler()
        {

        }

        public abstract ProxyMsgResult Execute(
            ProxyEndpoint source, TSession session, Message msg
            );
    }
}
