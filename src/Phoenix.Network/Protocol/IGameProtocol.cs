using System;
using System.Collections.Generic;
using Phoenix.Network.Protocol.Legacy;
using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.Network.Protocol
{
    public interface IGameProtocol
    {
        public bool HasAcceptedHandshake { get; }

        public MsgDecodeResult Receive(ReadOnlyMemory<byte> data);
        public MsgDecodeResult Receive(byte[] buffer, int count);

        public MsgEncodeResult Send(Message msg);

        public Queue<Message> TransferIncoming();
        public List<KeyValuePair<TransferBuffer, Message>> TransferOutgoing();


        public void SetIdentity(string identity);

        public void Cleanup();
    }
}
