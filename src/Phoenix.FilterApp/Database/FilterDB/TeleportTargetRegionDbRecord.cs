using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class TeleportTargetRegionDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public int RefTeleportID { get; private set; }
        public RegionType RegionType { get; private set; }

        public bool TryRead(in SqlDataReader reader)
        {
            bool result = false;
            int idx = 0;

            try
            {
                RefTeleportID = Convert.ToInt32(reader[idx++]);
                RegionType = (RegionType)(reader[idx++]);
                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to read teleport target region db record.");
            }

            return result;
        }
    }
}
