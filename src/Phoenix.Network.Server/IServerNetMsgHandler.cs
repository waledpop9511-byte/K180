using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Server.Sessions;

namespace Phoenix.Network.Server
{
    public enum ServerMsgHandlerResult
    {
        Handled,
        Error,
        Disconnect
    }

    public interface IServerNetMsgHandler<TSession>
        where TSession : ServerNetSession, new()
    {
        public Task<ServerMsgHandlerResult> ExecuteAsync(
            TSession session, Message msg
            );
    }
}
