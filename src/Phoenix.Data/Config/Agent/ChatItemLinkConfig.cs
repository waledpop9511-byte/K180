using Newtonsoft.Json;

namespace Phoenix.Data.Config.Agent
{

    [JsonObject(MemberSerialization.OptIn)]
    public class ChatItemLinkConfig
    {
        [JsonProperty(PropertyName = "Allow local chat item linking only if player has premium")]
        public bool LocalOnlyWithPremium { get; private set; }

        [JsonProperty(PropertyName = "Allow party chat item linking only if player has premium")]
        public bool PartyOnlyWithPremium { get; private set; }

        [JsonProperty(PropertyName = "Allow guild chat item linking only if player has premium")]
        public bool GuildOnlyWithPremium { get; private set; }

        [JsonProperty(PropertyName = "Allow union chat item linking only if player has premium")]
        public bool UnionOnlyWithPremium { get; private set; }

        [JsonProperty(PropertyName = "Allow private chat item linking only if player has premium")]
        public bool PrivateOnlyWithPremium { get; private set; }

        public ChatItemLinkConfig()
        {
            LocalOnlyWithPremium = false;
            PartyOnlyWithPremium = false;
            GuildOnlyWithPremium = false;
            UnionOnlyWithPremium = false;
            PrivateOnlyWithPremium = false;
        }
    }
}
