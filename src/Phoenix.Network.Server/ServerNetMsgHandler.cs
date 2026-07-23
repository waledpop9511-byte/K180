using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Server.Sessions;

namespace Phoenix.Network.Server
{
    public abstract class ServerNetMsgHandler<TNetEngine, TSession> : IServerNetMsgHandler<TSession>
        where TNetEngine : ServerNetEngine<TSession>
        where TSession : ServerNetSession, new()
    {
        protected readonly TNetEngine Engine;

        protected ServerNetMsgHandler(TNetEngine engine)
        {
            Engine = engine;
        }

        private ServerNetMsgHandler()
        {

        }

        public abstract Task<ServerMsgHandlerResult> ExecuteAsync(
            TSession session, Message msg
            );
    }
}
