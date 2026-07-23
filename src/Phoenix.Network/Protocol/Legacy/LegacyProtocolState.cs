namespace Phoenix.Network.Protocol.Legacy
{
    /*
    internal class LegacyProtocolState
    {
        private static readonly ArrayPool<byte> ByteArrayPool = ArrayPool<byte>.Shared;

        private byte[] _recvBufferPoolBytes;

        public uint ValueX;
        public uint ValueG;
        public uint ValueP;
        public uint ValueA;
        public uint ValueB;
        public uint ValueK;

        public ulong InitialBlowfishKey;
        public ulong HandshakeBlowfishKey;
        public ulong ClientKey;
        public ulong ChallengeKey;

        public bool IsServer;
        public byte SecurityFlag;
        public SecurityFlags SecurityFlags;

        public bool AcceptedHandshake;
        public bool StartedHandshake;

        public byte IdentityFlag;
        public string IdentityName;

        //Sequence & checksum initialized @ LegacySecurity as their
        //initial values are depending on internals.
        public MessageSequence Sequence;
        public MessageChecksum Checksum;

        public TransferBuffer RecvBuffer;
        public TransferBuffer CurrentBuffer;
        public List<Message> IncomingPackets;
        public List<Message> OutgoingPackets;

        public ushort MassiveCount;
        public Message MassivePacket;

        public Blowfish Blowfish;

        public LegacyProtocolState()
        {
            _recvBufferPoolBytes = ByteArrayPool.Rent(8192);

            this.ValueX = 0;
            this.ValueG = 0;
            this.ValueP = 0;
            this.ValueA = 0;
            this.ValueB = 0;
            this.ValueK = 0;
            this.InitialBlowfishKey = 0;
            this.HandshakeBlowfishKey = 0;
            this.ClientKey = 0;
            this.ChallengeKey = 0;

            this.IsServer = false;
            this.SecurityFlag = 0;
            this.SecurityFlags = new SecurityFlags();
            this.AcceptedHandshake = false;
            this.StartedHandshake = false;
            this.IdentityFlag = 0;
            this.IdentityName = "SR_Client";

            this.Sequence = null;
            this.Checksum = null;

            //NOTE: Size for transfer buffer is more like capacity.
            this.RecvBuffer = new TransferBuffer(_recvBufferPoolBytes, 0, 0, true);
            this.CurrentBuffer = null;
            this.OutgoingPackets = new List<Message>();
            this.IncomingPackets = new List<Message>();
            this.MassiveCount = 0;
            this.MassivePacket = null;
            this.Blowfish = new Blowfish();
        }


        public void Cleanup()
        {
            ByteArrayPool.Return(_recvBufferPoolBytes);

            this.IncomingPackets.ForEach(msg => msg.Dispose());
            this.OutgoingPackets.ForEach(msg => msg.Dispose());
            this.MassivePacket?.Dispose();

            this.IncomingPackets.Clear();
            this.OutgoingPackets.Clear();
        }
    }*/
}
