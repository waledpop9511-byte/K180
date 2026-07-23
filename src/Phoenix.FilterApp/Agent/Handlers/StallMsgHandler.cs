using NLog;
using Phoenix.Data.Config;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    sealed class StallMsgHandler : AgentNetMsgHandler
    {
        private enum StallAction : byte
        {
            Leave = 1,
            Enter = 2,
            Buy = 3,
        }

        public enum StallUpdateType : byte
        {
            UpdateItem = 1,
            AddItem = 2,
            RemoveItem = 3,
            State = 5,
            Message = 6,
            Name = 7,
        }

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public StallMsgHandler(AgentNetEngine engine) : base(engine)
        {
            engine.MsgHandlerManager.SetHandler(
                this,
                  AgentMsgID.Client.StallCreateRequest,
                  AgentMsgID.Client.StallUpdateRequest,
                  AgentMsgID.Remote.StallTalkResponse,
                 //AgentMsgID.Remote.StallActionUpdate,
                  AgentMsgID.Remote.StallLeaveResponse,
                  AgentMsgID.Remote.StallDestroy,
                  AgentMsgID.Remote.StallCreateResponse,
                  AgentMsgID.Client.StallItemBuyRequest
                  );
        }

#pragma warning disable CS1998 // Async method lacks 'await' operators and will run synchronously
        public override ProxyMsgResult Execute(
#pragma warning restore CS1998 // Async method lacks 'await' operators and will run synchronously
           ProxyEndpoint source, AgentSession session, Message msg)
        {
            if (msg.ID == AgentMsgID.Client.StallCreateRequest)
                return HandleStallCreateRequest(session, msg);

            if (msg.ID == AgentMsgID.Remote.StallTalkResponse)
                return HandleStallTalkResponse(session, msg);

            //if (msg.ID == AgentMsgID.Remote.StallActionUpdate)
            //    return HandleStallActionUpdate(session, msg);


            if (msg.ID == AgentMsgID.Remote.StallLeaveResponse)
                return HandleStallLeaveResponse(session, msg);

            if (msg.ID == AgentMsgID.Remote.StallDestroy)
                return HandleStallDestroyResponse(session, msg);

            if (msg.ID == AgentMsgID.Remote.StallCreateResponse)
                return HandleStallCreateResponse(session, msg);

            if (msg.ID == AgentMsgID.Client.StallUpdateRequest)
                return HandleStallUpdateRequest(session, msg);

            if (msg.ID == AgentMsgID.Client.StallItemBuyRequest)
                return HandleStallBuyItemRequest(session);

            Logger.Debug($"{nameof(StallMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleStallCreateRequest(AgentSession session, Message msg)
        {
            //NOTE: Currently locking *all* actions.
            if (ConfigManager.Misc.EnableAccountLockSys && session.State.IsAccountLocked)
            {
                FilterClientMsgBuilder.SendTopMsg(
                    session, ConfigManager.MessageStrings.YourAccountLocked, AutoTopMsgType.Warning
                    );

                return ProxyMsgResult.Block;
            }

            const int AdhocNameMaxLen = 70;

            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
            if (CooldownManager.IsOnBattleState(session))
            {
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ActionNotAllowed);
                return ProxyMsgResult.Block;
            }

            string origNameA = msg.ReadStringASCII();

            if (origNameA.Length > AdhocNameMaxLen)
                return ProxyMsgResult.Block;

            //Possibly sent by a tool/bot.
            if (msg.RemainRead == 0)
                return ProxyMsgResult.PassThrough;

            string newNameW = msg.ReadStringUnicode();

            if (newNameW.Length > AdhocNameMaxLen)
                return ProxyMsgResult.Block;

            //Send message that is handled by gs.
            var origMsg = new Message(AgentMsgID.Client.StallCreateRequest);
            origMsg.WriteStringASCII(origNameA);
            session.SendMessage(ProxyEndpoint.Remote, origMsg);

            Message updateNameMsg = null;

            lock (session.State.StallInfo.Lock)
            {
                if (RefDataManager.StallCustomInfoMap.ContainsKey(session.State.GameID))
                    RefDataManager.StallCustomInfoMap[session.State.GameID].Name = newNameW;
                else RefDataManager.StallCustomInfoMap.TryAdd(session.State.GameID, new StallCustomInfo(newNameW, string.Empty));

                updateNameMsg = FilterClientMsgBuilder.BuildStallInfoUpdateMsg(
                    StallInfoUpdateType.Name, session.State.GameID, newNameW
                    );
            }

            ServiceManager.BroadcastToAllAgentClients(updateNameMsg);

            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleStallTalkResponse(AgentSession session, Message msg)
        {
            msg.Read(out byte result);
            if (result != 1)
                return ProxyMsgResult.PassThrough;

            msg.Read(out int uniqueID);

            lock(session.State.StallInfo.Lock)
            {
                //Logger.Info("stall talk response for {0}", session.State.CharName);
                session.State.StallInfo.UniqueID = uniqueID;
            }
            
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleStallActionUpdate(AgentSession session, Message msg)
        {
            msg.Read(out StallAction action);

            if(action == StallAction.Enter)
            {
                msg.Read(out int gameID);

                lock(session.State.StallInfo.Lock)
                {
                    if (ServiceManager.TryGetAgentSessionByGameID(out AgentSession eneteredSession, gameID))
                        eneteredSession.State.StallInfo.UniqueID = session.State.StallInfo.UniqueID;

                    if (!session.State.StallInfo.PlayerGameIDs.Contains(gameID))
                        session.State.StallInfo.PlayerGameIDs.Add(gameID);
                }

                return ProxyMsgResult.PassThrough;
            }

            if(action == StallAction.Leave)
            {
                msg.Read(out int gameID);

                lock (session.State.StallInfo.Lock)
                {
                    if (ServiceManager.TryGetAgentSessionByGameID(out AgentSession leftSession, gameID))
                        leftSession.State.StallInfo.Reset();

                    if (session.State.StallInfo.PlayerGameIDs.Contains(gameID))
                        session.State.StallInfo.PlayerGameIDs.Remove(gameID);
                }

                return ProxyMsgResult.PassThrough;
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleStallLeaveResponse(AgentSession session, Message msg)
        {
            //Logger.Info("stall leave response for {0}", session.State.CharName);

            msg.Read(out byte result);
            session.State.StallInfo.Reset();
            return ProxyMsgResult.PassThrough;
        }

        //other stall gets destroyed, but info reset (nearby)
        //yes, this is executed for each player who 'sees' stall but does not rly matter..
        private ProxyMsgResult HandleStallDestroyResponse(AgentSession session, Message msg)
        {
            msg.Read(out int gameID);
            RefDataManager.StallCustomInfoMap.TryRemove(gameID, out _);

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleStallCreateResponse(AgentSession session, Message msg)
        {
            msg.Read(out byte result);

            if (result == 1)
            {
                lock (session.State.StallInfo.Lock)
                {
                    if (RefDataManager.StallCustomInfoMap.ContainsKey(session.State.GameID))
                    {
                        var updateMsg = FilterClientMsgBuilder.BuildStallInfoUpdateMsg(StallInfoUpdateType.Name,
                            session.State.GameID, RefDataManager.StallCustomInfoMap[session.State.GameID].Name);
                        ServiceManager.BroadcastToAllAgentClients(updateMsg);
                    }

                    //Logger.Info("stall create response for {0}", session.State.CharName);
                    session.State.StallInfo.UniqueID = session.State.GameID;
                }
                
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleStallUpdateRequest(AgentSession session, Message msg)
        {
            msg.Read(out StallUpdateType type);

            if(type == StallUpdateType.Name)
            {
                //[string]
                return ProxyMsgResult.PassThrough;
            }

            if(type == StallUpdateType.Message)
            {
                //[string]
                return ProxyMsgResult.PassThrough;
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleStallBuyItemRequest(AgentSession session)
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
