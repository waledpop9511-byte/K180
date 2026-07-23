using System;
using System.Threading.Tasks;
using NLog;
using Phoenix.FilterApp.Managers;
using Phoenix.FilterApp.Master.Session;
using Phoenix.Network;
using Phoenix.Network.Client;
using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.FilterApp.Master.Handlers
{
    internal class MasterNetMsgHandlerIn : MasterNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public MasterNetMsgHandlerIn(MasterNetEngine engine) : base(engine)
        {
            this.Engine.MsgHandlerManager.SetHandler(this, MasterMsgID.Server);
        }

        public override async Task<ClientMsgHandlerResult> ExecuteAsync(MasterSession session, Message msg)
        {
            msg.Read(out MasterServerMsgType type);

            if (type == MasterServerMsgType.AuthResult)
                return this.HandleAuthResponse(session, msg);

            if (type == MasterServerMsgType.PingRequest)
                return this.HandlePingRequest(session, msg);

            if (type == MasterServerMsgType.BroadcastMsg)
                return this.HandleBroadcastMsg(session, msg);

            return ClientMsgHandlerResult.Handled;
        }

        private ClientMsgHandlerResult HandleAuthResponse(MasterSession session, Message msg)
        {
            msg.Read(out bool success);

            if (!success)
            {
                string descMsg = msg.ReadStringASCII();

                Logger.Warn($"Master - Auth failed. Message = [{descMsg}].");
                this.Engine.Disconnect(session);

                return ClientMsgHandlerResult.Disconnect;
            }

            Logger.Info("Master server -> Auth success.");

            #region 18.08.2022 - Test msg broadcast through master server (demo)
            /*
            var broadcastMe = new Message(0x3026);
            broadcastMe.Write(ChatType.Global);
            broadcastMe.WriteStringASCII("Test");

            Message broadcastMsgFinal = MasterNetMsgBuilder.BuildMsgForBroadcast(
                broadcastMe, MasterBroadcastMsgTargetType.Players, "Phoenix.FilterApp"
                );

            ServiceManager.MasterClientSession.SendMessage(broadcastMsgFinal);
            */
            #endregion
            return ClientMsgHandlerResult.Handled;
        }

        private ClientMsgHandlerResult HandlePingRequest(MasterSession session, Message msg)
        {
            //Logger.Info("Ping req received, sending ack");

            session.SendMessage(MasterNetMsgBuilder.BuildPingResponseMsg());
            return ClientMsgHandlerResult.Handled;
        }

        private ClientMsgHandlerResult HandleBroadcastMsg(MasterSession session, Message msg)
        {
            msg.Read(out MasterBroadcastMsgTargetType targetType);
            msg.Read(out MessageID innerMsgID);

            byte[] innerData = new byte[msg.RemainRead];
            msg.Read(innerData.AsSpan());

            switch (targetType)
            {
                case MasterBroadcastMsgTargetType.Module:
                    //Logger.Info("Master -> Received msg (from broadcast), inner msg id 0x{0:X}", innerMsgID.Value);

                    break;
                case MasterBroadcastMsgTargetType.Players:
                    //Logger.Info("Master -> Received msg (from broadcast), inner msg id 0x{0:X}", innerMsgID.Value);

                    var finalMsg = new Message(innerMsgID);
                    finalMsg.Write<byte>(innerData);

                    //Logger.Info(Environment.NewLine + finalMsg.GetBytes().GetHexDump());

                    ServiceManager.BroadcastToAllSpawnedAgentClients(finalMsg);
                    break;

                default:
                    Logger.Warn("Master -> Received msg (from broadcast), inner msg id 0x{0:X}, but broadcast target type unknown. Target type = {1}",
                        innerMsgID.Value, targetType
                        );
                    break;
            }

            return ClientMsgHandlerResult.Handled;
        }
    }
}
