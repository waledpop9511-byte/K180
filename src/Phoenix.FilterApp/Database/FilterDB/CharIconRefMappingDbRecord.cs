using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class CharIconRefMappingDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public int IconID { get; set; }
        public byte IconType { get; set; }
        public string IconPath { get; set; }

        public bool TryRead(in SqlDataReader reader)
        {
            try
            {
                //Skip DBID
                int idx = 1;
                IconID = Convert.ToInt32(reader[idx++]);
                IconType = Convert.ToByte(reader[idx++]);
                IconPath = Convert.ToString(reader[idx++]);
                return true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while reading char icon ref mapping db record.");
                return false;
            }
        }
    }
}
