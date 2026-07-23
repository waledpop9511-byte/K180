using Phoenix.Network.Sessions;

namespace Phoenix.Network.Client.Sessions
{
    public class ClientSessionFactory : INetSessionFactory
    {
        public static readonly ClientSessionFactory Shared =
            new();

        public TSession Create<TSession>()
            where TSession : INetSession, new()

        {
            var session = new TSession();
            return session;
        }
    }
}
