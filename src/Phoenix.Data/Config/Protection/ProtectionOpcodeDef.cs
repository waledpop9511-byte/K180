using System;
using Newtonsoft.Json;

namespace Phoenix.Data.Config.Protection
{
    [JsonObject(MemberSerialization.OptIn)]
    public class ProtectionOpcodeDef
    {
        [JsonProperty(PropertyName = "Alias", Order = 1)]
        public string Alias { get; private set; }

        [JsonProperty(PropertyName = "Opcode", Order = 2)]
        private string _opcodeString;

        public ushort Opcode
        {
            get => Convert.ToUInt16(_opcodeString, 16);
            set => _opcodeString = string.Format("0x{0:X}", value);
        }

        public ProtectionOpcodeDef(string alias, ushort opcode)
        {
            Alias = alias;
            Opcode = opcode;
        }

        public ProtectionOpcodeDef()
        {
            Alias = "DUMMY_OPCODE_ALIAS";
            Opcode = 0x0000;
        }
    }
}
