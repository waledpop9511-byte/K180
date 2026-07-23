using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class PartyRegionRestrictionDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public int ID { get; private set; }
        public short RegionID { get; private set; }
        public bool OnlySameRace { get; private set; }
        public byte MaxChPartyMembers { get; private set; }
        public byte MaxEuPartyMembers { get; private set; }
        public byte MinLevel { get; private set; }
        public byte MaxLevel { get; private set; }

        public bool TryRead(in SqlDataReader reader)
        {
            try
            {
                int idx = 0;
                this.ID = Convert.ToInt32(reader[idx++]);
                this.RegionID = Convert.ToInt16(reader[idx++]);
                this.OnlySameRace = Convert.ToBoolean(reader[idx++]);
                this.MaxChPartyMembers = Convert.ToByte(reader[idx++]);
                this.MaxEuPartyMembers = Convert.ToByte(reader[idx++]);
                this.MinLevel = Convert.ToByte(reader[idx++]);
                this.MaxLevel = Convert.ToByte(reader[idx++]);

                return true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occorued while reading party region restriction db record.");
                return false;
            }
        }
    }
}
