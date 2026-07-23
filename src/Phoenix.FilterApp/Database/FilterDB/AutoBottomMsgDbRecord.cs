using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class AutoBottomMsgDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public int ID { get; private set; }
        public string Text { get; private set; }
        public int DurationSec { get; private set; }
        public DateTime StartTime { get; private set; }
        public bool IsBroadcasted { get; private set; }

        public bool TryRead(in SqlDataReader reader)
        {
            bool result = false;
            int idx = 0;

            try
            {
                ID = Convert.ToInt32(reader[idx++]);
                Text = Convert.ToString(reader[idx++]);
                DurationSec = (int)(reader[idx++]);
                StartTime = Convert.ToDateTime(reader[idx++]);
                IsBroadcasted = Convert.ToBoolean(reader[idx++]);
                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to read auto-bottom-msg record.");
            }

            return result;
        }
    }
}
