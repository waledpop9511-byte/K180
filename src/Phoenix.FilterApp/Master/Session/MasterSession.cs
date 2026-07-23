using Phoenix.Network.Client.Sessions;

namespace Phoenix.FilterApp.Master.Session
{
    public class MasterSession : ClientNetSession
    {
        public readonly MasterSessionState State;

        public MasterSession() : base()
        {
            this.State = new();
        }
    }
}
