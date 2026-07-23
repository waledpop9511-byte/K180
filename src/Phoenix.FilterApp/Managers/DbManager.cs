using System;
using NLog;
using Phoenix.Data.Config.Database;
using Phoenix.FilterApp.Database.AddonDB;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Database.ShardDB;

namespace Phoenix.FilterApp.Managers
{
    class DbManager
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public static FilterDbSet FilterDB
        { get; private set; }

        public static AddonDbSet AddonDB
        { get; private set; }

        public static ShardDbSet ShardDB
        { get; private set; }

        public static bool Initialize()
        {
            try
            {
                //Probably do more stuff here.
                Logger.Info("Database manager initialized.");
            }
            catch (Exception ex)
            {
                Logger.Fatal(ex, "Failed to initialize one or multiple db contexts/sets.");
                return false;
            }

            //Test the unique history fetch query.

            return true;
        }

        public static bool PrepareDbs()
        {
            FilterDB.EventWorldResetApplications(EventWorldType.BattleArena);
            FilterDB.EventWorldResetJoinStates(EventWorldType.BattleArena);
            FilterDB.EventWorldResetApplications(EventWorldType.FlagWorld);
            FilterDB.EventWorldResetJoinStates(EventWorldType.FlagWorld);

            return true;
        }

        public static bool TryOpenConnections()
        {
            PersistenceConfig config = ConfigManager.Persistence;

            FilterDB = new FilterDbSet(config.FilterDbConn.ConnectionString);
            AddonDB = new AddonDbSet(config.AddonDbConn.ConnectionString);
            ShardDB = new ShardDbSet(config.ShardDbConn.ConnectionString);

            return FilterDB.CheckConnection() && AddonDB.CheckConnection() && ShardDB.CheckConnection();
        }

        public static void CloseConnections()
        {
            FilterDB?.Close();
            AddonDB?.Close();
            ShardDB?.Close();
        }
    }
}
