using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class CharIconCharMappingRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public string Charname { get; set; }
        public byte IconType { get; set; }
        public int RefIconID { get; set; }


        public bool TryRead(in SqlDataReader reader)
        {
            try
            {
                //Skip DBID
                int idx = 1;
                Charname = Convert.ToString(reader[idx++]);
                IconType = Convert.ToByte(reader[idx++]);
                RefIconID = Convert.ToInt32(reader[idx++]);

                return true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while reading char icon mapping db record.");
                return false;
            }
        }
    }
}
