using Newtonsoft.Json;

namespace Phoenix.Data.Config.Master
{
    /// <summary>
    /// Master server client configuration.
    /// </summary>
    [JsonObject(MemberSerialization = MemberSerialization.OptIn)]
    public class MasterClientConfig
    {
        [JsonProperty(PropertyName = "Enable the master server client")]
        public bool Enable { get; private set; }

        [JsonProperty(PropertyName = "Master client RefID (must be unique)")]
        public int RefClientID { get; private set; }

        [JsonProperty(PropertyName = "Client version nr")]
        public int VersionNr { get; private set; }

        [JsonProperty(PropertyName = "Module Name (Phoenix.FilterApp, for ex)")]
        public string ModuleName { get; private set; }

        [JsonProperty(PropertyName = "API key")]
        public string ApiKey { get; private set; }

        public MasterClientConfig()
        {
            this.Enable = false;
            this.RefClientID = 100;
            this.VersionNr = 1;
            this.ModuleName = "Phoenix.FilterApp";
            this.ApiKey = "Very secret master server API key.";
        }
    }
}
