using System.Threading;
using System.Threading.Tasks;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;

namespace Phoenix.FilterApp.Agent.Managers
{
    public class EventWorldManager
    {
        private static int IsCtfRunning;
        private static int IsBaRunning;
        private static int IsCtfStateClearRequired;
        private static int IsBaStateClearRequired;

        static EventWorldManager()
        {
        }

        public static bool GetIsEventRunning(EventWorldType type)
        {
            bool running = false;

            switch (type)
            {
                case EventWorldType.FlagWorld:
                    running = Interlocked.CompareExchange(ref IsCtfRunning, 0, 0) == 1;
                    break;
                case EventWorldType.BattleArena:
                    running = Interlocked.CompareExchange(ref IsBaRunning, 0, 0) == 1;
                    break;
            }

            return running;
        }


        public static bool GetIsStateClearRequired(EventWorldType type)
        {
            bool required = false;

            switch (type)
            {
                case EventWorldType.FlagWorld:
                    required = Interlocked.CompareExchange(ref IsCtfStateClearRequired, 0, 0) == 1;
                    break;
                case EventWorldType.BattleArena:
                    required = Interlocked.CompareExchange(ref IsBaStateClearRequired, 0, 0) == 1;
                    break;
            }

            return required;
        }

        public static void SetIsStateClearRequired(EventWorldType type, bool required)
        {
            switch (type)
            {
                case EventWorldType.FlagWorld:
                    Interlocked.Exchange(ref IsCtfStateClearRequired, required ? 1 : 0);
                    break;
                case EventWorldType.BattleArena:
                    Interlocked.Exchange(ref IsBaStateClearRequired, required ? 1 : 0);
                    break;
            }
        }

        public static int GetAppliedCount(EventWorldType type, string hwid) =>
            DbManager.FilterDB.GetEventWorldApplicationCount(hwid, type);

        public static void RegisterApplication(EventWorldType type, string hwid) =>
            DbManager.FilterDB.EventWorldRegisterApplication(hwid, type);

        public static void UnregisterApplication(EventWorldType type, string hwid) =>
            DbManager.FilterDB.EventWorldUnregisterApplication(hwid, type);

        public static bool GetJoinState(EventWorldType type, int charID) =>
            DbManager.FilterDB.GetEventWorldJoinState(charID, type);

        public static void SetJoinState(EventWorldType type, int charID, bool applied) =>
            DbManager.FilterDB.EventWorldSetJoinState(charID, type, applied);

        public static void ResetApplicationAndJoinStates(EventWorldType type)
        {
            DbManager.FilterDB.EventWorldResetApplications(type);
            DbManager.FilterDB.EventWorldResetJoinStates(type);
        }
    }
}
