using System;
using System.Net.Sockets;
using NLog;
using Phoenix.Network.Extensions;
using Phoenix.Network.Profiling;
using Phoenix.Network.Protocol;
using Phoenix.Network.Protocol.Legacy;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Sessions;

namespace Phoenix.Network.Proxy.Sessions
{
    public class ProxyNetSession : INetSession
    {
        public const int RecvBufferSize = 4096;
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();


        private readonly IGameProtocol _clientProtocol;
        private readonly IGameProtocol _remoteProtocol;
        private bool _configured;
        private string _remoteAddrString;
        private Action<ProxyEndpoint, Message> _netEngineSendMsg;
        private byte[] _clientRecvBuffer;
        private byte[] _remoteRecvBuffer;

        internal Socket ClientSocket { get; private set; }
        internal Socket RemoteSocket { get; private set; }
        public NetSessionTrafficMonitor TrafficMonitor { get; private set; }

        internal bool IsDisconnected { get; set; }
        internal bool IsFirstClientMsgReceived { get; set; }

        //Also can be made init-property.
        //INetSession.
        public int ID { get; private set; }


        public string RemoteAddress => _remoteAddrString;

        public IGameProtocol GetProtocol(ProxyEndpoint endpoint) =>
            (endpoint == ProxyEndpoint.Client) ? _clientProtocol : _remoteProtocol;

        public Socket GetSocket(ProxyEndpoint endpoint) =>
            (endpoint == ProxyEndpoint.Client) ? ClientSocket : RemoteSocket;

        public byte[] GetBuffer(ProxyEndpoint endpoint) => 
            endpoint == ProxyEndpoint.Client ? _clientRecvBuffer : _remoteRecvBuffer;

        //Client -> Remote.
        public Message LastMsgFromClient { get; set; }

        //Remote -> Client.
        public Message LastMsgFromRemote { get; set; }

        //INetSession.
        public void SetID(int id) => ID = id;

        public ProxyNetSession()
        {
            var clientSecurity = new LegacySecurity();
            var remoteSecurity = new LegacySecurity();
            clientSecurity.GenerateSecurity(blowfish: true, security_bytes: true, handshake: true);

            _clientProtocol = new LegacyGameProtocol(clientSecurity);
            _remoteProtocol = new LegacyGameProtocol(remoteSecurity);
            _clientRecvBuffer = new byte[RecvBufferSize];
            _remoteRecvBuffer = new byte[RecvBufferSize];

            TrafficMonitor = new NetSessionTrafficMonitor();
            IsFirstClientMsgReceived = false;
            LastMsgFromClient = null;
            LastMsgFromRemote = null;
        }

        //Action<dest, msg, flush>
        internal void Configure(Socket clientSocket, Socket remoteSocket, Action<ProxyEndpoint, Message> netEngineSendMsg)
        {
            if (_configured)
                throw new InvalidOperationException("The session is already configured.");

            _remoteAddrString = clientSocket.GetRemoteAddressString();
            _netEngineSendMsg = netEngineSendMsg;

            IsDisconnected = false;
            ClientSocket = clientSocket;
            RemoteSocket = remoteSocket;

            _configured = true;
        }

        public void SendMessage(ProxyEndpoint dest, Message msg) =>
            _netEngineSendMsg(dest, msg);
    }
}