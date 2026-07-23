using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class TopMsgPinDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public int ID { get; private set; }
        public string Text { get; private set; }
        public DateTime StartTime { get; private set; }
        public DateTime EndTime { get; private set; }
        public bool IngameNotified { get; private set; }

        public bool TryRead(in SqlDataReader reader)
        {
            int idx = 0;

            try
            {
                this.ID = Convert.ToInt32(reader[idx++]);
                this.Text = Convert.ToString(reader[idx++]);
                this.StartTime = Convert.ToDateTime(reader[idx++]);
                this.EndTime = Convert.ToDateTime(reader[idx++]);
                this.IngameNotified = Convert.ToBoolean(reader[idx++]);
                return true;
            }
            catch(Exception ex)
            {
                Logger.Error(ex, "Failed to read top msg pin db record");
                return false;
            }
        }
    }
}
