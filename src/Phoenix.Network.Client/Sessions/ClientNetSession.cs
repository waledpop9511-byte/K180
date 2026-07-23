using System;
using System.Net.Sockets;
using Phoenix.Network.Extensions;
using Phoenix.Network.Protocol;
using Phoenix.Network.Protocol.Legacy;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Sessions;

namespace Phoenix.Network.Client.Sessions
{
    public class ClientNetSession : INetSession
    { 

        private bool _configured;
     
        private Action<Message> _netEngineSendMsg;

        internal IGameProtocol Protocol { get; private set; }
        internal Socket Socket { get; private set; }

        //NOTE: May want to make this atomic.
        public bool IsDisconnected { get; internal set; }
        public bool IsConnected { get; internal set; }

        public ClientNetSession()
        {
            _configured = false;
            _netEngineSendMsg = null;
            var security = new LegacySecurity();
            Protocol = new LegacyGameProtocol(security);
            Socket = default;
            IsDisconnected = false;
            IsConnected = false;
        }

        #region INetSession

        public int ID { get; private set; }

        public void SetID(int id) => ID = id;

        public string RemoteAddress => this.Socket.GetRemoteAddressString();

        #endregion

        internal void Configure(Socket socket, Action<Message> netEngineSendMsg, string identity)
        {
            if (_configured)
                throw new InvalidOperationException("The session is already configured.");

            _netEngineSendMsg = netEngineSendMsg;

            Protocol.SetIdentity(identity);
            Socket = socket;
            IsDisconnected = false;

            _configured = true;
        }

        public void SendMessage(Message msg) => _netEngineSendMsg?.Invoke(msg);
    }
}
