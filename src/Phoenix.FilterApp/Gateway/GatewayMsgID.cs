using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.FilterApp.Gateway
{
    static class GatewayMsgID
    {
        #region Client -> Server
        public static class Client
        {
            #region Customs

            /// <summary>
            /// <para>CLIENT -> SERVER 0xA109</para>
            /// Player sends his hardware identity.
            /// </summary>
            public static readonly MessageID HardwareIdentity =
                new(0xA109);

            #endregion

            /// <summary>
            /// <para>CLIENT -> SERVER 0x6323</para>
            /// Player replies to captcha challenge.
            /// </summary>
            public static readonly MessageID CaptchaAnswer =
                new(0x6323);


            /// <summary>
            /// <para>CLIENT -> SERVER 0x6102</para>
            /// Client sends auth request.
            /// </summary>
            public static readonly MessageID AuthRequest =
                new(0x6102);

        }
        #endregion

        #region Server -> Client

        public static class Remote
        {
            /// <summary>
            /// <para>SERVER -> CLIENT 0xA100</para>
            /// Server reply to patch info request.
            /// </summary>
            public static readonly MessageID PatchInfoResponse =
                new(0xA100);

            /// <summary>
            /// <para>SERVER -> CLIENT</para>
            /// Server reply to article list req.
            /// </summary>
            public static readonly MessageID ArticleListResponse = 
                new MessageID(0xA104);

            /// <summary>
            /// <para>SERVER -> CLIENT 0xA102</para>
            /// Server reply to player login request.
            /// </summary>
            public static readonly MessageID LoginResponse =
                new(0xA102);


            /// <summary>
            /// <para>SERVER -> CLIENT 0x2322</para>
            /// Server sends captcha challenge to player.
            /// </summary>
            public static readonly MessageID CaptchaChallenge =
                new(0x2322);

            /// <summary>
            /// <para>SERVER -> CLIENT 0xA101</para>
            /// Server sends the server list.
            /// </summary>
            public static readonly MessageID ServerListResponse =
                new(0xA101);

            /// <summary>
            /// <para>SERVER -> CLIENT 0xA106</para>
            /// Server sends shard list response.
            /// </summary>
            public static readonly MessageID ShardListPingResponse =
                new(0xA106);
        }

        #endregion
    }
}
