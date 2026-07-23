using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class GuiEventScheduleDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public int ID { get; private set; }
        public string Name { get; private set; }

        public byte Type { get; private set; }

        public string DayOfWeek { get; private set; }

        public DateTime StartTime { get; private set; }

        public int DurationSec { get; private set; }

        public bool TryRead(in SqlDataReader reader)
        {
            bool result = false;
            int idx = 0;

            try
            {
                this.ID = Convert.ToInt32(reader[idx++]);
                this.Name = Convert.ToString(reader[idx++]);
                this.Type = Convert.ToByte(reader[idx++]);
                this.DayOfWeek = Convert.ToString(reader[idx++]);
                this.StartTime = Convert.ToDateTime(reader[idx++]);
                this.DurationSec = Convert.ToInt32(reader[idx++]);

                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to read gui event schedule record.");
            }

            return result;
        }
    }
}
