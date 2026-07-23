using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    //TODO: Change FontSize column name to FontType @ DB.
    public class AutoSysMsgDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public string Text { get; private set; }
        public uint Color { get; private set; }
        public int FontType { get; private set; }

        public bool TryRead(in SqlDataReader reader)
        {
            bool result = false;
            int idx = 0;

            try
            {
                Text = Convert.ToString(reader[idx++]);
                Color = (uint)((long)(reader[idx++]) & uint.MaxValue);
                FontType = (int)(reader[idx++]);
                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to read auto-sys-msg record.");
            }

            return result;
        }
    }
}
