using System.Threading.Tasks;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Client.Sessions;

namespace Phoenix.Network.Client
{
    public abstract class ClientNetMsgHandler<TNetEngine, TSession> : IClientNetMsgHandler<TSession>
        where TNetEngine : ClientNetEngine<TSession>
        where TSession : ClientNetSession, new()
    {
        protected readonly TNetEngine Engine;

        protected ClientNetMsgHandler(TNetEngine engine)
        {
            Engine = engine;
        }

        private ClientNetMsgHandler()
        {

        }

        public abstract Task<ClientMsgHandlerResult> ExecuteAsync(
            TSession session, Message msg
            );
    }
}
