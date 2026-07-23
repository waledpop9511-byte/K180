using System;
using System.Data.SqlClient;
using NLog;
using Phoenix.FilterApp.Agent.Managers.IngameEvents;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class ScheduleResetPlayTimeDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public string Hwid { get; set; }
        public CustomIngameEventType EventType { get; set; }

        public bool TryRead(in SqlDataReader reader)
        {
            try
            {
                Hwid = Convert.ToString(reader[0]);
                EventType = (CustomIngameEventType)(reader[1]);
                return true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Failed to read {nameof(ScheduleResetPlayTimeDbRecord)} db record.");
            }

            return false;
        }
    }
}
