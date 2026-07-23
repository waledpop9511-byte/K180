using Newtonsoft.Json;

namespace Phoenix.Data.Config.Agent
{
    [JsonObject(MemberSerialization.OptIn)]
    public  class GlobalChatColorDef
    {
        [JsonProperty(PropertyName = "RefItemID")]
        public int RefItemID { get; private set; }

        [JsonProperty(PropertyName = "Color (hex)")]
        public string ColorHex { get; private set; }

        public GlobalChatColorDef()
        {
            this.RefItemID = 3851;
            this.ColorHex = "0xFFFFFF00";
        }

        public GlobalChatColorDef(int refItemID, string colorHex)
        {
            this.RefItemID = refItemID;
            this.ColorHex = colorHex;
        }
    }
}
