using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Master;
using Phoenix.FilterApp.Managers;
using Phoenix.FilterApp.Master.Handlers;
using Phoenix.FilterApp.Master.Session;
using Phoenix.Network.Client;

namespace Phoenix.FilterApp.Master
{
    public class MasterNetEngine : ClientNetEngine<MasterSession>
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public readonly MasterClientConfig Config;

        public MasterNetEngine(ClientNetConfig netConfig, MasterClientConfig config) : 
            base(config.RefClientID, netConfig)
        {
            this.Config = config;
            this.OnSessionDisconnected += MasterNetEngine_OnSessionDisconnected;
        }

        protected override void SetupMsgHandlers()
        {
            new MasterNetMsgHandlerIn(this);

            this.MsgHandlerManager.SetDefaultHandler(
                new MasterDefaultMsgHandler<MasterSession>(this)
                );
        }

        private void MasterNetEngine_OnSessionDisconnected(MasterSession session)
        {
            Logger.Warn("Disconnected from the master server !");

            ServiceManager.ConnectToMasterServer();
        }
    }
}
