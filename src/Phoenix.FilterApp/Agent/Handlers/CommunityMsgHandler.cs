using System;
using System.Threading.Tasks;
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
    class CommunityMsgHandler : AgentNetMsgHandler
    {
        private const int SendMemoReceiverNameMaxLen = 12;
        private const int SendMemoTextMaxLen = 1023;

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public CommunityMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
            engine.MsgHandlerManager.SetHandler(
                this,
                AgentMsgID.Remote.CommunityFriendInfo,
                AgentMsgID.Client.CommunitySendMemoRequest
                );
        }

        public override ProxyMsgResult Execute(
            ProxyEndpoint source, AgentSession session, Message msg
            )
        {
            if (msg.ID == AgentMsgID.Remote.CommunityFriendInfo)
                return HandleFriendInfo(session);

            if (msg.ID == AgentMsgID.Client.CommunitySendMemoRequest)
                return HandleSendMemoRequest(session, msg);

            Logger.Debug($"{nameof(CommunityMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleFriendInfo(AgentSession session)
        {
            if (session.State.IsFirstSpawn)
            {
                session.State.IsSpawned = true;
                session.State.FirstSpawnTime = DateTime.Now;

                MessageStringsConfig msgStrCfg = ConfigManager.MessageStrings;

                /*
                if (!session.State.IsHwidVerified)
                {
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgStrCfg.HwidValidationFailed);
                    return ProxyMsgResult.Disconnect;
                }
                */
                //Send the welcome notice.
                string noticeText = msgStrCfg.WelcomeNotice.Replace("{charname}", session.State.CharName);

                bool useNewSystem = false;
                if (useNewSystem)
                {
                    FilterClientMsgBuilder.SendTopMsg(session, noticeText, AutoTopMsgType.Warning);
                }
                else
                {
                    var welcomeMsg = new Message(AgentMsgID.Remote.ChatUpdate);
                    welcomeMsg.Write(ChatType.Notice);
                    welcomeMsg.WriteStringASCII(noticeText);
                    this.Engine.SendMessage(ProxyEndpoint.Client, session, welcomeMsg);
                }

                //Log HWID.
                DbManager.FilterDB.HwidAddLog(
                    session.State.DBID, session.State.Hwid, session.RemoteAddress
                );

                DbManager.FilterDB.UpdatePlayerOnlineState(session.State.DBID, session.State.CharName, isOnline: true);

                session.State.IsFirstSpawn = false;
            }

            FilterGsMsgBuilder.SendCurrentRegionRequest(Engine, session);
            FilterGsMsgBuilder.SendSessionInfo(Engine, session);

            return ProxyMsgResult.PassThrough;
            //return await SpawnManager.PerformOnCharSpawnActionsAsync(this.Engine, session, session.State.IsFirstSpawn);
        }


        private ProxyMsgResult HandleSendMemoRequest(AgentSession session, Message msg)
        {
            string targetCharname = msg.ReadStringASCII();
            string text = msg.ReadStringASCII();

            if (targetCharname.Length > SendMemoReceiverNameMaxLen || text.Length > SendMemoTextMaxLen)
            {
                Logger.Warn(
                    $"{nameof(HandleSendMemoRequest)} - target or text len > max. Player will be disconnected. CharName = {session.State.CharName}."
                    );

                return ProxyMsgResult.Disconnect;
            }

            return ProxyMsgResult.PassThrough;
        }

    }
}
