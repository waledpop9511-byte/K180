using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Runtime.InteropServices;
using NLog;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Security.DiffieHellman;
using Phoenix.Shared.Extensions;
using Phoenix.Shared.Security.Cryptography;

namespace Phoenix.Network.Protocol.Legacy
{
    public class LegacySecurity
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        #region SecurityFlags
        // Security flags container
        [StructLayout(LayoutKind.Explicit, Size = 8, CharSet = CharSet.Ansi)]
        class SecurityFlags
        {
            [FieldOffset(0)]
            public byte none;
            [FieldOffset(1)]
            public byte blowfish;
            [FieldOffset(2)]
            public byte security_bytes;
            [FieldOffset(3)]
            public byte handshake;
            [FieldOffset(4)]
            public byte handshake_response;
            [FieldOffset(5)]
            public byte _6;
            [FieldOffset(6)]
            public byte _7;
            [FieldOffset(7)]
            public byte _8;
        }

        private static readonly Random Random = new();

        static SecurityFlags CopySecurityFlags(SecurityFlags flags)
        {
            SecurityFlags copy = new();
            copy.none = flags.none;
            copy.blowfish = flags.blowfish;
            copy.security_bytes = flags.security_bytes;
            copy.handshake = flags.handshake;
            copy.handshake_response = flags.handshake_response;
            copy._6 = flags._6;
            copy._7 = flags._7;
            copy._8 = flags._8;
            return copy;
        }

        // Returns a byte from a SecurityFlags object.
        static byte FromSecurityFlags(SecurityFlags flags)
        {
            return (byte)(flags.none | flags.blowfish << 1 | flags.security_bytes << 2 | flags.handshake << 3 | flags.handshake_response << 4 | flags._6 << 5 | flags._7 << 6 | flags._8 << 7);
        }

        // Returns a SecurityFlags object from a byte.
        static SecurityFlags ToSecurityFlags(byte value)
        {
            SecurityFlags flags = new();
            flags.none = (byte)(value & 1);
            value >>= 1;
            flags.blowfish = (byte)(value & 1);
            value >>= 1;
            flags.security_bytes = (byte)(value & 1);
            value >>= 1;
            flags.handshake = (byte)(value & 1);
            value >>= 1;
            flags.handshake_response = (byte)(value & 1);
            value >>= 1;
            flags._6 = (byte)(value & 1);
            value >>= 1;
            flags._7 = (byte)(value & 1);
            value >>= 1;
            flags._8 = (byte)(value & 1);
            value >>= 1;
            return flags;
        }
        #endregion

        #region WIN32_Helper_Functions

        static ulong MAKELONGLONG_(uint a, uint b)
        {
            ulong a_ = a;
            ulong b_ = b;
            return (b_ << 32) | a_;
        }

        static ushort LOWORD_(uint a)
        {
            return (ushort)(a & 0xFFFF);
        }


        static byte LOBYTE_(ushort a)
        {
            return (byte)(a & 0xFF);
        }

        #endregion

        uint m_value_x;
        uint m_value_g;
        uint m_value_p;
        uint m_value_A;
        uint m_value_B;
        uint m_value_K;
        ulong m_initial_blowfish_key;
        ulong m_handshake_blowfish_key;
        ulong m_client_key;
        ulong m_challenge_key;

        bool m_is_server;
        byte m_security_flag;
        SecurityFlags m_security_flags;
        bool m_accepted_handshake;
        bool m_started_handshake;
        byte m_identity_flag;
        String m_identity_name;

        Queue<Message> m_incoming_packets;
        readonly LinkedList<Message> m_outgoing_packets;
        readonly List<ushort> m_enc_opcodes;
        readonly Blowfish m_blowfish;
        readonly TransferBuffer m_recv_buffer;
        TransferBuffer m_current_buffer;

        ushort m_massive_count;
        Message m_massive_packet;
        readonly object m_class_lock;

        //Update 

        private MessageSequence _sequence;
        private MessageChecksum _checksum;

        #region CoreSecurityFunction

        // Helper function used in the handshake (Func_X_2)
        void KeyTransformValue(ref ulong val, uint key, byte key_byte)
        {
            Span<byte> buffer = BitConverter.GetBytes(val);
            KeyExchange.KeyTransformValue(buffer, key, key_byte);
            val = BitConverter.ToUInt64(buffer);
        }

        #endregion

        public bool HasAcceptedHandshake => m_accepted_handshake;

        #region ExtendedSecurityFunctions

        //ServerMessageProtocol.Initialize() ?
        void GenerateSecurity(SecurityFlags flags)
        {
            m_security_flag = FromSecurityFlags(flags);
            m_security_flags = flags;
            m_is_server = true;

            Message response = new(0x5000);

            response.Write<byte>(m_security_flag);

            if (m_security_flags.blowfish == 1)
            {
                m_initial_blowfish_key = Random.NextUInt64();

                m_blowfish.Initialize(BitConverter.GetBytes(m_initial_blowfish_key));

                response.Write<UInt64>(m_initial_blowfish_key);
            }

            if (m_security_flags.security_bytes == 1)
            {
                byte sequenceSeed = Random.NextByte();
                _sequence = new MessageSequence(sequenceSeed);

                byte crcSeed = Random.NextByte();
                _checksum = new MessageChecksum(crcSeed);

                response.Write<UInt32>(sequenceSeed);
                response.Write<UInt32>(crcSeed);
            }

            if (m_security_flags.handshake == 1)
            {
                m_handshake_blowfish_key = Random.NextUInt64();
                m_value_x = Random.NextUInt32() & 0x7FFFFFFF;
                m_value_g = Random.NextUInt32() & 0x7FFFFFFF;
                m_value_p = Random.NextUInt32() & 0x7FFFFFFF;
                m_value_A = KeyExchange.G_pow_X_mod_P(m_value_p, m_value_x, m_value_g);

                response.Write<UInt64>(m_handshake_blowfish_key);
                response.Write<UInt32>(m_value_g);
                response.Write<UInt32>(m_value_p);
                response.Write<UInt32>(m_value_A);
            }

            m_outgoing_packets.AddLast(response);
        }

        void Handshake(ushort packet_opcode, PacketReader packet_data, bool packet_encrypted)
        {
            if (packet_encrypted)
            {
                throw (new Exception("[SecurityAPI::Handshake] Received an illogical (encrypted) handshake packet."));
            }

            if (m_is_server)
            {
                // If this object does not need a handshake
                if (m_security_flags.handshake == 0)
                {
                    // Client should only accept it then
                    if (packet_opcode == 0x9000)
                    {
                        if (m_accepted_handshake)
                        {
                            throw (new Exception("[SecurityAPI::Handshake] Received an illogical handshake packet (duplicate 0x9000)."));
                        }
                        m_accepted_handshake = true; // Otherwise, all good here
                        return;
                    }
                    // Client should not send any 0x5000s!
                    else if (packet_opcode == 0x5000)
                    {
                        throw (new Exception("[SecurityAPI::Handshake] Received an illogical handshake packet (0x5000 with no handshake)."));
                    }
                    // Programmer made a mistake in calling this function
                    else
                    {
                        throw (new Exception("[SecurityAPI::Handshake] Received an illogical handshake packet (programmer error)."));
                    }
                }
                else
                {
                    // Client accepts the handshake
                    if (packet_opcode == 0x9000)
                    {
                        // Can't accept it before it's started!
                        if (!m_started_handshake)
                        {
                            throw (new Exception("[SecurityAPI::Handshake] Received an illogical handshake packet (out of order 0x9000)."));
                        }
                        if (m_accepted_handshake) // Client error
                        {
                            throw (new Exception("[SecurityAPI::Handshake] Received an illogical handshake packet (duplicate 0x9000)."));
                        }
                        // Otherwise, all good here
                        m_accepted_handshake = true;
                        return;
                    }
                    // Client sends a handshake response
                    else if (packet_opcode == 0x5000)
                    {
                        if (m_started_handshake) // Client error
                        {
                            throw (new Exception("[SecurityAPI::Handshake] Received an illogical handshake packet (duplicate 0x5000)."));
                        }
                        m_started_handshake = true;
                    }
                    // Programmer made a mistake in calling this function
                    else
                    {
                        throw (new Exception("[SecurityAPI::Handshake] Received an illogical handshake packet (programmer error)."));
                    }
                }

                ulong key_array = 0;
                byte[] tmp_bytes;

                m_value_B = packet_data.ReadUInt32();
                m_client_key = packet_data.ReadUInt64();

                m_value_K = KeyExchange.G_pow_X_mod_P(m_value_p, m_value_x, m_value_B);

                //CalculateKey (& 0x03)
                key_array = MAKELONGLONG_(m_value_A, m_value_B);
                KeyTransformValue(ref key_array, m_value_K, (byte)(LOBYTE_(LOWORD_(m_value_K)) & 0x03));
                m_blowfish.Initialize(BitConverter.GetBytes(key_array));

                tmp_bytes = m_blowfish.Decode(BitConverter.GetBytes(m_client_key));
                m_client_key = BitConverter.ToUInt64(tmp_bytes, 0);

                //CalculateChallenge (& 0x07)
                key_array = MAKELONGLONG_(m_value_B, m_value_A);
                KeyTransformValue(ref key_array, m_value_K, (byte)(LOBYTE_(LOWORD_(m_value_B)) & 0x07));
                if (m_client_key != key_array)
                {
                    throw (new Exception("[SecurityAPI::Handshake] Client signature error."));
                }

                //CalculateKey (& 0x03)
                key_array = MAKELONGLONG_(m_value_A, m_value_B);
                KeyTransformValue(ref key_array, m_value_K, (byte)(LOBYTE_(LOWORD_(m_value_K)) & 0x03));
                m_blowfish.Initialize(BitConverter.GetBytes(key_array));

                //CalculateChallenge (& 0x07)
                m_challenge_key = MAKELONGLONG_(m_value_A, m_value_B);
                KeyTransformValue(ref m_challenge_key, m_value_K, (byte)(LOBYTE_(LOWORD_(m_value_A)) & 0x07));
                tmp_bytes = m_blowfish.Encode(BitConverter.GetBytes(m_challenge_key));
                m_challenge_key = BitConverter.ToUInt64(tmp_bytes, 0);

                KeyTransformValue(ref m_handshake_blowfish_key, m_value_K, 0x3);
                m_blowfish.Initialize(BitConverter.GetBytes(m_handshake_blowfish_key));

                SecurityFlags tmp_flags = new();
                tmp_flags.handshake_response = 1;
                byte tmp_flag = FromSecurityFlags(tmp_flags);

                Message response = new(0x5000);
                response.Write<byte>(tmp_flag);
                response.Write<UInt64>(m_challenge_key);
                m_outgoing_packets.AddLast(response);
            }
            else
            {
                if (packet_opcode != 0x5000)
                {
                    throw (new Exception("[SecurityAPI::Handshake] Received an illogical handshake packet (programmer error)."));
                }

                byte flag = packet_data.ReadByte();

                SecurityFlags flags = ToSecurityFlags(flag);

                if (m_security_flag == 0)
                {
                    m_security_flag = flag;
                    m_security_flags = flags;
                }

                //ClientMessageProtocol?
                if (flags.blowfish == 1)
                {
                    m_initial_blowfish_key = packet_data.ReadUInt64();
                    m_blowfish.Initialize(BitConverter.GetBytes(m_initial_blowfish_key));
                }

                if (flags.security_bytes == 1)
                {
                    _sequence = new MessageSequence(packet_data.ReadUInt32());
                    _checksum = new MessageChecksum(packet_data.ReadUInt32());
                }

                if (flags.handshake == 1)
                {
                    m_handshake_blowfish_key = packet_data.ReadUInt64();
                    m_value_g = packet_data.ReadUInt32();
                    m_value_p = packet_data.ReadUInt32();
                    m_value_A = packet_data.ReadUInt32();

                    m_value_x = Random.NextUInt32() & 0x7FFFFFFF;

                    m_value_B = KeyExchange.G_pow_X_mod_P(m_value_p, m_value_x, m_value_g);
                    m_value_K = KeyExchange.G_pow_X_mod_P(m_value_p, m_value_x, m_value_A);

                    ulong key_array = MAKELONGLONG_(m_value_A, m_value_B);
                    KeyTransformValue(ref key_array, m_value_K, (byte)(LOBYTE_(LOWORD_(m_value_K)) & 0x03));
                    m_blowfish.Initialize(BitConverter.GetBytes(key_array));

                    m_client_key = MAKELONGLONG_(m_value_B, m_value_A);
                    KeyTransformValue(ref m_client_key, m_value_K, (byte)(LOBYTE_(LOWORD_(m_value_B)) & 0x07));
                    byte[] tmp_bytes = m_blowfish.Encode(BitConverter.GetBytes(m_client_key));
                    m_client_key = BitConverter.ToUInt64(tmp_bytes, 0);
                }

                if (flags.handshake_response == 1)
                {
                    m_challenge_key = packet_data.ReadUInt64();

                    ulong expected_challenge_key = MAKELONGLONG_(m_value_A, m_value_B);
                    KeyTransformValue(ref expected_challenge_key, m_value_K, (byte)(LOBYTE_(LOWORD_(m_value_A)) & 0x07));
                    byte[] tmp_bytes = m_blowfish.Encode(BitConverter.GetBytes(expected_challenge_key));
                    expected_challenge_key = BitConverter.ToUInt64(tmp_bytes, 0);

                    if (m_challenge_key != expected_challenge_key)
                    {
                        throw (new Exception("[SecurityAPI::Handshake] Server signature error."));
                    }

                    KeyTransformValue(ref m_handshake_blowfish_key, m_value_K, 0x3);
                    m_blowfish.Initialize(BitConverter.GetBytes(m_handshake_blowfish_key));
                }

                // Generate the outgoing packet now
                if (flags.handshake == 1 && flags.handshake_response == 0)
                {
                    // Check to see if we already started a handshake
                    if (m_started_handshake || m_accepted_handshake)
                    {
                        throw (new Exception("[SecurityAPI::Handshake] Received an illogical handshake packet (duplicate 0x5000)."));
                    }

                    // Handshake challenge
                    Message response = new(0x5000);
                    response.Write<UInt32>(m_value_B);
                    response.Write<UInt64>(m_client_key);
                    m_outgoing_packets.AddFirst(response);
  
                    // The handshake has started
                    m_started_handshake = true;
                }
                else
                {
                    // Check to see if we already accepted a handshake
                    if (m_accepted_handshake)
                        throw (new Exception("[SecurityAPI::Handshake] Received an illogical handshake packet (duplicate 0x5000)."));

                    // Handshake accepted
                    Message response1 = new(0x9000);

                    // Identify
                    Message response2 = new(0x2001, true, false);
                    response2.WriteStringASCII(m_identity_name);
                    response2.Write<byte>(m_identity_flag);

                    // Insert at the front, we want 0x9000 first, then 0x2001
                    m_outgoing_packets.AddFirst(response2);
                    m_outgoing_packets.AddFirst(response1);

                    // Mark the handshake as accepted now
                    m_started_handshake = true;
                    m_accepted_handshake = true;
                }
            }
        }

        byte[] FormatPacket(ushort opcode, byte[] data, bool encrypted)
        {
            // Sanity check
            if (data.Length >= 0x8000)
            {
                throw (new Exception("[SecurityAPI::FormatPacket] Payload is too large!"));
            }

            ushort data_length = (ushort)data.Length;

            // Add the packet header to the start of the data
            using PacketWriter writer = new();
            writer.Write(data_length); // packet size
            writer.Write(opcode); // packet opcode
            writer.Write((ushort)0); // packet security bytes
            writer.Write(data);
            writer.Flush();

            // Determine if we need to mark the packet size as encrypted
            if (encrypted && (m_security_flags.blowfish == 1 || (m_security_flags.security_bytes == 1 && m_security_flags.blowfish == 0)))
            {
                long seek_index = writer.BaseStream.Seek(0, SeekOrigin.Current);

                ushort packet_size = (ushort)(data_length | 0x8000);

                writer.BaseStream.Seek(0, SeekOrigin.Begin);
                writer.Write(packet_size);
                writer.Flush();

                writer.BaseStream.Seek(seek_index, SeekOrigin.Begin);
            }

            // Only need to stamp bytes if this is a clientless object
            // ClientMessageProtocol - Sign(Message msg)
            if (m_is_server == false && m_security_flags.security_bytes == 1)
            {
                long seek_index = writer.BaseStream.Seek(0, SeekOrigin.Current);

                byte sb1 = _sequence.Next();
                writer.BaseStream.Seek(4, SeekOrigin.Begin);
                writer.Write(sb1);
                writer.Flush();

                byte sb2 = _checksum.Compute(writer.GetBytes());
                writer.BaseStream.Seek(5, SeekOrigin.Begin);
                writer.Write(sb2);
                writer.Flush();

                writer.BaseStream.Seek(seek_index, SeekOrigin.Begin);
            }

            // If the packet should be physically encrypted, return an encrypted version of it
            if (encrypted && m_security_flags.blowfish == 1)
            {
                byte[] raw_data = writer.GetBytes();
                byte[] encrypted_data = m_blowfish.Encode(raw_data, 2, raw_data.Length - 2);

                writer.BaseStream.Seek(2, SeekOrigin.Begin);

                writer.Write(encrypted_data);
                writer.Flush();
            }
            else
            {
                // Determine if we need to unmark the packet size from being encrypted but not physically encrypted
                if (encrypted && (m_security_flags.security_bytes == 1 && m_security_flags.blowfish == 0))
                {
                    long seek_index = writer.BaseStream.Seek(0, SeekOrigin.Current);

                    writer.BaseStream.Seek(0, SeekOrigin.Begin);
                    writer.Write(data_length);
                    writer.Flush();

                    writer.BaseStream.Seek(seek_index, SeekOrigin.Begin);
                }
            }

            // Return the final data
            return writer.GetBytes();
        }

        bool HasPacketToSend()
        {
            // No packets, easy case
            if (m_outgoing_packets.Count == 0)
            {
                return false;
            }

            // If we have packets and have accepted the handshake, we can send whenever,
            // so return true.
            if (m_accepted_handshake)
            {
                return true;
            }

            // Otherwise, check to see if we have pending handshake packets to send
            Message packet = m_outgoing_packets.First.Value;
            if (packet.ID.Value == 0x5000 || packet.ID.Value == 0x9000)
            {
                return true;
            }

            // If we get here, we have out of order packets that cannot be sent yet.
            return false;
        }

        KeyValuePair<TransferBuffer, Message> GetPacketToSend()
        {
            if (m_outgoing_packets.Count == 0)
            {
                throw (new Exception("[SecurityAPI::GetPacketToSend] No packets are avaliable to send."));
            }

            Message packet = m_outgoing_packets.First.Value;
            m_outgoing_packets.RemoveFirst();

            if (packet.Massive)
            {
                ushort parts = 0;

                using PacketWriter final = new();
                using PacketWriter final_data = new();

                byte[] input_data = packet.GetBytes();

                TransferBuffer workspace = new(4089, 0, input_data.Length);

                while (workspace.Size > 0)
                {
                    using PacketWriter part_data = new();

                    //workspace.Size = 0 ?!
                    int cur_size = workspace.Size > 4089 ? 4089 : workspace.Size; // Max buffer size is 4kb for the client

                    part_data.Write((byte)0); // Data flag

                    part_data.Write(input_data, workspace.Offset, cur_size);

                    workspace.Offset += cur_size;
                    workspace.Size -= cur_size; // Update the size

                    final_data.Write(FormatPacket(0x600D, part_data.GetBytes(), false));

                    ++parts; // Track how many parts there are
                }

                // Write the final header packet to the front of the packet
                using PacketWriter final_header = new();
                final_header.Write((byte)1); // Header flag
                final_header.Write(parts);
                final_header.Write(packet.ID.Value);
                final.Write(FormatPacket(0x600D, final_header.GetBytes(), false));

                // Finish the large packet of all the data
                final.Write(final_data.GetBytes());

                // Return the collated data
                byte[] raw_bytes = final.GetBytes();
                packet.Lock();
                return new KeyValuePair<TransferBuffer, Message>(new TransferBuffer(raw_bytes, 0, raw_bytes.Length, true), packet);
            }
            else
            {
                bool encrypted = packet.Encrypted;
                //ClientMessageProtocol.
                if (!m_is_server)
                {
                    if (m_enc_opcodes.Contains(packet.ID.Value))
                    {
                        encrypted = true;
                    }
                }
                byte[] raw_bytes = FormatPacket(packet.ID.Value, packet.GetBytes(), encrypted);
                packet.Lock();
                return new KeyValuePair<TransferBuffer, Message>(new TransferBuffer(raw_bytes, 0, raw_bytes.Length, true), packet);
            }
        }
        #endregion

        // Default constructor
        public LegacySecurity()
        {
            m_value_x = 0;
            m_value_g = 0;
            m_value_p = 0;
            m_value_A = 0;
            m_value_B = 0;
            m_value_K = 0;
            m_initial_blowfish_key = 0;
            m_handshake_blowfish_key = 0;
            m_client_key = 0;
            m_challenge_key = 0;

            m_is_server = false;
            m_security_flag = 0;
            m_security_flags = new SecurityFlags();
            m_accepted_handshake = false;
            m_started_handshake = false;
            m_identity_flag = 0;
            m_identity_name = "SR_Client";

            m_outgoing_packets = new LinkedList<Message>();
            m_incoming_packets = new Queue<Message>();

            m_enc_opcodes = new List<ushort>();
            m_enc_opcodes.Add(0x2001);
            m_enc_opcodes.Add(0x6100);
            m_enc_opcodes.Add(0x6101);
            m_enc_opcodes.Add(0x6102);
            m_enc_opcodes.Add(0x6103);
            m_enc_opcodes.Add(0x6107);

            m_blowfish = new Blowfish();

            m_recv_buffer = new TransferBuffer(4096); // must be at minimal 2 bytes!
            m_current_buffer = null;

            m_massive_count = 0;
            m_massive_packet = null;

            m_class_lock = new object();
            _checksum = null;
        }

        // Changes the 0x2001 identify packet data that will be sent out by
        // this security object.
        public void ChangeIdentity(string name, byte flag)
        {
            lock (m_class_lock)
            {
                m_identity_name = name;
                m_identity_flag = flag;
            }
        }

        // Generates the security settings. This should only be called if the security object
        // is being used to process an incoming connection's data (server).
        public void GenerateSecurity(bool blowfish, bool security_bytes, bool handshake)
        {
            lock (m_class_lock)
            {
                SecurityFlags flags = new();
                if (blowfish)
                {
                    flags.none = 0;
                    flags.blowfish = 1;
                }
                if (security_bytes)
                {
                    flags.none = 0;
                    flags.security_bytes = 1;
                }
                if (handshake)
                {
                    flags.none = 0;
                    flags.handshake = 1;
                }
                if (!blowfish && !security_bytes && !handshake)
                {
                    flags.none = 1;
                }
                GenerateSecurity(flags);
            }
        }

        // Adds an encrypted opcode to the API. Any opcodes registered here will automatically
        // be encrypted as needed. Users should add the current Item Use opcode if they will be
        // mixing security modes.
        public void AddEncryptedOpcode(ushort opcode)
        {
            lock (m_class_lock)
            {
                if (m_enc_opcodes.Contains(opcode) == false)
                {
                    m_enc_opcodes.Add(opcode);
                }
            }
        }

        // Queues a packet for processing to be sent. The data is simply formatted and processed during
        // the next call to TransferOutgoing.
        public void Send(Message packet)
        {
            if (packet.ID.Value == 0x5000 || packet.ID.Value == 0x9000)
            {
                throw (new Exception("[SecurityAPI::Send] Handshake packets cannot be sent through this function."));
            }
            lock (m_class_lock)
            {
                m_outgoing_packets.AddLast(packet);
            }
        }

        // Transfers raw incoming data into the security object. Call TransferIncoming to
        // obtain a list of ready to process packets.
        public void Recv(byte[] buffer, int offset, int length)
        {
            Recv(new TransferBuffer(buffer, offset, length, true));
        }

        // Transfers raw incoming data into the security object. Call TransferIncoming to
        // obtain a list of ready to process packets.
        public void Recv(TransferBuffer raw_buffer)
        {
            List<TransferBuffer> incoming_buffers_tmp = new();
            lock (m_class_lock)
            {
                int length = raw_buffer.Size - raw_buffer.Offset;
                int index = 0;
                while (length > 0)
                {
                    int max_length = length;
                    int calc_length = m_recv_buffer.Buffer.Length - m_recv_buffer.Size;

                    if (max_length > calc_length)
                    {
                        max_length = calc_length;
                    }
                    length -= max_length;

                    Buffer.BlockCopy(raw_buffer.Buffer, raw_buffer.Offset + index, m_recv_buffer.Buffer, m_recv_buffer.Size, max_length);

                    m_recv_buffer.Size += max_length;
                    index += max_length;

                    // Loop while we have data to process
                    while (m_recv_buffer.Size > 0)
                    {
                        // If we do not have a current packet object, try to allocate one.
                        if (m_current_buffer == null)
                        {
                            // We need at least two bytes to allocate a packet.
                            if (m_recv_buffer.Size < 2)
                            {
                                break;
                            }

                            // Calculate the packet size.
                            int packet_size = m_recv_buffer.Buffer[1] << 8 | m_recv_buffer.Buffer[0];

                            // Check to see if this packet is encrypted.
                            if ((packet_size & 0x8000) > 0)
                            {
                                // If so, calculate the total payload size.
                                packet_size &= 0x7FFF; // Mask off the encryption.
                                if (m_security_flags.blowfish == 1)
                                {
                                    packet_size = 2 + m_blowfish.GetOutputLength(packet_size + 4);
                                }
                                else
                                {
                                    packet_size += 6;
                                }
                            }
                            else
                            {
                                // The packet is unencrypted. The final size is simply
                                // header size + payload size.
                                packet_size += 6;
                            }

                            // Allocate the final buffer the packet will be written to
                            m_current_buffer = new TransferBuffer(packet_size, 0, packet_size);
                        }

                        // Calculate how many bytes are left to receive in the packet.
                        int max_copy_count = m_current_buffer.Size - m_current_buffer.Offset;

                        // If we need more bytes than we currently have, update the size.
                        if (max_copy_count > m_recv_buffer.Size)
                        {
                            max_copy_count = m_recv_buffer.Size;
                        }

                        // Copy the buffer data to the packet buffer
                        Buffer.BlockCopy(m_recv_buffer.Buffer, 0, m_current_buffer.Buffer, m_current_buffer.Offset, max_copy_count);

                        // Update how many bytes we now have
                        m_current_buffer.Offset += max_copy_count;
                        m_recv_buffer.Size -= max_copy_count;

                        // If there is data remaining in the buffer, copy it over the data
                        // we just removed (sliding buffer).
                        if (m_recv_buffer.Size > 0)
                        {
                            Buffer.BlockCopy(m_recv_buffer.Buffer, max_copy_count, m_recv_buffer.Buffer, 0, m_recv_buffer.Size);
                        }

                        // Check to see if the current packet is now complete.
                        if (m_current_buffer.Size == m_current_buffer.Offset)
                        {
                            // If so, dispatch it to the manager class for processing by the system.
                            m_current_buffer.Offset = 0;
                            incoming_buffers_tmp.Add(m_current_buffer);

                            // Set the current packet to null so we can process the next packet
                            // in the stream.
                            m_current_buffer = null;
                        }
                        else
                        {
                            // Otherwise, we are done with this loop, since we need more
                            // data for the current packet.
                            break;
                        }
                    }
                }

                if (incoming_buffers_tmp.Count > 0)
                {
                    foreach (TransferBuffer buffer in incoming_buffers_tmp)
                    {
                        bool packet_encrypted = false;

                        int packet_size = buffer.Buffer[1] << 8 | buffer.Buffer[0];
                        if ((packet_size & 0x8000) > 0)
                        {
                            if (m_security_flags.blowfish == 1)
                            {
                                packet_size &= 0x7FFF;
                                packet_encrypted = true;
                            }
                            else
                            {
                                packet_size &= 0x7FFF;
                            }
                        }

                        if (packet_encrypted)
                        {
                            //Decrypt everything after size.
                            byte[] decrypted = m_blowfish.Decode(buffer.Buffer, 2, buffer.Size - 2);
                            byte[] new_buffer = new byte[6 + packet_size];
                            Buffer.BlockCopy(BitConverter.GetBytes((ushort)packet_size), 0, new_buffer, 0, 2);
                            Buffer.BlockCopy(decrypted, 0, new_buffer, 2, 4 + packet_size);
                            buffer.Buffer = null;
                            buffer.Buffer = new_buffer;
                        }

                        using PacketReader packet_data = new(buffer.Buffer);
                        packet_size = packet_data.ReadUInt16();
                        ushort packet_opcode = packet_data.ReadUInt16();
                        byte packet_security_count = packet_data.ReadByte();
                        byte packet_security_crc = packet_data.ReadByte();

                        // Client object whose bytes the server might need to verify
                        // ServerMessageProtocol
                        if (m_is_server)
                        {
                            if (m_security_flags.security_bytes == 1)
                            {
                                //ServerMessageProtocol - ValidateSignature
                                byte expected_count = _sequence.Next();
                                expected_count = _sequence.Next();

                                if (packet_security_count != expected_count)
                                {
                                    //Logger.Warn("Count byte mismatch, ignore.");
                                    //throw (new Exception("[SecurityAPI::Recv] Count byte mismatch."));
                                }

                                if (packet_encrypted || (m_security_flags.security_bytes == 1 && m_security_flags.blowfish == 0))
                                {
                                    if (packet_encrypted || m_enc_opcodes.Contains(packet_opcode))
                                    {
                                        packet_size |= 0x8000;
                                        Buffer.BlockCopy(BitConverter.GetBytes((ushort)packet_size), 0, buffer.Buffer, 0, 2);
                                    }
                                }

                                buffer.Buffer[5] = 0;

                                byte expected_crc = _checksum.Compute(buffer.Buffer);
                                expected_crc = 5;
                                if (packet_security_crc != expected_crc)
                                {
                                    //Logger.Warn("CRC mismatch, ignore.");
                                    //throw (new Exception("[SecurityAPI::Recv] CRC byte mismatch."));
                                }

                                buffer.Buffer[4] = 0;

                                if (packet_encrypted || (m_security_flags.security_bytes == 1 && m_security_flags.blowfish == 0))
                                {
                                    if (packet_encrypted || m_enc_opcodes.Contains(packet_opcode))
                                    {
                                        packet_size &= 0x7FFF;
                                        Buffer.BlockCopy(BitConverter.GetBytes((ushort)packet_size), 0, buffer.Buffer, 0, 2);
                                    }
                                }
                            }
                        }

                        //Server object, !m_client_security
                        if (packet_opcode == 0x5000 || packet_opcode == 0x9000) // New logic processing!
                        {
                            Handshake(packet_opcode, packet_data, packet_encrypted);

                            // Pass the handshake packets to the user so they can at least see them.
                            // They do not need to actually do anything with them. This was added to
                            // help debugging and make output logs complete.

                            Message packet = new(packet_opcode, packet_encrypted, false, buffer.Buffer, 6, packet_size);
#pragma warning disable CS0618 // Type or member is obsolete
                            packet.Lock();
#pragma warning restore CS0618 // Type or member is obsolete
                            m_incoming_packets.Enqueue(packet);
                        }
                        else
                        {
                            //ServerMessageProtocol - Massive messages & normal 
                            if (m_is_server)
                            {
                                // Make sure the client accepted the security system first
                                if (!m_accepted_handshake)
                                {
                                    throw (new Exception("[SecurityAPI::Recv] The client has not accepted the handshake."));
                                }
                            }


                            if (packet_opcode == 0x600D) // Auto process massive messages for the user
                            {
                                byte mode = packet_data.ReadByte();
                                if (mode == 1)
                                {
                                    m_massive_count = packet_data.ReadUInt16();
                                    ushort contained_packet_opcode = packet_data.ReadUInt16();
                                    m_massive_packet = new Message(contained_packet_opcode, packet_encrypted, true);
                                }
                                else
                                {
                                    if (m_massive_packet == null)
                                    {
                                        throw (new Exception("[SecurityAPI::Recv] A malformed 0x600D packet was received."));
                                    }

                                    var span = packet_data.ReadBytes(packet_size - 1);
                                    m_massive_packet.Write<byte>(span);

                                    m_massive_count--;
                                    if (m_massive_count == 0)
                                    {
                                        m_massive_packet.Lock();
                                        m_incoming_packets.Enqueue(m_massive_packet);
                                        m_massive_packet = null;
                                    }
                                }
                            }
                            else
                            {
                                Message packet = new(packet_opcode, packet_encrypted, false, buffer.Buffer, 6, packet_size);
                                packet.Lock();
                                m_incoming_packets.Enqueue(packet);
                            }
                        }
                    }
                }
            }
        }

        // Returns a list of buffers that is ready to be sent. These buffers must be sent in order.
        // If no buffers are available for sending, null is returned.
        public List<KeyValuePair<TransferBuffer, Message>> TransferOutgoing()
        {
            var buffers = new List<KeyValuePair<TransferBuffer, Message>>();
            lock (m_class_lock)
            {
                if (HasPacketToSend())
                {
                    buffers = new List<KeyValuePair<TransferBuffer, Message>>();
                    while (HasPacketToSend())
                    {
                        buffers.Add(GetPacketToSend());
                    }
                }
            }
            return buffers;
        }

        // Returns a list of all packets that are ready for processing. If no packets are available,
        // null is returned.
        public Queue<Message> TransferIncoming()
        {
            return m_incoming_packets;

            Queue<Message> packets = null;
            lock (m_class_lock)
            {
                if (m_incoming_packets.Count > 0)
                {
                    packets = m_incoming_packets;
                    //m_incoming_packets.Clear();
                }
            }

            return packets;
        }

        public void Cleanup()
        {
            return;

            m_incoming_packets.ToList().ForEach(msg => msg.Dispose());
            m_outgoing_packets.ToList().ForEach(msg => msg.Dispose());

            m_incoming_packets.Clear();
            m_outgoing_packets.Clear();
        }
    }
}
