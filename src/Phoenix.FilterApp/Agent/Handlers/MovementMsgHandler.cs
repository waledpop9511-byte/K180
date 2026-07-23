using System;
using System.Collections.Generic;
using System.IO;
using System.Linq;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.Data.Config.Protection;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Managers.IngameEvents;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    public enum TeleportType : byte
    {
        /// <summary>
        /// Town to town.
        /// </summary>
        Normal = 2,

        /// <summary>
        /// Instance quest dungeon, for example FGW, Roc Nest.
        /// </summary>
        InstanceQuestDungeon = 3,
    }

    public enum MovementAngleAction : byte
    {
        Obsolete = 0,
        Forward = 1
    }

    sealed class MovementMsgHandler : AgentNetMsgHandler
    {
        private struct PointPos
        {
            public float PosX;
            public float PosY;

            public PointPos(float x, float y)
            {
                PosX = x;
                PosY = y;
            }
        }


        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public MovementMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
            engine.MsgHandlerManager.SetHandler(this,
               AgentMsgID.Client.TeleportRequest,
               AgentMsgID.Client.MovementRequest,
               AgentMsgID.Remote.EntityUpdatePosition,
               AgentMsgID.Remote.MovementResponse,
               AgentMsgID.Remote.EntityUpdateAngle,
               AgentMsgID.Remote.EntityUpdatePositionByArrowMovement
               );
        }

        public override ProxyMsgResult Execute(
            ProxyEndpoint source, AgentSession session, Message msg
            )
        {
            if (msg.ID == AgentMsgID.Client.TeleportRequest)
                return HandleTeleportRequest(session, msg);

            if (msg.ID == AgentMsgID.Client.MovementRequest)
                return HandleMovementRequest(session, msg);

            if (msg.ID == AgentMsgID.Remote.EntityUpdatePosition)
                return HandleEntityUpdatePosition(session, msg);

            if (msg.ID == AgentMsgID.Remote.MovementResponse)
                return HandleMovementResponse(session, msg);

            if (msg.ID == AgentMsgID.Remote.EntityUpdateAngle)
                return HandleEntityUpdateAngle(session, msg);

            if (msg.ID == AgentMsgID.Remote.EntityUpdatePositionByArrowMovement)
                return HandleEntityUpdatePositionByArrowMovement(session, msg);

            Logger.Debug($"{nameof(MovementMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        #region Hack for gate of the ruler entrance

        private static readonly List<short> GateOfRulerNearbyRegionIDs =
            new()
            {
                23406, 23662, 23663
            };

        private const int GateOfRulerRefID = 160;

        #endregion

        private ProxyMsgResult HandleTeleportRequest(AgentSession session, Message msg)
        {
            msg.Read(out uint tpGameID);
            msg.Read(out TeleportType tpType);

            //We only support town to town and instance teleport atm (for roc).
            if (tpType != TeleportType.Normal && tpType != TeleportType.InstanceQuestDungeon)
                return ProxyMsgResult.PassThrough;

            int tpRefID = 0;

            if (tpType == TeleportType.Normal)
                msg.Read(out tpRefID);

            if (tpType == TeleportType.InstanceQuestDungeon)
            {
                msg.Read(out byte layerID);

                //Only interested in the case when player is near gates of ruler.
                if (!GateOfRulerNearbyRegionIDs.Any(regionID => regionID == session.State.CurRegionID))
                    return ProxyMsgResult.PassThrough;

                tpRefID = GateOfRulerRefID;

                //Logger.Info("The gate is ruler gate, 160.. checking.");
            }

            TeleportRestrictionType reason =
                MovementManager.CheckTeleportUseRestriction(
                    session, tpRefID
                );

            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            if (reason != TeleportRestrictionType.None)
            {
                string msgStr = "[teleport restricted]";

                switch (reason)
                {
                    case TeleportRestrictionType.HwidLimit:
                        msgStr = msgCfg.TeleportHwidLimitReached;
                        break;
                    case TeleportRestrictionType.AllowOnlyOnJob:
                        msgStr = msgCfg.TeleportAllowedOnlyOnJob;
                        break;
                    case TeleportRestrictionType.AllowDueTime:
                        msgStr = msgCfg.TeleportCannotUseAtThisTime;
                        break;
                    case TeleportRestrictionType.Cooldown:
                        msgStr = msgCfg.YouAreUsingThisTeleportTooFast;
                        break;
                    case TeleportRestrictionType.EventWorldPlayTime:
                        msgStr = msgCfg.EventPlayTimeLimitReached;
                        break;
  
                }

                var noticeMsg = FilterClientMsgBuilder.BuildTopMsg(msgStr, AutoTopMsgType.Quest);
                session.SendMessage(ProxyEndpoint.Client, noticeMsg);
                return ProxyMsgResult.Block;
            }

            //24.08.2022 update, probably move it to CheckTeleportUseRestrictionAsync() later
            (bool canEnter, string restrictionMsg) dbCheckRes = DbManager.FilterDB.OnTeleportReqCheckCanEnterGate(
                session.State.DBID, tpRefID
            );

            if(!dbCheckRes.canEnter)
            {
                var noticeMsg = FilterClientMsgBuilder.BuildTopMsg(dbCheckRes.restrictionMsg, AutoTopMsgType.Quest);
                session.SendMessage(ProxyEndpoint.Client, noticeMsg);
                return ProxyMsgResult.Block;
            }

            //=============================================================================================
            //Other, custom restrictions for events etc.. not 'normal' tp restrictions.

            foreach (var evType in IngameEventManager.ManagedEventTypes)
            {
                ProxyMsgResult res = IngameEventManager.PerformEventZoneJoinCheck(
                    evType, session, isUsingReverse: false, ReverseScrollOption.None, tpRefID
                );

                if (res != ProxyMsgResult.PassThrough)
                    return res;
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleMovementRequest(AgentSession session, Message msg)
        {
            session.State.LastNonAfkActionTime = DateTime.Now;
            session.State.UpdateAfkState(false);

            bool canBeInParty = PartyManager.CanBeInPartyAtThisTime(session, session);
            if(!canBeInParty && session.State.IsInParty)
            {
                var leaveReq = new Message(AgentMsgID.Client.PartyLeaveRequest);
                session.SendMessage(ProxyEndpoint.Remote, leaveReq);
                return ProxyMsgResult.PassThrough;
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleEntityUpdateAngle(AgentSession session, Message msg)
        {
            msg.Read(out int gameID);

            if (gameID == session.State.GameID)
            {
                bool canBeInParty = PartyManager.CanBeInPartyAtThisTime(session, session);
                if (!canBeInParty && session.State.IsInParty)
                {
                    var leaveReq = new Message(AgentMsgID.Client.PartyLeaveRequest);
                    session.SendMessage(ProxyEndpoint.Remote, leaveReq);
                    return ProxyMsgResult.PassThrough;
                }
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleEntityUpdatePositionByArrowMovement(AgentSession session, Message msg)
        {
            msg.Read(out int gameID);
       

            if (gameID == session.State.GameID)
            {
                msg.Read(out short regionID);
                session.State.CurRegionID = regionID;

                bool canBeInParty = PartyManager.CanBeInPartyAtThisTime(session, session);
                if (!canBeInParty && session.State.IsInParty)
                {
                    var leaveReq = new Message(AgentMsgID.Client.PartyLeaveRequest);
                    session.SendMessage(ProxyEndpoint.Remote, leaveReq);
                    return ProxyMsgResult.PassThrough;
                }
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleEntityUpdatePosition(AgentSession session, Message msg)
        {
            msg.Read(out short regionID);

            //Last 4 bytes is the unique id of the entity.
            msg.Seek(sizeof(int), SeekOrigin.End);

            msg.Read(out int gameID);

            if (gameID != session.State.GameID)
                return ProxyMsgResult.PassThrough;


            session.State.CurRegionID = regionID;

            bool canBeInParty = PartyManager.CanBeInPartyAtThisTime(session, session);
            if (!canBeInParty && session.State.IsInParty)
            {
                var leaveReq = new Message(AgentMsgID.Client.PartyLeaveRequest);
                session.SendMessage(ProxyEndpoint.Remote, leaveReq);
                return ProxyMsgResult.PassThrough;
            }

            //Logger.Trace($"Char cur region updated by entity position update. New region [{regionID}].");

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleMovementResponse(AgentSession session, Message msg)
        {
            static PointPos ReadDestCoordinates(ushort regionID, Message msg)
            {
                PointPos res = new(0.0f, 0.0f);
                try
                {
                    if (regionID < short.MaxValue)
                    {
                        msg.Read(out ushort offsetX);
                        msg.Read(out ushort offsetY);
                        msg.Read(out ushort offsetZ);
                        res = new PointPos(offsetX / 10, offsetZ / 10);
                    }
                    else
                    {
                        msg.Read(out uint offsetX);
                        msg.Read(out uint offsetY);
                        msg.Read(out uint offsetZ);
                        res = new PointPos(offsetX / 10, offsetZ / 10);
                    }
                }
                catch (Exception ex)
                {
                    Logger.Warn(ex, "Exception occoured while parsing dest coordinates.");
                }
                return res;
            }

            static PointPos ReadSrcCoordinates(ushort regionID, Message msg)
            {
                PointPos res = new(0.0f, 0.0f);
                try
                {
                    if (regionID < short.MaxValue)
                    {
                        msg.Read(out ushort offsetX);
                        msg.Read(out uint offsetY);
                        msg.Read(out ushort offsetZ);
                        res = new PointPos(offsetX / 100, offsetZ / 100);
                    }
                    else
                    {
                        msg.Read(out uint offsetX);
                        msg.Read(out uint offsetY);
                        msg.Read(out uint offsetZ);
                        res = new PointPos(offsetX / 100, offsetZ / 100);
                    }
                }
                catch (Exception ex)
                {
                    Logger.Warn(ex, "Exception occoured while parsing source coordinates.");
                }
                return res;
            }

#pragma warning disable CS8321 // Local function is declared but never used
            static double GetDistance(double x1, double y1, double x2, double y2) =>
                Math.Sqrt(Math.Pow((x2 - x1), 2) + Math.Pow((y2 - y1), 2));
#pragma warning restore CS8321 // Local function is declared but never used

            try
            {
                msg.Read(out int gameID);

                if (gameID != session.State.GameID && gameID != session.State.RideCosGameID)
                    return ProxyMsgResult.PassThrough;



                PointPos destPos = new PointPos(0, 0);
                PointPos srcPos;

                msg.Read(out bool hasDestination);

                if (hasDestination)
                {
                    msg.Read(out short regionID);
                    session.State.CurRegionID = regionID;
                    destPos = ReadDestCoordinates((ushort)regionID, msg);
                }
                else
                {
                    msg.Read(out byte angleAction);
                    msg.Read(out ushort angle);
                }

                msg.Read(out bool hasSource);

                if(!hasSource)
                {
                    //use dest pos
                   
                    session.State.LastPosX = destPos.PosX;
                    session.State.LastPosZ = destPos.PosY;
                }
 
                if (hasSource)
                {
                    msg.Read(out ushort regionID);
                    srcPos = ReadSrcCoordinates(regionID, msg);

                    //We don't care about the rest (coords of src pos).
                    session.State.CurRegionID = (short)regionID;
                    session.State.LastPosX = srcPos.PosX;
                    session.State.LastPosZ = srcPos.PosY;
                    


                    ExtToolsConfig extToolsCfg = ConfigManager.ExtTools;
                    MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

                    if (extToolsCfg.EnableSystem && session.State.IsUsingExternalTool)
                    {
                        if (extToolsCfg.EnableExtToolRegionRestrictions)
                        {
                            bool isExcludedRegion = extToolsCfg.ExtToolCheckExcludedRegions.Contains(session.State.CurRegionID);

                            if (!isExcludedRegion)
                            {
                                if (extToolsCfg.RestrictedRegionIDs.Contains(session.State.CurRegionID))
                                {
                                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ExtToolsNotAllowedInCurRegion);
                                    return ProxyMsgResult.Disconnect;
                                }
                            }
                        }
                    }


                    /*
                    //TODO: Check performance.
                    RegionRestrictionConfig regionRetrictionCfg = ConfigManager.GetRegionRestrictionsConfig();

                    
                    RegionRestrictionDef restriction = regionRetrictionCfg.RegionRestrictions.
                        FirstOrDefault(restriction => restriction.RegionID == regionID);

                    if (restriction != null)
                    {
                        //int nOnJobHwidCount = SecurityManager.GetTotalPlayersOnJobByHwid(session.State.Hwid);
                        int nTotalHwidCount = SecurityManager.GetTotalPlayersByHwid(session.State.Hwid);

                        
                        if (nOnJobHwidCount > restriction.HwidLimitForInteractionBlockInJobMode)
                        {
                            var limitMsg = FilterClientMsgBuilder.BuildTopMsg(msgCfg.JobHwidLimitReachedInThisRegion, AutoTopMsgType.Quest);
                            this.Engine.SendMessage(ProxyEndpoint.Client, session, limitMsg);
                            return ProxyMsgResult.Block;
                        }
                        

                        if (nTotalHwidCount > restriction.HwidLimitNormal)
                        {
                            var limitMsg = FilterClientMsgBuilder.BuildTopMsg(msgCfg.HwidLimitReached, AutoTopMsgType.Quest);
                            this.Engine.SendMessage(ProxyEndpoint.Client, session, limitMsg);
                            return ProxyMsgResult.Disconnect;
                        }
                    }

                    */
                }
                else
                {
                    srcPos = new PointPos(session.State.LastPosX, session.State.LastPosZ);
                }
            }
            catch (Exception ex)
            {
                Logger.Warn(ex, "Exception occoured while parsing movement response.");
            }

            bool canBeInParty = PartyManager.CanBeInPartyAtThisTime(session, session);
            if (!canBeInParty && session.State.IsInParty)
            {
                var leaveReq = new Message(AgentMsgID.Client.PartyLeaveRequest);
                session.SendMessage(ProxyEndpoint.Remote, leaveReq);
                return ProxyMsgResult.PassThrough;
            }
            return ProxyMsgResult.PassThrough;
        }
    }
}
