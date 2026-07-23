namespace Phoenix.Network.Sessions
{
    public interface INetSession
    {
        public int ID { get; }

        public void SetID(int id);
    }
}
