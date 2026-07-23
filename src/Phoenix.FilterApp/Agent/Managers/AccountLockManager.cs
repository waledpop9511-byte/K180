using System.Threading.Tasks;
using NLog;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Managers
{
    public class AccountLockManager
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public static void OnCharSpawnPerformActions(AgentSession session)
        {
            if (!ConfigManager.Misc.EnableAccountLockSys)
                return;

            //The accont is not not locked.. so no need to ask on each spawn
            if (!session.State.IsAccountLocked)
                return;

            AccountLockVerifyResult verifyResult = DbManager.FilterDB.AccountLockVerify(
                session.State.CharDataRecord.AccountJID, string.Empty
            );

            if(!verifyResult.IsSet)
            {

                FilterClientMsgBuilder.SendTopAndSysMsg(
                    session, ConfigManager.MessageStrings.YourAccountDoesNotHaveSecondaryPassSet, AutoTopMsgType.Warning,
                    0xFFDBC99B, 2
                    );

                session.State.IsAccountLocked = false;

                return;
            }
            else
            {
                if (verifyResult.TrustLastHwid)
                {
                    string lastHwid = DbManager.FilterDB.AccountLockGetLastHwid(session.State.CharDataRecord.AccountJID);
                    if (lastHwid == session.State.Hwid)
                    {
                        FilterClientMsgBuilder.SendTopAndSysMsg(
                            session, ConfigManager.MessageStrings.LoggedInFromRecentHwidAccountUnlocked, AutoTopMsgType.Warning,
                            0xFFDBC99B, 2
                            );

                        session.State.IsAccountLocked = false;
                        return;
                    }
                }

                if (verifyResult.IsLocked)
                {
                    FilterClientMsgBuilder.SendTopAndSysMsg(
                           session, ConfigManager.MessageStrings.YourAccountIsLockedEnterSecondaryPass, AutoTopMsgType.Warning,
                           0xFFDBC99B, 2
                           );

                    var stateMsg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                    stateMsg.Write(FilterClientAckMsgType.PinLockState);
                    stateMsg.Write<bool>(true);
                    session.SendMessage(ProxyEndpoint.Client, stateMsg);

                    session.State.IsAccountLocked = true;
                }
                else
                {
                    session.State.IsAccountLocked = false;
                    FilterClientMsgBuilder.SendTopAndSysMsg(
                           session, ConfigManager.MessageStrings.AccountUnlockSuccess, AutoTopMsgType.Warning,
                           0xFFDBC99B, 2
                           );

                }
            }



            //NOTE: When GUI added, send message for client to show the GUI for entering secondary password.
        }

        //NOTE: Password will be hashed before executing db query, so only basic checks for symbols / length 
        //are needed.
        public static bool CheckIsPasswordValid(AgentSession session, string password)
        {
            bool result = false;

            AccountLockVerifyResult verifyResult = DbManager.FilterDB.AccountLockVerify(
                session.State.CharDataRecord.AccountJID, password
            );

            if(!verifyResult.IsSet)
            {
                Logger.Warn($"Trying to verify account secondary password while it's not set - wth ?");
                return false;
            }

            if (verifyResult.IsValid)
                DbManager.FilterDB.AccountLockUpdateLastHwid(session.State.CharDataRecord.AccountJID, session.State.Hwid, false);

            return result = verifyResult.IsValid;
        }

        public static bool TrySetSecondaryPassword(AgentSession session, string password)
        {
            AccountLockVerifyResult verifyResult = DbManager.FilterDB.AccountLockVerify(
                session.State.CharDataRecord.AccountJID, password
            );

            //If the password is set, player should not be able to set  it until account unlocked.
            if (verifyResult.IsSet && session.State.IsAccountLocked)
                return false;

            bool result = DbManager.FilterDB.AccountLockSetPass(
                session.State.CharDataRecord.AccountJID, password
            );

            return result;
        }
    }
}
