using Newtonsoft.Json;

namespace Phoenix.Data.Config.Agent
{
    [JsonObject(MemberSerialization.OptIn)]
    public class AutoChatMsgConfig
    {
        [JsonProperty(PropertyName = "Enabled")]
        public bool Enabled { get; init; }

        [JsonProperty(PropertyName = "Enable auto top msg system")]
        public bool EnableAutoTopMsgs { get; init; }

        [JsonProperty(PropertyName = "Enable auto sys msg system")]
        public bool EnableSysMsgs { get; init; }

        [JsonProperty(PropertyName = "Enable auto top msgs by char ID system")]
        public bool EnableAutoTopMsgsByCharID { get; init; }

        [JsonProperty(PropertyName = "Update interval (seconds)")]
        public int UpdateIntervalSecs { get; init; }

        [JsonProperty(PropertyName = "Interval (between each msg, seconds)")]
        public int MsgIntervalSecs { get; init; }

        public AutoChatMsgConfig()
        {
            EnableAutoTopMsgs = false;
            EnableAutoTopMsgs = false;
            EnableAutoTopMsgs = false;
            EnableAutoTopMsgsByCharID = false;
            UpdateIntervalSecs = 5;
            MsgIntervalSecs = 3;
        }
    }
}
