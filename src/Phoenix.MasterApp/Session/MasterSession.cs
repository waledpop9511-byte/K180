using Phoenix.Network.Server.Sessions;

namespace Phoenix.MasterApp.Session
{
    public class MasterSession : ServerNetSession
    {
        public readonly MasterSessionState State;

        public MasterSession() : base()
        {
            State = new();
        }
    }
}
