using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config.Protection;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Download.Session;
using Phoenix.FilterApp.Gateway.Session;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;
using Phoenix.Network.Proxy.Sessions;
using Phoenix.Shared.Extensions;

namespace Phoenix.FilterApp
{
    /// <summary>
    /// Default handler for all unregisted messages.
    /// This gets executed when there is no handler assigned to opcode, so well... 
    /// it does make sense to put exploit handlers here, at least whitelist logic.
    /// </summary>
    sealed class ProxyDefaultMsgHandler<TSession> :
        ProxyNetMsgHandler<ProxyNetEngine<TSession>, TSession>
        where TSession : ProxyNetSession, new()
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public ProxyDefaultMsgHandler(ProxyNetEngine<TSession> engine) :
            base(engine)
        {
        }

        public override ProxyMsgResult Execute(ProxyEndpoint source, TSession session, Message msg)
        {
            /*
            if (source == ProxyEndpoint.Remote && msg.ID.Value == 0x3013)
            {
                Logger.Warn("Dumping 0xB007 shard ack");
                Logger.Warn(msg.GetBytes().GetHexDump());
            }
            */

            /*
            if(source == ProxyEndpoint.Remote && msg.ID.Value == 0x8888)
            {
                Logger.Warn("Dumping 0x8888 shard ack");
                Logger.Warn(msg.GetBytes().GetHexDump());
            }
            */

            /*
            //Should be a member list somewhere when u join pt...
            if (source == ProxyEndpoint.Remote)
            {

                Logger.Info("=============================");
                Logger.Info("remote MsgID = 0x{0:X}", msg.ID);
                Logger.Info(msg.GetBytes().GetHexDump());

                if (source == ProxyEndpoint.Remote)
                    return ProxyMsgResult.PassThrough;
            }

            
            else
            {
                Logger.Info("=============================");
                Logger.Info("client MsgID = 0x{0:X}", msg.ID);
                Logger.Info(msg.GetBytes().GetHexDump());
            }
            */

            /*
            //Filtering remote -> client messages makes no sense.
            if (source == ProxyEndpoint.Remote)
            {
                if (msg.ID == 0x1337)
                {
                    Logger.Info("[GameServer] MSG RECEIVED - msgid 0x{0:X}", msg.ID.Value);
                    Logger.Info(msg.GetBytes().GetHexDump());
                    return ProxyMsgResult.Block;
                }

                return ProxyMsgResult.PassThrough;
            }
            */

            if (source == ProxyEndpoint.Remote)
                return ProxyMsgResult.PassThrough;

            //TODO: Get global protection config..
            ProtectionConfig protectionCfg = ConfigManager.Protection;

            if (!protectionCfg.AllowOnlyWhitelistedOpcodes)
                return ProxyMsgResult.PassThrough;

            Type sessionType = typeof(TSession);
            bool whitelisted = false;

            List<ProtectionOpcodeDef> whitelist = null;

            if (sessionType == typeof(DownloadSession))
                whitelist = protectionCfg.DownloadProxyPacketWhitelist;
            else if (sessionType == typeof(GatewaySession))
                whitelist = protectionCfg.GatewayProxyPacketWhitelist;
            else if (sessionType == typeof(AgentSession))
                whitelist = protectionCfg.AgentProxyPacketWhitelist;
            else
            {
                Logger.Error($"Unknown session type to obtain opcode whitelist. Type {sessionType.FullName}.");
                return ProxyMsgResult.Disconnect;
            }

            whitelisted = whitelist.Any(
                    item => item.Opcode == msg.ID.Value
                );

            //The opcode is in the whitelist.
            if (whitelisted)
                return ProxyMsgResult.PassThrough;

            var sb = new StringBuilder();
            sb.AppendLine();
            sb.AppendCommentLine();

            sb.AppendLine($"[{Engine.GetType().FullName}, ServerID {Engine.RefServerID}]");
            sb.AppendLine($"User session #{session.ID} trying to abuse opcode 0x{msg.ID.Value:X}");
            sb.AppendLine($"Remote address [{session.RemoteAddress}]");
            sb.AppendLine($"Begin abuser msg dump");
#pragma warning disable CS0618 // Type or member is obsolete
            Logger.Warn(Environment.NewLine + msg.GetBytes().GetHexDump() + Environment.NewLine);
#pragma warning restore CS0618 // Type or member is obsolete
            sb.AppendLine($"End abuser msg dump");
            Logger.Warn(sb);

            //TODO: Log to DB.

            //Disconnect / report etc?
            return ProxyMsgResult.Disconnect;
        }
    }
}
