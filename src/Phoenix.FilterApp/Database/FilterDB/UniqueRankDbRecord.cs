using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class UniqueRankDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public string Name { get; private set; }
        public string Guild { get; private set; }
        public int Points { get; private set; }
        public int Kills { get; private set; }

        public bool TryRead(in SqlDataReader reader)
        {
            bool result = false;
            int idx = 0;

            try
            {
                Name = Convert.ToString(reader[idx++]);
                Guild = Convert.ToString(reader[idx++]);
                Points = Convert.ToInt32(reader[idx++]);
                Kills = Convert.ToInt32(reader[idx++]);
                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to read unique rank db record.");
            }

            return result;
        }
    }
}
