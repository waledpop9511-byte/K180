using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class CharTitleDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public string CharName { get; set; }
        public string TitleText { get; set; }
        public byte ColorR { get; set; }
        public byte ColorG { get; set; }
        public byte ColorB { get; set; }

        public bool TryRead(in SqlDataReader reader)
        {
            bool result = false;
            int idx = 0;

            try
            {
                CharName = Convert.ToString(reader[idx++]);
                TitleText = Convert.ToString(reader[idx++]);
                ColorR = Convert.ToByte(reader[idx++]);
                ColorG = Convert.ToByte(reader[idx++]);
                ColorB = Convert.ToByte(reader[idx++]);

                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to read char title db record.");
            }

            return result;
        }
    }
}
