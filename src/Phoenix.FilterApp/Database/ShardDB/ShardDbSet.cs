using System;
using System.Data.SqlClient;
using System.Threading;
using NLog;

namespace Phoenix.FilterApp.Database.ShardDB
{
    class ShardDbSet
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private readonly string _connString;
        private readonly CancellationTokenSource _cts;


        public ShardDbSet(string connString)
        {
            _connString = connString;
            _cts = new CancellationTokenSource();
        }

        public bool CheckConnection()
        {
            bool result = false;

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();
                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to open shard db connection.");
            }

            return result;
        }

        public void Close()
        {
            try
            {
                //Abort any pending queries first.
                _cts?.Cancel();
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to gracefully close shard db connection.");
            }
        }
    }
}
