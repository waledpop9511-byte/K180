using Newtonsoft.Json;

namespace Phoenix.Data.Config.Database
{
    [JsonObject(MemberSerialization = MemberSerialization.OptIn)]
    public class PersistenceConfig
    {
        [JsonProperty(PropertyName = "Filter content DB connection")]
        public SqlConnectionConfig FilterDbConn { get; private set; }

        [JsonProperty(PropertyName = "Module addon DB connection")]
        public SqlConnectionConfig AddonDbConn { get; private set; }

        [JsonProperty(PropertyName = "Account DB connection")]
        public SqlConnectionConfig AccountDbConn { get; private set; }

        [JsonProperty(PropertyName = "Shard DB connection")]
        public SqlConnectionConfig ShardDbConn { get; private set; }

        [JsonProperty(PropertyName = "Connection pool size (per connection type)")]
        public int ConnectionPoolSize { get; private set; }

        public PersistenceConfig()
        {
        }

        public void LoadDefaults()
        {
            FilterDbConn = new SqlConnectionConfig(
                @"Server=192.168.0.130,1433\DEVSQL;Database=PHOENIX_FILTER_DB;User Id=sa;Password=Indev#@!;Connection Timeout=10;MultipleActiveResultSets=True;");

            AddonDbConn = new SqlConnectionConfig(
                @"Server=192.168.0.130,1433\DEVSQL;Database=SR_ADDON_DB;User Id=sa;Password=Indev#@!;Connection Timeout=10;MultipleActiveResultSets=True;");

            AccountDbConn = new SqlConnectionConfig(
                @"Server=192.168.0.130,1433\DEVSQL;Database=SRO_VT_ACCOUNT;User Id=sa;Password=Indev#@!;Connection Timeout=10;MultipleActiveResultSets=True;");

            ShardDbConn = new SqlConnectionConfig(
                @"Server=192.168.0.130,1433\DEVSQL;Database=SRO_VT_SHARD;User Id=sa;Password=Indev#@!;Connection Timeout=10;MultipleActiveResultSets=True;");

            ConnectionPoolSize = 1;
        }
    }
}
