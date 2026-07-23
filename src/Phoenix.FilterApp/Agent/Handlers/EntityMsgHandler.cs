using System;
using System.IO;
using NLog;
using Phoenix.Data.Config.Agent;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    #region State update, 0x30BF

    public enum EntityStateType : byte
    {
        LifeState = 0,
        MotionState = 1,
        BodyState = 4,
        PvpState = 7,
        BattleState = 8,
        ScrollState = 11
    }

    public enum EntityMotionState : byte
    {
        Stand = 0,
        Walk = 1,
        Run = 3,
        Sit = 4,
    }

    public enum EntityLifeState : byte
    {
        Alive = 1,
        Dead = 2,
        Disappeared = 3,
    }


    #endregion

    #region Status update, 0x3057

    public enum EntityStatusUpdateBitMask : byte
    {
        Health = 1,
        Mana = 2,
        BadEffect = 3
    }

    public enum EntityStatusUpdateSource : ushort
    {
        None = 0,
        Damage = 1,
        DotDamage = 2, //?
        Consume = 4,
        Reverse = 8,
        Regeneration = 16,
        Potion = 32,
        Heal = 64,
        Unknown128 = 128,
        BadEffect = 256
    }

    #endregion

    #region Action, 0xB070

    [Flags]
    public enum EntityActionFlag : byte
    {
        None = 0,
        Attack = 1,
        Teleport = 8,
    }

    public enum EntityHitType : byte
    {
        None = 0, //unknown
        Damage = 1,
        Blocked = 2,
        Knockdown = 4,
        Knockback = 5,
        Kill = 128
    }

    [Flags]
    public enum EntityDamageFlag : byte
    {
        Normal = 1,
        Critical = 2,
        Hwan = 4,
        Effect = 16
    }

    #endregion


    sealed class EntityMsgHandler : AgentNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public EntityMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
            engine.MsgHandlerManager.SetHandler(this,
                AgentMsgID.Remote.EntitySpawnSingle
                );

        }

        public override ProxyMsgResult Execute(
            ProxyEndpoint source, AgentSession session, Message msg)
        {
            if (msg.ID == AgentMsgID.Remote.EntitySpawnSingle)
                return HandleEntitySpawnSingle(session, msg);

            Logger.Debug($"{nameof(EntityMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }


        private ProxyMsgResult HandleEntitySpawnSingle(AgentSession session, Message msg)
        {
            msg.Read(out uint refObjID);

            RefObjDbRecord objInfo = RefDataManager.GetRefObjByID(refObjID);

            if (objInfo == null)
                return ProxyMsgResult.PassThrough;

            if (objInfo.Type == RefObjType.FellowPet)
            {
                msg.Read(out uint petGameID);

                msg.Seek(5, SeekOrigin.End);
                msg.Read(out uint ownerGameID);

                //Only do this for own game id.
                if (ownerGameID == session.State.GameID)
                {
                    //Logger.Info("RefObjID {0} petGameID {1} ownerGameID {2}", refObjID, petGameID, ownerGameID);
                    //Logger.Info("Real owner game id {0}", session.State.GameID);

                    session.State.FellowPetGameID = petGameID;

                    BasicLimitConfig cfg = ConfigManager.BasicLimits;

                    if (cfg.DisableFellowPetOnJob)
                    {
                        session.State.TryRefreshCharDataRecord(useDbRegion: false);

                        if (session.State.CharDataRecord.IsOnJob)
                        {
                            FilterClientMsgBuilder.SendCosUnsummonReq(Engine, session, petGameID);
                            return ProxyMsgResult.PassThrough;
                        }
                    }
                }
            }

            return ProxyMsgResult.PassThrough;
        }
    }
}
