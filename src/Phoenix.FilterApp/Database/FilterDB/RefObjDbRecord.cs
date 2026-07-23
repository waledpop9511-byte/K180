using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class RefObjDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public RefObjType Type { get; private set; }
        public uint RefObjID { get; private set; }

        public RefObjDbRecord()
        {

        }

        public bool TryRead(in SqlDataReader reader)
        {
            bool result = false;
            int idx = 0;

            try
            {
                Type = (RefObjType)(reader[idx++]);
                RefObjID = Convert.ToUInt32(reader[idx++]);
                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to read ref obj record.");
            }

            return result;
        }
    }
}
