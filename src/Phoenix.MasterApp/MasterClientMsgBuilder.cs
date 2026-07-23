using Phoenix.Network;
using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.MasterApp
{
    internal class MasterClientMsgBuilder
    {
        public static Message BuildAuthResponseMsg(bool success, string descMsg = "<None>")
        {
            var msg = new Message(MasterMsgID.Server);
            msg.Write(MasterServerMsgType.AuthResult);

            msg.Write(success);

            if(!success)
                msg.WriteStringASCII(descMsg);

            return msg;
        }

        public static Message BuildPingRequestMsg()
        {
            var msg = new Message(MasterMsgID.Server);
            msg.Write(MasterServerMsgType.PingRequest);
            return msg;
        }

        public static Message BuildBroadcastMsgForClient(MasterBroadcastMsgTargetType targetType, MessageID innerMsgID, Span<byte> innerData)
        {
            //Build & second final msg to target master client sessions.
            var msg = new Message(MasterMsgID.Server);

            msg.Write(MasterServerMsgType.BroadcastMsg);
            msg.Write(targetType);
            msg.Write(innerMsgID);
            msg.Write<byte>(innerData);

            return msg;
        }

    }
}
