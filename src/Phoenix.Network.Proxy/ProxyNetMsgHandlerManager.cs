using System.Collections.Generic;
using System.Linq;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy.Sessions;

namespace Phoenix.Network.Proxy
{
    public class ProxyNetMsgHandlerManager<TSession>
        where TSession : ProxyNetSession, new()
    {
        private IProxyNetMsgHandler<TSession> _defaultHandler;
        private readonly Dictionary<MessageID, IProxyNetMsgHandler<TSession>> _handlers;

        public ProxyNetMsgHandlerManager()
        {
            _defaultHandler = default;
            _handlers = new();
        }

        public void SetHandler(IProxyNetMsgHandler<TSession> handler, params MessageID[] ids) =>
            ids.ToList().ForEach(id => _handlers[id] = handler);

        public void SetDefaultHandler(IProxyNetMsgHandler<TSession> handler) => _defaultHandler = handler;

        public IProxyNetMsgHandler<TSession> GetHandler(MessageID id)
        {
            if (!_handlers.TryGetValue(id, out IProxyNetMsgHandler<TSession> handler))
                handler = _defaultHandler;

            return handler;
        }
    }
}
