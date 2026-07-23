using Phoenix.Network.Sessions;

namespace Phoenix.Network.Proxy.Sessions
{
    public class ProxySessionFactory : INetSessionFactory
    {
        public static readonly ProxySessionFactory Shared =
            new();

        public TSession Create<TSession>()
            where TSession : INetSession, new()
        {
            var session = new TSession();
            return session;
        }
    }
}
