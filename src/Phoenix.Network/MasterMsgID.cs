using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.Network
{
    public enum MasterClientMsgType : int
    {
        AuthRequest = 0,
        PingResponse = 1,
        BroadcastMsg = 2,
    }

    public enum MasterServerMsgType : int
    {
        AuthResult = 0,
        PingRequest = 1,
        BroadcastMsg = 2
    }

    public enum MasterBroadcastMsgTargetType : int
    {
        Module = 0,
        Players = 1
    }

    public static class MasterMsgID
    {
        /// <summary>
        /// CLIENT -> SERVER 0x5030
        /// </summary>
        public static MessageID Client = new MessageID(0x5030);


        /// <summary>
        /// SERVER -> CLIENT 0x5040
        /// </summary>
        public static MessageID Server = new MessageID(0x5040);
    }
}
