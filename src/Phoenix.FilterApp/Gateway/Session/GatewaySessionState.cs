using Phoenix.Network.Sessions;

namespace Phoenix.FilterApp.Gateway.Session
{
    public class GatewayAuthInfo
    {
        public byte Locale;
        public string Username;
        public string Password;
        public ushort ShardID;
    }


    public class GatewaySessionState : INetSessionState
    {
        //Put any session state variables here.
        public string Hwid;
        public GatewayAuthInfo AuthInfo;
        public bool IsAuthInfoValid;
        public bool IsPinVerified;


        public GatewaySessionState()
        {
            Hwid = string.Empty;
            AuthInfo = new GatewayAuthInfo();
            IsAuthInfoValid = false;
            IsPinVerified = false;
        }
    }
}
