using System;
using System.Collections.Generic;
using System.Data.SqlClient;
using System.Threading;
using System.Threading.Tasks;
using NLog;

namespace Phoenix.FilterApp.Database.AddonDB
{
    public class AddonDbSet
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private readonly string _connString;
        private readonly CancellationTokenSource _cts;

        public AddonDbSet(string connString)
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
                Logger.Error(ex, "Failed to open filter content db connection.");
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
                Logger.Error(ex, "Failed to gracefully close filter content db connection.");
            }
        }

        public List<UniqueKillLogDbRecord> GetLastUniqueKillRecords()
        {
            var result = new List<UniqueKillLogDbRecord>();


            const string query = "SELECT * FROM _GetUniqueHistory()";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new UniqueKillLogDbRecord();
                    if (!record.TryRead(reader))
                    {
                        Logger.Error("Failed to read last unique kill records.");
                        break;
                    }

                    result.Add(record);
                }
            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while reading lsat unique kill records.");
            }

            return result;
        }

        public void ScheduleCharDataReload(int charID)
        {
            string query = $"INSERT INTO _InstantCharReloadDelivery(CharID) VALUES({charID})";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var cmd = new SqlCommand(query, conn);
                cmd.ExecuteNonQuery();
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while scheduled char data reload.");
            }
        }

        public void ScheduleTeleportAllToTown(short regionID)
        {
            string query = $"INSERT INTO _InstantTeleportAllToTownDelivery(RegionID) VALUES({regionID})";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var cmd = new SqlCommand(query, conn);
                cmd.ExecuteNonQuery();
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while scheduling teleporting all players from region to town.");
            }
        }

        public void ScheduleTeleportToTown(int charID)
        {
            string query = $"INSERT INTO _InstantTeleportToTownDelivery(CharID) VALUES({charID})";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var cmd = new SqlCommand(query, conn);
                cmd.ExecuteNonQuery();
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while scheduling teleporting player to town.");
            }
        }

        public void ClearTeleportAllToTownRecords(short regionID)
        {
            string query = $"DELETE FROM _InstantTeleportAllToTownDelivery WHERE RegionID = {regionID}";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var cmd = new SqlCommand(query, conn);
                cmd.ExecuteNonQuery();
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while erasing records for teleport all players to town by region id.");
            }
        }
    }
}