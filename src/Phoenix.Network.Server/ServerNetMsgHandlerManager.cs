using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Server.Sessions;

namespace Phoenix.Network.Server
{
    public class ServerNetMsgHandlerManager<TSession>
        where TSession : ServerNetSession, new()
    {
        private IServerNetMsgHandler<TSession> _defaultHandler;
        private readonly Dictionary<MessageID, IServerNetMsgHandler<TSession>> _handlers;

        public ServerNetMsgHandlerManager()
        {
            _defaultHandler = default;
            _handlers = new();
        }

        public void SetHandler(IServerNetMsgHandler<TSession> handler, params MessageID[] ids) =>
            ids.ToList().ForEach(id => _handlers[id] = handler);

        public void SetDefaultHandler(IServerNetMsgHandler<TSession> handler) => _defaultHandler = handler;

        public IServerNetMsgHandler<TSession> GetHandler(MessageID id)
        {
            if (!_handlers.TryGetValue(id, out IServerNetMsgHandler<TSession> handler))
                handler = _defaultHandler;

            return handler;
        }
    }
}
