using System;
using System.Data.SqlClient;
using NLog;
using Phoenix.FilterApp.Agent.Handlers;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class CharOwnRankDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public DynamicRankingType_Old RankType { get; private set; }
        public int Rank { get; private set; }
        public string Name { get; private set; }
        public string Guild { get; private set; }
        public int Points { get; private set; }
        public int Kills { get; private set; }

        public CharOwnRankDbRecord()
        {

        }

        public bool TryRead(in SqlDataReader reader)
        {
            bool result = false;
            int idx = 0;

            try
            {
                RankType = (DynamicRankingType_Old)Convert.ToInt32(reader[idx++]);
                Rank = Convert.ToInt32(reader[idx++]);
                Name = Convert.ToString(reader[idx++]);
                Guild = Convert.ToString(reader[idx++]);
                Points = Convert.ToInt32(reader[idx++]);
                Kills = Convert.ToInt32(reader[idx++]);

                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to own char rank db record.");
            }

            return result;
        }

    }
}
