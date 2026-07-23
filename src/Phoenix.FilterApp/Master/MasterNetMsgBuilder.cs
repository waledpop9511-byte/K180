using System;
using System.IO;
using Phoenix.Network;
using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.FilterApp.Master
{
    internal class MasterNetMsgBuilder
    {
        public static Message BuildAuthReqMsg(int refClientID, int versionNr, string identity, string apiKey)
        {
            var msg = new Message(MasterMsgID.Client);

            msg.Write(MasterClientMsgType.AuthRequest);
            msg.Write(refClientID);
            msg.Write(versionNr);
            msg.WriteStringASCII(identity);
            msg.WriteStringASCII(apiKey);

            return msg;
        }

        public static Message BuildPingResponseMsg()
        {
            var msg = new Message(MasterMsgID.Client);
            msg.Write(MasterClientMsgType.PingResponse);

            return msg;
        }

        public static Message BuildMsgForBroadcast(Message msg, MasterBroadcastMsgTargetType targetType, string targetModulesName)
        {
            var result = new Message(MasterMsgID.Client);

            result.Write(MasterClientMsgType.BroadcastMsg);
            result.Write(targetType);
            result.WriteStringASCII(targetModulesName);
            result.Write(msg.ID.Value);
            result.Write<byte>(msg.GetUsedMemory().Span);

            return result;
        }
    }
}
