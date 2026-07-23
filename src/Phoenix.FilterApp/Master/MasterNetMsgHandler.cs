using Phoenix.FilterApp.Master.Session;
using Phoenix.Network.Client;

namespace Phoenix.FilterApp.Master
{
    public abstract class MasterNetMsgHandler : ClientNetMsgHandler<MasterNetEngine, MasterSession>
    {
        public MasterNetMsgHandler(MasterNetEngine engine) :
            base(engine)
        {
        }
    }
}
