using Phoenix.MasterApp.Session;
using Phoenix.Network.Server;

namespace Phoenix.MasterApp
{
    abstract class MasterClientNetMsgHandler : ServerNetMsgHandler<MasterNetEngine, MasterSession>
    {
        public MasterClientNetMsgHandler(MasterNetEngine engine) :
            base(engine)
        {
        }
    }
}
