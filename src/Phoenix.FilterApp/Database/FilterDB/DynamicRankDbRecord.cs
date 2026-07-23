using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class DynamicRankDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public string CharName { get; private set; }
        public string GuildName { get; private set; }
        public string Points { get; private set; }

        public bool TryRead(in SqlDataReader reader)
        {
            try
            {
                int idx = 0;
                CharName = Convert.ToString(reader[idx++]);
                GuildName = Convert.ToString(reader[idx++]);
                Points = Convert.ToString(reader[idx++]);
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while reading dynamic rank record.");
                return false;
            }

            return true;
        }
    }
}
