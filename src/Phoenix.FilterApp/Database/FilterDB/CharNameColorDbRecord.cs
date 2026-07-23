using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class CharNameColorDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public int ID { get; private set; }
        public string CharName { get; private set; }
        public byte ColorR { get; private set; }
        public byte ColorG { get; private set; }
        public byte ColorB { get; private set; }
        public bool IsUpdated { get; private set; }

        public bool TryRead(in SqlDataReader reader)
        {
            try
            {
                int idx = 0;
                ID = Convert.ToInt32(reader[idx++]);
                CharName = Convert.ToString(reader[idx++]);
                ColorR = Convert.ToByte(reader[idx++]);
                ColorG = Convert.ToByte(reader[idx++]);
                ColorB = Convert.ToByte(reader[idx++]);
                IsUpdated = Convert.ToBoolean(reader[idx++]);
                return true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occorued while reading char name color db record.");
                return false;
            }
        }
    }
}
