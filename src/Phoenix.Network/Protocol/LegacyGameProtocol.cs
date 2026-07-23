using System;
using System.Collections.Generic;
using System.IO;
using NLog;
using Phoenix.Network.Protocol.Legacy;
using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.Network.Protocol
{
    public enum MsgDecodeResult
    {
        Success,
        Error
    }

    public enum MsgEncodeResult
    {
        Success,
        Error
    }

    public class LegacyGameProtocol : IGameProtocol
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private readonly LegacySecurity _security;
        public bool HasAcceptedHandshake => _security.HasAcceptedHandshake;

        public LegacyGameProtocol(LegacySecurity security)
        {
            _security = security;
        }

        public MsgDecodeResult Receive(ReadOnlyMemory<byte> data)
        {
            try
            {
                byte[] bytes = data.ToArray();
                _security.Recv(bytes, 0, bytes.Length);
            }
            catch (Exception ex)
            {
                Logger.Warn("Exception occoured on msg decode, ex " + ex.ToString());
            }
            return MsgDecodeResult.Success;
        }

        public MsgDecodeResult Receive(byte[] buffer, int count)
        {
            try
            {
                _security.Recv(buffer, 0, count);
            }
            catch(Exception ex)
            {
                Logger.Warn("Exception occoured on msg decode, (raw args) ex " + ex.ToString());
            }

            return MsgDecodeResult.Success;
        }

        public MsgEncodeResult Send(Message msg)
        {
            try
            {
                msg.Seek(0, SeekOrigin.Begin);
                _security.Send(msg);
            }
            catch (Exception ex)
            {
                Logger.Warn("Exception occoured on msg encode, ex " + ex.ToString());
            }

            return MsgEncodeResult.Success;
        }

        public Queue<Message> TransferIncoming() => _security.TransferIncoming();

        public List<KeyValuePair<TransferBuffer, Message>> TransferOutgoing() =>
            _security.TransferOutgoing() ?? new();

        //Flag 0 -> Machine to Machine, Flag 1 -> Module to Module
        public void SetIdentity(string identity) => _security.ChangeIdentity(identity, 1);

        public void Cleanup() => _security.Cleanup();


    }
}
