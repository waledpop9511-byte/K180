using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.AddonDB
{
    public class UniqueKillLogDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public string UniqueName { get; private set; }
        public string KillerName { get; private set; }
        public string Status { get; private set; }

        public bool TryRead(in SqlDataReader reader)
        {
            bool result = false;
            int idx = 0;

            try
            {
                UniqueName = Convert.ToString(reader[idx++]);
                KillerName = Convert.ToString(reader[idx++]);
                Status = Convert.ToString(reader[idx++]);

                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to read unique kill log db record.");
            }

            return result;
        }
    }
}
