using Newtonsoft.Json;

namespace Phoenix.Data.Config.Database
{
    [JsonObject(MemberSerialization.OptIn)]
    public class SqlConnectionConfig
    {
        [JsonProperty(PropertyName = "Connection string")]
        public string ConnectionString { get; init; }

        public SqlConnectionConfig()
        {
            ConnectionString =
                @"Server=192.168.0.130,1433\DEVSQL;Database=PHOENIX_FILTER_DB;User Id=sa;Password=Indev#@!;Connect Timeout=3;";
        }

        public SqlConnectionConfig(string connString)
        {
            ConnectionString = connString;
        }
    }
}
