using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Master;
using Phoenix.MasterApp.Handlers;
using Phoenix.MasterApp.Session;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Server;

namespace Phoenix.MasterApp
{
    public class MasterNetEngine : ServerNetEngine<MasterSession>
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public readonly MasterServerBasicConfig Config;

        public MasterNetEngine(ServerNetConfig netConfig, MasterServerBasicConfig config) :
            base(config.RefServerID, netConfig)
        {
            Config = config;
            OnSessionDisconnected += MasterNetEngine_OnSessionDisconnected;

        }

        protected override void SetupMsgHandlers()
        {
            new MasterClientNetMsgHandlerIn(this);

            //TODO: Add actual msg handlers here
            MsgHandlerManager.SetDefaultHandler(
                new MasterDefaultMsgHandler<MasterSession>(this)
                );

        }

        private void MasterNetEngine_OnSessionDisconnected(MasterSession session)
        {
            Logger.Info($"Session #{session.ID} disconnected.");
            
        }

        //NOTE: Override of ServerNetEngine.BroadcastMessage to only send msgs to authenticated sessions.
        public override int BroadcastMessage(Message msg)
        {
            int count = 0;
            ICollection<MasterSession> sessions = SessionManager.GetAllSessions();

            foreach (MasterSession session in sessions)
            {
                try
                {
                    if (!session.State.IsAuthValid)
                        continue;

                    SendMessage(session, msg);
                    ++count;
                }
                catch (Exception ex)
                {
                    Logger.Warn("Exception on BroadcastMessage(), MsgID = 0x{0:X}, Ex = {1}, Addr = {2}",
                        msg.ID.Value, ex.ToString(), session.RemoteAddress);

                    Disconnect(session);
                }
            }

            return count;
        }

        public int BroadcastMessageByClientModuleName(Message msg, string moduleName)
        {
            int count = 0;
            ICollection<MasterSession> sessions = SessionManager.GetAllSessions();

            foreach (MasterSession session in sessions)
            {
                try
                {
                    if (!session.State.IsAuthValid)
                        continue;

                    if (session.State.ModuleName != moduleName)
                        continue;

                    SendMessage(session, msg);
                    ++count;
                }
                catch (Exception ex)
                {
                    Logger.Warn("Exception on BroadcastMessageByClientModuleName(), MsgID = 0x{0:X}, Ex = {1}, Addr = {2}",
                        msg.ID.Value, ex.ToString(), session.RemoteAddress);

                    Disconnect(session);
                }
            }

            return count;
        }
    }
}
