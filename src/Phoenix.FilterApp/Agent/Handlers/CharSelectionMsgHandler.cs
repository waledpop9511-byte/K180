using System.Threading.Tasks;
using NLog;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    /// <summary>
    /// If the character name sent in the enter game packet does not belong to account 
    /// then server files will disconnect the abuser anyway.
    /// </summary>
    class CharSelectionMsgHandler : AgentNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public CharSelectionMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
            engine.MsgHandlerManager.SetHandler(
                this,
                AgentMsgID.Client.CharSelectionEnterGameRequest,
                AgentMsgID.Remote.CharSelectionEnterGameResponse,
                AgentMsgID.Remote.CharSelectionResponse);
        }

        public override ProxyMsgResult Execute(
            ProxyEndpoint source, AgentSession session, Message msg
            )
        {
            if (msg.ID == AgentMsgID.Client.CharSelectionEnterGameRequest)
                return HandleEnterGameRequest(session, msg);

            //Maybe cheating possible, so better check src.
            if (msg.ID == AgentMsgID.Remote.CharSelectionEnterGameResponse && source == ProxyEndpoint.Remote)
                return HandleEnterGameResponse(session, msg);

            if (msg.ID == AgentMsgID.Remote.CharSelectionResponse && source == ProxyEndpoint.Remote)
                return HandleCharSelectionResponse(session, msg);

            Logger.Debug($"{nameof(CharSelectionMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleCharSelectionResponse(AgentSession session, Message msg)
        {
            //Logger.Warn("Dumping 0xB007 shard ack");
            //Logger.Warn(msg.GetBytes().GetHexDump());

            /* Obsolete after 22.02.2022 hwid system update
            //Request the HWID.
            var hwidReqMsg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            hwidReqMsg.Write(FilterClientAckMsgType.RequestHwidInfo);
            this.Engine.SendMessage(ProxyEndpoint.Client, session, hwidReqMsg);
            */

            //Only when the char list is being sent..
            if (msg.Read<byte>() == 0x02)
            {
                //Logger.Info("Sending char chat info msgs...");
                FilterClientMsgBuilder.SendCharIconInfoMsgs(session);
                FilterClientMsgBuilder.SendCharNameColors(session, onlyNonUpdated: false);
                FilterClientMsgBuilder.SendHidePlayerInfoRegions(session);
                FilterClientMsgBuilder.SendStallInfoList(session);
                FilterClientMsgBuilder.SendPartyMatchInfoList(session);
            }

#if TRUE == FALSE
            //List<short> hideClothRegionIDs = RefDataManager.GetHideClothRegionIDs();
            //List<AgentSession> sessions = ServiceManager.GetAgentSessionsByRegionIDs(hideClothRegionIDs);

            List<short> hideClothRegionIDs = RefDataManager.GetHideClothRegionIDs();

            var clothMsg = new Message(0x1338);

            clothMsg.Write<int>(hideClothRegionIDs.Count);

            foreach (short regionID in hideClothRegionIDs)
                clothMsg.Write<short>(regionID);

            this.Engine.SendMessage(ProxyEndpoint.Client, session, clothMsg, true);

            Logger.Info("Sent hide cloth regions ids.");

#endif


            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleEnterGameRequest(AgentSession session, Message msg)
        {
            string charname = msg.ReadStringASCII();

            if (SecurityManager.IsSqlInjectionString(charname))
            {
                Logger.Warn(
                    $"Someone is trying to sql-inject charname (on char selection). Attacker IP [{session.RemoteAddress}].");

                return ProxyMsgResult.Disconnect;
            }

            session.State.CharName = charname;

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleEnterGameResponse(AgentSession session, Message msg)
        {
            msg.Read(out byte result);

            //TODO: Maybe, disconnect player ?
            if (result != 1)
                return ProxyMsgResult.PassThrough;

            session.State.DBID = DbManager.FilterDB.GetCharDBID(session.State.CharName);

            //Logger.Trace($"Char DBID assigned. DBID [{session.State.DBID}].");

            if (!session.State.TryRefreshCharDataRecord(useDbRegion: true))
                return ProxyMsgResult.Disconnect;

            /*
            //HWID check.
            if (session.State.CharDataRecord.IsOnJob)
            {
                ProtectionConfig protectionCfg = ConfigManager.GetProtectionConfig(this.Engine.RefServerID);

                int loggedInCount = SecurityManager.GetTotalPlayersOnJobByHwid(session.State.Hwid);

                if (loggedInCount >= protectionCfg.MaxPlayersOnJobPerPC)
                {
                    //TODO: Notify player that the hwid limit is reached
                    return ProxyMsgResult.Disconnect;
                }

            }
            */

            return ProxyMsgResult.PassThrough;
        }
    }
}
