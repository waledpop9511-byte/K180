using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class ItemChestItemDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public int DBID;
        public string Name;
        public int Quantity;
        public string Date;
        public string Type;
        public string CodeName;

        public bool TryRead(in SqlDataReader reader)
        {
            bool result = false;
            int idx = 0;

            try
            {
                DBID = Convert.ToInt32(reader[idx++]);
                Name = Convert.ToString(reader[idx++]);
                Quantity = Convert.ToInt32(reader[idx++]);
                var time = DateTime.Parse(Convert.ToString(reader[idx++]));
                Date = time.ToString("dd-MM-yyyy");
                Type = Convert.ToString(reader[idx++]);
                CodeName = Convert.ToString(reader[idx++]);

                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to read item chest db record (TryRead).");
            }

            return result;
        }
    }
}
