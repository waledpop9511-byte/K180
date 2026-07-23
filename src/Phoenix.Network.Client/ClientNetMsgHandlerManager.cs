using System.Collections.Generic;
using System.Linq;
using Phoenix.Network.Client.Sessions;
using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.Network.Client
{
    public class ClientNetMsgHandlerManager<TSession>
        where TSession : ClientNetSession, new()
    {
        private IClientNetMsgHandler<TSession> _defaultHandler;
        private readonly Dictionary<MessageID, IClientNetMsgHandler<TSession>> _handlers;

        public ClientNetMsgHandlerManager()
        {
            _defaultHandler = default;
            _handlers = new Dictionary<MessageID, IClientNetMsgHandler<TSession>>();
        }

        public void SetHandler(IClientNetMsgHandler<TSession> handler, params MessageID[] ids) =>
            ids.ToList().ForEach(id => _handlers[id] = handler);

        public void SetDefaultHandler(IClientNetMsgHandler<TSession> handler) =>
            _defaultHandler = handler;

        //NOTE: If the default handler is not assigned will throw NullReferenceException.
        //Shouldn't be necessary ot report this.. will be noticable anyway.
        public IClientNetMsgHandler<TSession> GetHandler(MessageID id)
        {
            if (!_handlers.TryGetValue(id, out IClientNetMsgHandler<TSession> handler))
                handler = _defaultHandler;

            return handler;
        }
    }
}
