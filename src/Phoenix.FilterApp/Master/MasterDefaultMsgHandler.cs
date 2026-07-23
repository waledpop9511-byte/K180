using System;
using System.Text;
using System.Threading.Tasks;
using NLog;
using Phoenix.FilterApp.Master.Session;
using Phoenix.Network.Client;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Shared.Extensions;

namespace Phoenix.FilterApp.Master
{
    public class MasterDefaultMsgHandler<TSession> : 
        MasterNetMsgHandler
        where TSession : MasterSession, new()
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public MasterDefaultMsgHandler(MasterNetEngine engine) : base(engine)
        {

        }

        public override async Task<ClientMsgHandlerResult> ExecuteAsync(MasterSession session, Message msg)
        {
            //TODO: Possibly, check master module identity.
            if(msg.ID == 0x2001)
            {
                return ClientMsgHandlerResult.Handled;
                //string moduleName = msg.ReadStringASCII();
            }
            var sb = new StringBuilder();
            sb.AppendLine();
            sb.AppendCommentLine();

            sb.AppendLine($"[{Engine.GetType().FullName}, ServerID {Engine.RefEngineID}]");
            sb.AppendLine($"User session #{session.ID} trying to abuse opcode 0x{msg.ID.Value:X}");
            sb.AppendLine($"Remote address [{session.RemoteAddress}]");
            sb.AppendLine($"Begin msg dump");
#pragma warning disable CS0618 // Type or member is obsolete
            Logger.Warn(Environment.NewLine + msg.GetBytes().GetHexDump() + Environment.NewLine);
#pragma warning restore CS0618 // Type or member is obsolete
            sb.AppendLine($"End msg dump");
            Logger.Warn(sb);


            return ClientMsgHandlerResult.Handled;
        }
    }
}
