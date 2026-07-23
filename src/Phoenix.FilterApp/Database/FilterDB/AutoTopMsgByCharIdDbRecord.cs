using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class AutoTopMsgByCharIdDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public string Text { get; private set; }
        public AutoTopMsgType Type { get; private set; }
        public int CharID { get; private set; }


        public bool TryRead(in SqlDataReader reader)
        {
            bool result = false;
            int idx = 0;

            try
            {
                Text = Convert.ToString(reader[idx++]);
                Type = (AutoTopMsgType)(reader[idx++]);
                CharID = Convert.ToInt32(reader[idx++]);

                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to read auto-top-msg by char id record.");
            }

            return result;
        }
    }
}
