using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class ShowEventTimerDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public int ID { get; private set; }
        public short RegionID { get; private set; }
        public int DisplayTimeSec { get; private set; }

        public bool TryRead(in SqlDataReader reader)
        {
            try
            {
                int idx = 0;

                ID = Convert.ToInt32(reader[idx++]);
                RegionID = Convert.ToInt16(reader[idx++]);
                DisplayTimeSec = Convert.ToInt32(reader[idx++]);

                return true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while reading event timer db record.");
                return false;
            }
        }
    }
}
