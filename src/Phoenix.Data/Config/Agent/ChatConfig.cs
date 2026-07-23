using System.Collections.Generic;
using Newtonsoft.Json;

namespace Phoenix.Data.Config.Agent
{
    [JsonObject(MemberSerialization.OptIn)]
    public class ChatConfig
    {
        #region Default swearword list 

        private static readonly List<string> DefaultBadWords = new()
        {
            "fuck",
            "shit",
            "cosomak"
        };

        #endregion

        [JsonProperty(PropertyName = "Enable bad word filter")]
        public bool EnableBadWordFilter { get; private set; }

        [JsonProperty(PropertyName = "Bad words")]
        public List<string> BadWords { get; private set; }

        [JsonProperty(PropertyName = "Enable chat commands")]
        public bool EnableChatCommands { get; private set; }

        [JsonProperty(PropertyName = "Enable banm command")]
        public bool EnableBanmCommand { get; private set; }

        [JsonProperty(PropertyName = "Item codename required to use banm command")]
        public string BanmItemCodeNameReq { get; private set; }

        [JsonProperty(PropertyName = "Banm chat block duration (in minutes)")]
        public int BanmDurationMinutes { get; private set; }

        [JsonProperty(PropertyName = "Enable multi-shard global msg broadcast (through master server)")]
        public bool EnableMultiShardGlobalBroadcast { get; private set; }

        [JsonProperty(PropertyName = "Multi-shard msg hint text (shard name, for ex)")]
        public string MultiShardGlobalMsgHintText { get; private set; }

        [JsonProperty(PropertyName = "Multi-shard global ref item ids")]
        public List<int> MultiShardGlobalRefItemIds { get; private set; }

        [JsonProperty(PropertyName = "Global chat colors (RefItemID : Color)")]
        public List<GlobalChatColorDef> GlobalColors { get; private set; }

        
        public ChatConfig()
        {
            EnableBadWordFilter = false;
            BadWords = new List<string>();
            EnableChatCommands = false;
            EnableBanmCommand = false;
            BanmItemCodeNameReq = "ITEM_ETC_ALL_POTION_04";
            BanmDurationMinutes = 5;

            EnableMultiShardGlobalBroadcast = false;
            MultiShardGlobalMsgHintText = "[SquirrelHood]";

            GlobalColors = new List<GlobalChatColorDef>();
            MultiShardGlobalRefItemIds = new List<int>();

        }

        public ChatConfig(params string[] badWords)
        {
            EnableBadWordFilter = true;
            BadWords = new List<string>(badWords);
            EnableChatCommands = false;
            EnableBanmCommand = false;
            BanmItemCodeNameReq = "ITEM_ETC_ALL_POTION_04";
            BanmDurationMinutes = 5;

            GlobalColors = new List<GlobalChatColorDef>();
            MultiShardGlobalRefItemIds = new List<int>();

        }

        public void LoadDefaults()
        {
            BadWords = DefaultBadWords;
            GlobalColors.Add(new GlobalChatColorDef(3851, "0xFFFFFF00"));
            GlobalColors.Add(new GlobalChatColorDef(35592, "0x00FF00FF"));

            MultiShardGlobalRefItemIds.Add(35592); 
        }
    }
}
