using System;
using System.Collections.Generic;
using System.Linq;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;
using Phoenix.Shared.Extensions;

namespace Phoenix.FilterApp.Agent.Handlers
{
    public enum ObjectActionFlag : byte
    {
        Execute = 1,
        Cancel = 2,
    }

    public enum ObjectActionType : byte
    {
        NormalAttack = 1,
        ItemPick = 2,
        Trace = 3,
        UseSkill = 4,
        CancelBuff = 5
    }

    public enum BodyMode : byte
    {
        Normal = 0,
        //Actually, berserker.
        Hwan = 1,
        Untouchable = 2,
        Invicible = 3,
        InvisibleGameMaster = 4,
        //WTF is this?
        Berserker = 5,
        Stealth = 6,
        InvisibleSkill = 7
    }

    public enum ObjectActionTargetType : byte
    {
        None = 0,
        Entity = 1,
        Position = 2,
    }

    sealed class MiscMsgHandler : AgentNetMsgHandler
    {
        private const int JobAliasMaxTextLen = 12;

        private enum JobAliasFlag : byte
        {
            Check = 0,
            Apply = 1
        }

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public MiscMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
            engine.MsgHandlerManager.SetHandler(
                this,
               AgentMsgID.Client.ObjectActionRequest,
               AgentMsgID.Client.ChangeBodyModeRequest,
               AgentMsgID.Client.PingRequest,
               AgentMsgID.Remote.CharUpdateCelestialPosition,
               AgentMsgID.Client.GameReady,

               AgentMsgID.Client.JobCheckOrCreateAliasRequest,
               
               AgentMsgID.Client.AddStrengthStatRequest,
               AgentMsgID.Client.AddIntellectStatRequest


               //AgentMsgID.Remote.CharacterReset,

               // new MessageID(0x2002),
               );
        }

#pragma warning disable CS1998 // Async method lacks 'await' operators and will run synchronously
        public override ProxyMsgResult Execute(
#pragma warning restore CS1998 // Async method lacks 'await' operators and will run synchronously
            ProxyEndpoint source, AgentSession session, Message msg)
        {
            if (msg.ID == AgentMsgID.Client.ObjectActionRequest)
                return HandleObjectActionReq(session, msg);

            if (msg.ID == AgentMsgID.Client.ChangeBodyModeRequest)
                return HandleBodyModeChangeReq(session, msg);

            if (msg.ID == AgentMsgID.Client.PingRequest)
                return HandlePingRequest(session);

            if (msg.ID == AgentMsgID.Remote.CharUpdateCelestialPosition)
                return HandleCharCelestialPositionUpdate(session, msg);

            if (msg.ID == AgentMsgID.Client.GameReady)
                return HandleGameReadyRequest(session);

            if (msg.ID == AgentMsgID.Remote.CharacterReset)
                return HandleCharacterReset(session, msg);

            if (msg.ID == AgentMsgID.Client.JobCheckOrCreateAliasRequest)
                return HandleJobCheckOrCreateAliasRequest(session, msg);

            if (msg.ID == AgentMsgID.Client.AddStrengthStatRequest || msg.ID == AgentMsgID.Client.AddIntellectStatRequest)
                return HandleAddStatRequest(session, msg);

            Logger.Debug($"{nameof(FlagWorldMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleJobCheckOrCreateAliasRequest(AgentSession session, Message msg)
        {
            msg.Read(out uint npcGameID);
            msg.Read(out JobAliasFlag flag);
            string text = msg.ReadStringASCII();

            if (text.Length > JobAliasMaxTextLen)
            {
                Logger.Warn(
                    $"{nameof(HandleJobCheckOrCreateAliasRequest)} - text len > max. Player will be disconnected. CharName = {session.State.CharName}."
                    );

                return ProxyMsgResult.Disconnect;
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleObjectActionReq(AgentSession session, Message msg)
        {
            try
            {
                msg.Read(out ObjectActionFlag actionFlag);

                if (actionFlag != ObjectActionFlag.Execute)
                    return ProxyMsgResult.PassThrough;

                msg.Read(out ObjectActionType actionType);


                //NOTE: May be a performance impact?.
                if (actionType == ObjectActionType.UseSkill)
                {
                    session.State.LastNonAfkActionTime = DateTime.Now;
                    session.State.UpdateAfkState(false);

                    msg.Read(out int refSkillID);

                    #region Commented

                    RegionRestrictionConfig regionRestrictionCfg = ConfigManager.RegionRestrictions;
                    MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

                    /*
                    //TODO: Check performance.
                    RegionRestrictionDef restriction = regionRestrictionCfg.RegionRestrictions.
                        FirstOrDefault(restriction => restriction.RegionID == session.State.CurRegionID);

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

                    /*
                    //Done to prevent additional queries to db if this region has no restriction.
                    bool hasSkillRestriction = regionRestrictionCfg.RegionRestrictions.Any(
                        def =>
                        def.RegionID == session.State.CurRegionID &&
                        def.SkillRestrictions.Any(skillDef => skillDef.RefSkillID == refSkillID) &&
                        def.DisableSkill
                        );


                    //TODO: Notify player that he cannot use this skill at this region.
                    if (hasSkillRestriction)
                    {
                        FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ActionNotAllowed);
                        return ProxyMsgResult.Block;
                    }
                    */
                    #endregion

                    BasicLimitConfig limitCfg = ConfigManager.BasicLimits;

                    if (limitCfg.EnableSkillChainUsageCooldownSys)
                    {
                        //This ia chain "cooldown target" skill.
                        //Get list records that refer to the skill...
                        RefDataManager.TryGetSkillChainRecordsByRefSkillID(
                            refSkillID, out IEnumerable<SkillChainCooldownDbRecord> matchingRecords
                            );

                        //Filter out records, so only those which are "active" are here.
                        matchingRecords = matchingRecords.Where(
                            record => record.InitRefSkillID == session.State.LastSkillChainSkillRefID
                            );

                        foreach (SkillChainCooldownDbRecord matchingRecord in matchingRecords)
                        {
                            if (session.State.LastSkillChainInitSkillUsageTimes.TryGetValue(
                                session.State.LastSkillChainSkillRefID, out DateTime time
                                )
                                )
                            {
                                TimeSpan elapsed = (DateTime.Now - time);

                                if (elapsed.TotalMilliseconds <= matchingRecord.SkillCooldownMs)
                                {
                                    //The skill needs to be blocked.
                                    return ProxyMsgResult.Block;
                                }

                            }
                        }

                        bool isChainCooldownInitSkill = RefDataManager.IsSkillChainCooldownInitSkill(refSkillID);

                        if (isChainCooldownInitSkill)
                        {
                            //This is a skill that initiates the cooldown (next one after this *may* be the one that cooldown
                            //needs to be applied to).
                            session.State.LastSkillChainInitSkillUsageTimes[refSkillID] = DateTime.Now;
                            session.State.LastSkillChainSkillRefID = refSkillID;
                        }
                    }
                }


                if (actionType == ObjectActionType.CancelBuff)
                {
                    msg.Read(out int refSkillID);

                    if (RefDataManager.IsBuffCancellationBlocked(refSkillID))
                    {
                        MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                        FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ThisBuffCanNotBeCancelled);
                        return ProxyMsgResult.Block;
                    }

                    //2 = entity target ????
                }

                if (actionType == ObjectActionType.Trace)
                {
                    //Updating char data record shouldn't bdisae necessary - it's read on spawn.
                    //Since player enters job mode only after teleport bla bla...
                    BasicLimitConfig limitCfg = ConfigManager.BasicLimits;

                    if (limitCfg.DisableTraceOnJob && session.State.CharDataRecord.IsOnJob)
                    {
                        MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                        FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ActionNotAllowed);
                        return ProxyMsgResult.Block;
                    }

                    RegionRestrictionConfig regionRestrictionCfg = ConfigManager.RegionRestrictions;

                    bool hasTraceRestriction = regionRestrictionCfg.RegionRestrictions.Any(
                        def =>
                        def.RegionID == session.State.CurRegionID &&
                        def.DisableTrace
                        );

                    if (hasTraceRestriction)
                    {
                        MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                        FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ActionNotAllowed);
                        return ProxyMsgResult.Block;
                    }
                }


                if (actionType == ObjectActionType.NormalAttack || actionType == ObjectActionType.UseSkill)
                {
                    session.State.LastBattleTime = DateTime.Now;
                    return ProxyMsgResult.PassThrough;
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while parsing obj action req.");
                Logger.Warn("obj action req dump = " + msg.GetBytes().GetHexDump());
                return ProxyMsgResult.PassThrough;
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleBodyModeChangeReq(AgentSession session, Message msg)
        {
            RegionRestrictionConfig regionRestrictionCfg = ConfigManager.RegionRestrictions;
            BasicLimitConfig basicLimitCfg = ConfigManager.BasicLimits;

            msg.Read(out BodyMode mode);
            //Logger.Info("BodyMode Change = 0x{0:X}", mode);

            //Invicible/invisible exploit fix. Need to test because im not quite sure about
            //other possible valid body mode changes.
            if (mode != BodyMode.Hwan)
            {
                if (!session.State.CharDataRecord.IsGameMaster)
                {
                    Logger.Trace($"Non-game master attempted to enter [{mode}] body mode. Disconnecting.");

                    MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ExploitAbuserNotification);

                    return ProxyMsgResult.Disconnect;
                }
            }

            bool zerkRestricted = regionRestrictionCfg.RegionRestrictions.Any(
                    def => (def.RegionID == session.State.CurRegionID) &&
                    def.DisableZerk
                    );


            //TODO: Notify player that he cannot use zerk at this region.
            if (zerkRestricted)
            {
                MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ActionNotAllowed);
                return ProxyMsgResult.Block;
            }


            if (basicLimitCfg.DisableZerkOnJob && session.State.CharDataRecord.IsOnJob)
            {
                MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ActionNotAllowed);
                return ProxyMsgResult.Block;
            }

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandlePingRequest(AgentSession session)
        {
            if (!session.State.IsSpawned)
                return ProxyMsgResult.PassThrough;

            BasicLimitConfig basicLimitCfg = ConfigManager.BasicLimits;
            RegionRestrictionConfig regionRestrictionCfg = ConfigManager.RegionRestrictions;

            //Time slapsed since last non-afk action was performed. 
            TimeSpan elapsed = (DateTime.Now - session.State.LastNonAfkActionTime);

            if (session.State.LastNonAfkActionTime != DateTime.MinValue &&
                elapsed >= TimeSpan.FromSeconds(basicLimitCfg.AfkTimeoutSecs)
                )
            {
                bool afkRestricted = regionRestrictionCfg.RegionRestrictions.Any(
                    def => def.RegionID == session.State.CurRegionID &&
                    def.DisableAfk
                 );

                if (!afkRestricted)
                    return ProxyMsgResult.PassThrough;


                MessageStringsConfig msgCfg = ConfigManager.MessageStrings;
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.AfkRestriction);

                return ProxyMsgResult.Disconnect;
            }

            return ProxyMsgResult.PassThrough;

        }

        private ProxyMsgResult HandleCharCelestialPositionUpdate(AgentSession session, Message msg)
        {
            msg.Read(out int charGameID);
            session.State.GameID = charGameID;

            //Logger.Info("Entered celestial pos update");


            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleGameReadyRequest(AgentSession session)
        {
            //FilterGsMsgBuilder.SendCurrentRegionRequest(this.Engine, session);
            //FilterGsMsgBuilder.SendSessionInfo(this.Engine, session);

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleCharacterReset(AgentSession session, Message msg)
        {
            //FilterGsMsgBuilder.SendCurrentRegionRequest(this.Engine, session);
            //FilterGsMsgBuilder.SendSessionInfo(this.Engine, session);
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleAddStatRequest(AgentSession session, Message msg)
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
