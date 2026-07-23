using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Managers
{
    class FilterGsMsgBuilder
    {
        public static void SendCurrentRegionRequest(AgentNetEngine engine, AgentSession session)
        {
            var regionReq = new Message(FilterGsMsgID.Client.FilterGsReq);
            regionReq.WriteStringASCII(FilterGsMsgID.FilterApiKey);
            regionReq.Write(FilterGsReqMsgType.CurrentRegion);
            regionReq.Write<int>(session.State.DBID);
            engine.SendMessage(ProxyEndpoint.Remote, session, regionReq);
        }

        public static void SendSessionInfo(AgentNetEngine engine, AgentSession session)
        {
            var req = new Message(FilterGsMsgID.Client.FilterGsReq);
            req.WriteStringASCII(FilterGsMsgID.FilterApiKey);
            req.Write(FilterGsReqMsgType.SessionInfo);

            req.Write<int>(session.State.DBID);

            //External tool
            req.Write<bool>(session.State.IsUsingExternalTool);


            //Premium subscription
            CharMiscInfoDbRecord charMiscInfo = DbManager.FilterDB.GetCharMiscInfo(session.State.DBID);

            //write haspremium flag from db record if got it, otherwise just mark as false
            //so the packet is complete.
            req.Write<bool>(charMiscInfo != null && charMiscInfo.HasPremium);

            //12.05.2022
            req.WriteStringASCII(session.State.Hwid);

            engine.SendMessage(ProxyEndpoint.Remote, session, req);
        }


        public static void SendTeleportToTownRequest(AgentSession session)
        {
            var req = new Message(FilterGsMsgID.Client.FilterGsReq);
            req.WriteStringASCII(FilterGsMsgID.FilterApiKey);
            req.Write(FilterGsReqMsgType.TeleportToTown);
            req.Write<int>(session.State.DBID);
            session.SendMessage(ProxyEndpoint.Remote, req);
        }
    }
}
