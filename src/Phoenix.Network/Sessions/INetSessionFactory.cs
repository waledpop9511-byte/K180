namespace Phoenix.Network.Sessions
{
    public interface INetSessionFactory
    {
        public TSession Create<TSession>()
            where TSession : INetSession, new();
    }
}
