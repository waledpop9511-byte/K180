using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class PinInfoDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public bool RecordExists { get; private set; }
        public string Pin { get; private set; }
        public byte FailedAttempts { get; private set; }
        public bool IsBlocked { get; private set; }
        public DateTime BlockLiftTime { get; private set; }

        public PinInfoDbRecord()
        {
            RecordExists = false;
            Pin = string.Empty;
            FailedAttempts = 0;
            IsBlocked = false;
            BlockLiftTime = DateTime.MinValue;
        }

        public void Read(SqlParameter[] parameters)
        {
            int idx = 0;

            try
            {
                RecordExists = Convert.ToBoolean(parameters[idx++].Value);
                Pin = Convert.ToString(parameters[idx++].Value);
                FailedAttempts = Convert.ToByte(parameters[idx++].Value);
                IsBlocked = Convert.ToBoolean(parameters[idx++].Value);
                BlockLiftTime = Convert.ToDateTime(parameters[idx++].Value);
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to read pin info db record.");
            }
        }
    }
}
