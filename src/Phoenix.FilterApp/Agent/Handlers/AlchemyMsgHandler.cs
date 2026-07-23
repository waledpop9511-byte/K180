using System;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    //NOTE: Not completely parsed.
    class AlchemyMsgHandler : AgentNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public AlchemyMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
            engine.MsgHandlerManager.SetHandler(this,
                AgentMsgID.Client.AlchemyReinforceRequest,
                AgentMsgID.Client.AlchemyDisjoinRequest,
                AgentMsgID.Client.AlchemyDismantleRequest
                );
        }

        public override ProxyMsgResult Execute(ProxyEndpoint source, AgentSession session, Message msg)
        {
            if (msg.ID == AgentMsgID.Client.AlchemyReinforceRequest)
                return HandleAlchemyReinforceRequest(session, msg);
            if (msg.ID == AgentMsgID.Client.AlchemyDismantleRequest)
                return HandleAlchemyDismantleRequest(session, msg);
            if (msg.ID == AgentMsgID.Client.AlchemyDisjoinRequest)
                return HandleAlchemyDisjoinRequest(session, msg);

            Logger.Debug($"{nameof(AlchemyMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleAlchemyReinforceRequest(AgentSession session, Message msg)
        {
            if (ConfigManager.Misc.EnableAccountLockSys && session.State.IsAccountLocked)
            {
                FilterClientMsgBuilder.SendTopMsg(
                    session, ConfigManager.MessageStrings.YourAccountLocked, AutoTopMsgType.Warning
                    );

                return ProxyMsgResult.Block;
            }

            try
            {
                msg.Read(out byte unk1); // 2 is what are looking for
                msg.Read(out byte unk2); // 3 is what we are looking for (3 = normal elixir? and 8 is adv elixir appearently)
                msg.Read(out byte unk3);
                msg.Read(out byte slotIndex);

                //We don't care about this packet if this expr is true.
                //unk2  = 3 -> normal elixir, 8 = adv
                if (unk1 != 2 || unk2 != 3)
                    return ProxyMsgResult.PassThrough;


                BasicLimitConfig basicLimitCfg = ConfigManager.BasicLimits;
                MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

                ItemInfoDbRecord itemInfo = DbManager.FilterDB.GetItemInfo(session.State.DBID, slotIndex);

                //TODO: Notify player that the item has max plus allowed on the server.
                if (itemInfo.PlusValue >= basicLimitCfg.MaxAlchemyPlus)
                {
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.MaxItemPlusReached);
                    return ProxyMsgResult.Block;
                }
            }
            catch (Exception ex)
            {
                return ProxyMsgResult.PassThrough;
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleAlchemyDisjoinRequest(AgentSession session, Message msg)
        {
            if (ConfigManager.Misc.EnableAccountLockSys && session.State.IsAccountLocked)
            {
                FilterClientMsgBuilder.SendTopMsg(
                    session, ConfigManager.MessageStrings.YourAccountLocked, AutoTopMsgType.Warning
                    );

                return ProxyMsgResult.Block;
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleAlchemyDismantleRequest(AgentSession session, Message msg)
        {
            if (ConfigManager.Misc.EnableAccountLockSys && session.State.IsAccountLocked)
            {
                FilterClientMsgBuilder.SendTopMsg(
                    session, ConfigManager.MessageStrings.YourAccountLocked, AutoTopMsgType.Warning
                    );

                return ProxyMsgResult.Block;
            }
             
            return ProxyMsgResult.PassThrough;
        }
    }
}
