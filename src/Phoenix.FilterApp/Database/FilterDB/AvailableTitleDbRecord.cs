using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class AvailableTitleDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public string Text { get; private set; }

        public bool TryRead(in SqlDataReader reader)
        {
            bool result = false;
            int idx = 0;

            try
            {
                Text = Convert.ToString(reader[idx++]);

                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to read available title record.");
            }

            return result;
        }
    }
}
