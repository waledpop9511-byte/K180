using System.Text;
using NLog;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Server;
using Phoenix.Network.Server.Sessions;
using Phoenix.Shared.Extensions;

namespace Phoenix.MasterApp
{
    /// <summary>
    /// Default handler for all unregisted messages.
    /// This gets executed when there is no handler assigned to opcode, so well... 
    /// it does make sense to put exploit handlers here, at least whitelist logic.
    /// </summary>
    sealed class MasterDefaultMsgHandler<TSession> :
        ServerNetMsgHandler<ServerNetEngine<TSession>, TSession>
        where TSession : ServerNetSession, new()
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public MasterDefaultMsgHandler(ServerNetEngine<TSession> engine) :
            base(engine)
        {
        }

#pragma warning disable CS1998 // Async method lacks 'await' operators and will run synchronously
        public override async Task<ServerMsgHandlerResult> ExecuteAsync(TSession session, Message msg)
#pragma warning restore CS1998 // Async method lacks 'await' operators and will run synchronously
        {
            //Ignore handshake
            if (msg.ID.Value == 0x5000 || msg.ID.Value == 0x9000)
                return ServerMsgHandlerResult.Handled;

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


            if (msg.ID.Value == 0x2001)
            {
                var identityAck = new Message(0x2001);
                identityAck.WriteStringASCII("GatewayServer");
                identityAck.Write<byte>(0);
                session.SendMessage(identityAck);

                Logger.Info("Module identity ACK sent.");
                return ServerMsgHandlerResult.Handled;
            }

            if (msg.ID.Value == 0x6100)
            {
                msg.Read(out byte locale);
                string serviceName = msg.ReadStringASCII();
                msg.Read(out int version);

                Logger.Info($"Module ver -> locale {locale}, service {serviceName} version {version}");

                var patchAck = new Message(0xA100, encrypted: false, massive: true);
                patchAck.Write<byte>(1);
                session.SendMessage(patchAck);

                Logger.Info("Module patch ACK sent.");

                return ServerMsgHandlerResult.Handled;
            }

            if (msg.ID == 0x6104)
            {
                msg.Read(out byte locale);
                Logger.Info($"Client locale {locale} (notice list req)");


                var noticeAck = new Message(0xA104, encrypted: false, massive: true);

                //Build notice..
                noticeAck.Write<byte>(1); //count
                noticeAck.WriteStringASCII("Hello, Squirrels / Honeybadgers !");
                noticeAck.WriteStringASCII("Yes, honeybadger doesen't care if you are wondering.");

                noticeAck.Write<ushort>(2022);
                noticeAck.Write<ushort>(8);
                noticeAck.Write<ushort>(13);
                noticeAck.Write<ushort>(21);
                noticeAck.Write<ushort>(17);
                noticeAck.Write<ushort>(00);
                noticeAck.Write<uint>(0);

                session.SendMessage(noticeAck);


                Logger.Info("Notice message list ACK sent.");

                return ServerMsgHandlerResult.Handled;
            }

            if (msg.ID.Value == 0x6101)
            {
                var shardListAck = new Message(new MessageID(0xA101));

                //Operation
                shardListAck.Write<bool>(true);

                shardListAck.Write<byte>(21); //operation type
                shardListAck.WriteStringASCII("SRO_Vietnam_TestIn");

                //End operation list
                shardListAck.Write<bool>(false);

                //Shard
                shardListAck.Write<bool>(true);

                shardListAck.Write<ushort>(1);
                shardListAck.WriteStringASCII("HoneyBadger____________________***(Doesen't care)***");
                shardListAck.Write<ushort>(0);
                shardListAck.Write<ushort>(100);
                shardListAck.Write<bool>(true); //'operational'
                shardListAck.Write<byte>(21); //operation id

                //End shard list
                shardListAck.Write<bool>(false);

                session.SendMessage(shardListAck);

                Logger.Info("Shard list req ACK sent.");

                return ServerMsgHandlerResult.Handled;
            }

            return ServerMsgHandlerResult.Handled;
        }
    }
}
