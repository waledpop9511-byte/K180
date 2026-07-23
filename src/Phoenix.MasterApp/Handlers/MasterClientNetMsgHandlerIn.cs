using NLog;
using Phoenix.Data.Config.Master;
using Phoenix.MasterApp.Managers;
using Phoenix.MasterApp.Session;
using Phoenix.Network;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Server;
using Phoenix.Shared.Extensions;
using System.Text;

namespace Phoenix.MasterApp.Handlers
{
    sealed class MasterClientNetMsgHandlerIn : MasterClientNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public MasterClientNetMsgHandlerIn(MasterNetEngine engine) :
            base(engine)
        {
            this.Engine.MsgHandlerManager.SetHandler(this, MasterMsgID.Client);
        }

        //Mostly simply dispatches to proper handler if needed.. using same opcode here
        public override async Task<ServerMsgHandlerResult> ExecuteAsync(MasterSession session, Message msg)
        {
            /*
            var sb = new StringBuilder();
            sb.AppendLine();
            sb.AppendCommentLine();

            sb.AppendLine($"[{Engine.GetType().FullName}, ServerID {Engine.RefServerID}]");
            sb.AppendLine($"User session #{session.ID} sending unknown opcode 0x{msg.ID.Value:X}");
            sb.AppendLine($"Remote address [{session.RemoteAddress}]");
            sb.AppendLine($"Begin msg dump");
#pragma warning disable CS0618 // Type or member is obsolete
            Logger.Warn(Environment.NewLine + msg.GetBytes().GetHexDump() + Environment.NewLine);
#pragma warning restore CS0618 // Type or member is obsolete
            sb.AppendLine($"End msg dump");
            Logger.Warn(sb);
            */

            if(msg.Length == 0)
            {
                Logger.Warn($"Received empty client msg (no msg type). Address = [{session.RemoteAddress}].");
                return ServerMsgHandlerResult.Disconnect;
            }

            msg.Read(out MasterClientMsgType type);

            //Check abuser (sending any msg without being authenticated).
            if(type != MasterClientMsgType.AuthRequest)
            {
                if(!session.State.IsAuthValid)
                {
                    Logger.Warn($"Master client abuser detected (sending msgs without auth being valid)",
                        session.RemoteAddress
                        );

                    return ServerMsgHandlerResult.Disconnect;
                }
            }

            if (type == MasterClientMsgType.AuthRequest)
                return this.HandleAuthRequest(session, msg);

            if (type == MasterClientMsgType.PingResponse)
                return this.HandlePingResponse(session);

            if (type == MasterClientMsgType.BroadcastMsg)
                return this.HandleBroadcastMsg(session, msg);


            //=================================================================================
            Logger.Warn($"Unknown client req msg type received (type = {type}).");

            var sb = new StringBuilder();
            sb.AppendLine();
            sb.AppendCommentLine();

            sb.AppendLine($"[{Engine.GetType().FullName}, ServerID {Engine.RefServerID}]");
            sb.AppendLine($"Dump #{session.ID} opcode 0x{msg.ID.Value:X}");
            sb.AppendLine($"Remote address [{session.RemoteAddress}]");
            sb.AppendLine($"Begin msg dump");
#pragma warning disable CS0618 // Type or member is obsolete
            Logger.Warn(Environment.NewLine + msg.GetBytes().GetHexDump() + Environment.NewLine);
#pragma warning restore CS0618 // Type or member is obsolete
            sb.AppendLine($"End msg dump");
            Logger.Warn(sb);

            //=================================================================================
            return ServerMsgHandlerResult.Handled;
        }

        private ServerMsgHandlerResult HandleAuthRequest(MasterSession session, Message msg)
        {
            MasterServerBasicConfig cfg = ConfigManager.BasicConfig;

            string remoteAddr = session.RemoteAddress;
            if (cfg.EnableAllowOnlyWhitelistedIPs && !cfg.WhitelistIPs.Contains(remoteAddr))
            {
                Logger.Warn($"Auth request received, but IP ({remoteAddr}) is not whitelisted (abuser?).");

                session.SendMessage(MasterClientMsgBuilder.BuildAuthResponseMsg(success: false, "Client IP not whitelisted"));
                return ServerMsgHandlerResult.Disconnect;
            }

            Logger.Info($"Auth request received from [{remoteAddr}].");

            msg.Read(out int refClientID);
            msg.Read(out int versionNr);
            string moduleName = msg.ReadStringASCII();
            string apiKey = msg.ReadStringASCII();

            if (versionNr != ConfigManager.BasicConfig.VersionNr)
            {
                Logger.Warn("Auth request - invalid client version (outdated, or newer). RefClientID = {0}, Module = {1}, Client version = {2}",
                    refClientID, moduleName, versionNr
                    );

                session.SendMessage(MasterClientMsgBuilder.BuildAuthResponseMsg(success: false, "Invalid version"));
                return ServerMsgHandlerResult.Disconnect;
            }

            if (cfg.ApiKey != apiKey)
            {
                Logger.Warn("Auth request - invalid API key. RefClientID = {0}, Module = {1}, Req Api Key = {2}",
                    refClientID, moduleName, apiKey
                    );

                session.SendMessage(MasterClientMsgBuilder.BuildAuthResponseMsg(success: false, "Invalid API key"));
                return ServerMsgHandlerResult.Disconnect;
            }

            Logger.Info("Auth success. RefClientID = {0}, Module = {1}, IP = {2}",
                     refClientID, moduleName, session.RemoteAddress
                     );

            session.State.RefClientID = refClientID;
            session.State.ModuleName = moduleName;
            session.State.IsAuthValid = true;

            session.SendMessage(MasterClientMsgBuilder.BuildAuthResponseMsg(success: true));

            return ServerMsgHandlerResult.Handled;
        }

        private ServerMsgHandlerResult HandlePingResponse(MasterSession session)
        {
            session.State.LastPingAckTime = DateTime.Now;
            return ServerMsgHandlerResult.Handled;
        }

        private ServerMsgHandlerResult HandleBroadcastMsg(MasterSession session, Message msg)
        {
            //Read the msg coming as 'broadcast request' from master client.
            msg.Read(out MasterBroadcastMsgTargetType targetType);
            string targetModuleName = msg.ReadStringASCII();

            msg.Read(out MessageID innerMsgID);
            byte[] innerData = new byte[msg.RemainRead];
            msg.Read<byte>(innerData);

            //Build & second final msg to target master client sessions.
            var clientMsg = MasterClientMsgBuilder.BuildBroadcastMsgForClient(
                targetType, innerMsgID, innerData
                );

            ServiceManager.MasterNetEngine.BroadcastMessageByClientModuleName(clientMsg, targetModuleName);
            return ServerMsgHandlerResult.Handled;
        }
    }
}
