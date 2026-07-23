using System.Net.Sockets;
using NLog;
using Phoenix.Network.Extensions;
using Phoenix.Network.Protocol;
using Phoenix.Network.Protocol.Legacy;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Sessions;

namespace Phoenix.Network.Server.Sessions
{
    public class ServerNetSession : INetSession
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private readonly IGameProtocol _protocol;
        private bool _configured;
        private string _remoteAddrString;
        private Action<Message> _netEngineSendMsg;

        internal Socket Socket { get; private set; }

        internal bool IsDisconnected { get; set; }

        public int ID { get; private set; }
        public void SetID(int id) => ID = id;

        public string RemoteAddress => _remoteAddrString;
        public IGameProtocol GetProtocol() => _protocol;

        public ServerNetSession()
        {
            var security = new LegacySecurity();
            security.GenerateSecurity(true, true, true);
            _protocol = new LegacyGameProtocol(security);
        }


        internal void Configure(Socket clientSocket, Action<Message> netEngineSendMsg)
        {
            if (_configured)
                throw new InvalidOperationException("The session is already configured.");

            _remoteAddrString = clientSocket.GetRemoteAddressString();
            _netEngineSendMsg = netEngineSendMsg;

            IsDisconnected = false;
            Socket = clientSocket;

            _configured = true;
        }

        public void SendMessage(Message msg) => _netEngineSendMsg(msg);

    }
}
