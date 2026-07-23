using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class BindingOptionWithInfoDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public byte OptType { get; set; }
        public byte Slot { get; set; }
        public int OptID { get; set; }
        public byte OptLvl { get; set; }
        public int OptValue { get; set; }
        public int Param1 { get; set; }
        public int Param2 { get; set; }

        public bool TryRead(in SqlDataReader reader)
        {
            try
            {
                int idx = 0;
                OptType = Convert.ToByte(reader[idx++]);
                Slot = Convert.ToByte(reader[idx++]);
                OptID = Convert.ToInt32(reader[idx++]);
                OptLvl = Convert.ToByte(reader[idx++]);
                OptValue = Convert.ToInt32(reader[idx++]);
                Param1 = Convert.ToInt32(reader[idx++]);
                Param2 = Convert.ToInt32(reader[idx++]);
                return true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occorued while reading binding option with item db record.");
                return false;
            }
        }
    }
}
