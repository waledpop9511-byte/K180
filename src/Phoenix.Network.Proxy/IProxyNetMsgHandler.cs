using System.Threading.Tasks;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy.Sessions;

namespace Phoenix.Network.Proxy
{
    public enum ProxyMsgResult
    {
        PassThrough,
        Block,
        Error,
        Disconnect,
    }

    public interface IProxyNetMsgHandler<TSession>
        where TSession : ProxyNetSession, new()
    {
        public ProxyMsgResult Execute(
            ProxyEndpoint source, TSession session, Message msg
            );
    }
}
