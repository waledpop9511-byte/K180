using System.Collections.Generic;
using Newtonsoft.Json;

namespace Phoenix.Data.Config.Agent
{
    [JsonObject(MemberSerialization.OptIn)]
    public class RegionRestrictedItemDef
    {
        [JsonProperty(PropertyName = "Is cash item")]
        public bool IsCashItem { get; init; }

        [JsonProperty(PropertyName = "Is bionic")]
        public bool IsBionic { get; init; }

        [JsonProperty(PropertyName = "TID1")]
        public byte TID1 { get; init; }

        [JsonProperty(PropertyName = "TID2")]
        public byte TID2 { get; init; }

        [JsonProperty(PropertyName = "TID3")]
        public byte TID3 { get; init; }

        [JsonProperty(PropertyName = "TID4")]
        public byte TID4 { get; init; }

        [JsonProperty(PropertyName = "Codenames")]
        public List<string> CodeNames { get; init; }

        public RegionRestrictedItemDef()
        {
            IsCashItem = false;
            IsBionic = false;

            TID1 = 0;
            TID2 = 0;
            TID3 = 0;
            TID4 = 0;

            CodeNames = new List<string>();
        }

        public RegionRestrictedItemDef(bool isCashItem, bool isBionic, byte tid1, byte tid2, byte tid3, byte tid4)
        {
            IsCashItem = isCashItem;
            IsBionic = isBionic;

            TID1 = tid1;
            TID2 = tid2;
            TID3 = tid3;
            TID4 = tid4;

            CodeNames = new List<string>();
        }
    }
}
