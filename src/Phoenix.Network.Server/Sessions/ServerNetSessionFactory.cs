using Phoenix.Network.Sessions;

namespace Phoenix.Network.Server.Sessions
{
    public class ServerNetSessionFactory : INetSessionFactory
    {
        public static readonly ServerNetSessionFactory Shared = new();

        public TSession Create<TSession>()
            where TSession : INetSession, new()
        {
            var session = new TSession();
            return session;
        }
    }
}
