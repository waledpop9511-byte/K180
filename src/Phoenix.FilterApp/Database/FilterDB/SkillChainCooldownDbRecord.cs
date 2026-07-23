using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class SkillChainCooldownDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public int InitRefSkillID { get; private set; }
        public int BlockRefSkillID { get; private set; }
        public int BlockRefItemID { get; private set; }
        public TypeID BlockRefItemTypeID { get; private set; }
        public int SkillCooldownMs { get; private set; }
        public int ItemCooldownMs { get; private set; }

        public bool TryRead(in SqlDataReader reader)
        {
            bool result = false;
            int idx = 0;

            try
            {
                InitRefSkillID = Convert.ToInt32(reader[idx++]);
                BlockRefSkillID = Convert.ToInt32(reader[idx++]);
                BlockRefItemID = Convert.ToInt32(reader[idx++]);
                BlockRefItemTypeID = new TypeID(Convert.ToUInt16(reader[idx++]));
                SkillCooldownMs = Convert.ToInt32(reader[idx++]);
                ItemCooldownMs = Convert.ToInt32(reader[idx++]);
                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to read skill chain skill db record.");
            }

            return result;
        }
    }
}
