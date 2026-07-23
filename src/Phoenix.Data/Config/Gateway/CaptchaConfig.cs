using Newtonsoft.Json;

namespace Phoenix.Data.Config.Gateway
{
    [JsonObject(MemberSerialization.OptIn)]
    public class CaptchaConfig
    {
        [JsonProperty(PropertyName = "Enabled")]
        public bool Enabled { get; init; }

        [JsonProperty(PropertyName = "Value")]
        public string Value { get; init; }

        public CaptchaConfig()
        {
            Enabled = false;
            Value = "A";
        }

        public CaptchaConfig(string value)
        {
            Enabled = true;
            Value = value;
        }
    }
}
