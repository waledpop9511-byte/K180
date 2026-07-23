using System.Linq;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    class CosMsgHandler : AgentNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public CosMsgHandler(AgentNetEngine engine) : base(engine)
        {
            engine.MsgHandlerManager.SetHandler(this,
                AgentMsgID.Client.CosTerminationRequest,
                AgentMsgID.Client.CosUpdateMountState,
                AgentMsgID.Remote.CosUpdateMountState);

        }

        public override ProxyMsgResult Execute(ProxyEndpoint source, AgentSession session, Message msg)
        {
            if (msg.ID == AgentMsgID.Client.CosTerminationRequest)
                return HandleCosTerminationRequest(session, msg);

            if (msg.ID == AgentMsgID.Client.CosUpdateMountState)
                return HandleCosUpdateMountStateReq(session, msg);

            if (msg.ID == AgentMsgID.Remote.CosUpdateMountState)
                return HandleCosUpdateMountStateResp(session, msg);

            Logger.Debug($"{nameof(CosMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleCosUpdateMountStateResp(AgentSession session, Message msg)
        {
            msg.Read(out byte res);
            if (res != 1)
                return ProxyMsgResult.PassThrough;

            msg.Read(out int ownerGameID);
            msg.Read(out byte mountState); //0 = dismount, 1 = mount
            msg.Read(out int cosGameID);

            if (mountState == 1 && ownerGameID == session.State.GameID)
            {
                session.State.RideCosGameID = cosGameID;
            }

            return ProxyMsgResult.PassThrough;
        }

        //NOTE: Cos pets cannot be used in dungeons, so there is no problem with updating current region id from here from DB.
        private ProxyMsgResult HandleCosTerminationRequest(AgentSession session, Message msg)
        {
            RegionRestrictionConfig cfg = ConfigManager.RegionRestrictions;

            //TODO: Prevent cheating by updating cur region from db by doing any cos termination req, ofc if necessary.
            //Cur region needs to be refreshed by db. Job pets cannot be equiped in instance worlds so..
            session.State.TryRefreshCharDataRecord(useDbRegion: true);

            //The character is not on job, nothing to do here.
            if (!session.State.CharDataRecord.IsOnJob)
                return ProxyMsgResult.PassThrough;

            if (!session.State.CharDataRecord.IsHavingJobPetAndGoods)
                return ProxyMsgResult.PassThrough;

            bool terminationRestricted = cfg.RegionRestrictions.Any(
                def => def.RegionID == session.State.CurRegionID &&
                def.DisableTradeGoodsDrop
                );

            if (terminationRestricted)
            {
                MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.CosCannotBeTerminated);
                return ProxyMsgResult.Block;
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleCosUpdateMountStateReq(AgentSession session, Message msg)
        {
            msg.Read(out byte mountState);
            msg.Read(out uint mountGameID);

            //Mounting
            if (mountState == 0x01)
            {
                BasicLimitConfig cfg = ConfigManager.BasicLimits;

                if (cfg.DisableFellowPetOnJob && session.State.CharDataRecord.IsOnJob)
                {
                    if (session.State.FellowPetGameID == mountGameID)
                    {
                        MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                        FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.CannotMountFellowPetOnJob);

                        return ProxyMsgResult.Block;
                    }
                }
            }
            return ProxyMsgResult.PassThrough;
        }
    }
}
