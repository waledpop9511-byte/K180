using System.Threading.Tasks;
using Phoenix.Network.Client.Sessions;
using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.Network.Client
{
    public enum ClientMsgHandlerResult
    {
        Handled,
        Error,
        Disconnect
    }

    public interface IClientNetMsgHandler<TSession>
        where TSession : ClientNetSession, new()
    {
        public Task<ClientMsgHandlerResult> ExecuteAsync(TSession session, Message msg);
    }
}
