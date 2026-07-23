using System;
using System.Collections.Generic;
using System.Linq;
using System.Net.NetworkInformation;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.Data.Config.GUI;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Agent.Session.Guild;
using Phoenix.FilterApp.Database.AddonDB;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    public enum DynamicRankingType_Old : int
    {
        GlobalUnique = 0,
        MedusaUnique = 1,
        DeathBoneUnique = 2,
        Merchant = 3,
        Thief = 4,
        Hunter = 5,
    }

    class AgentFilterMsgHandler : AgentNetMsgHandler
    {
        private const int MaxTitleTextLength = 64;
        private const int MinPinLength = 6;
        private const int MaxPinLength = 8;

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public AgentFilterMsgHandler(AgentNetEngine engine) : base(engine)
        {
            engine.MsgHandlerManager.SetHandler(
                this,
                FilterClientMsgID.Client.FilterClientReq
                );
        }

        public override ProxyMsgResult Execute(ProxyEndpoint source, AgentSession session, Message msg)
        {
            msg.Read(out FilterClientReqMsgType reqType);
            //Logger.Trace($"Filter req msg handler entered. ReqType {reqType}.");

            ProxyMsgResult res;

            switch (reqType)
            {

                case FilterClientReqMsgType.FirstSpawnInfo:
                    res = ProxyMsgResult.Block;
                    break;

                case FilterClientReqMsgType.LastUniqueKillInfo:
                    res = HandleLastUniqueKillInfo(session);
                    break;

                case FilterClientReqMsgType.AvailableTitleList:
                    res = HandleAvailableTitleListReq(session);
                    break;

                case FilterClientReqMsgType.ChangeTitle:
                    res = HandleTitleChangeReq(session, msg);
                    break;


                case FilterClientReqMsgType.PlayerAssignedTitleList:
                    res = HandlePlayerAssignedTitleListReq(session);
                    break;

                case FilterClientReqMsgType.ChangeGrantName:
                    res = HandleGrantNameChangeReq(session, msg);
                    break;

                case FilterClientReqMsgType.HwidInfo:
                    res = HandleHwidInfoReq(session, msg);
                    break;
                case FilterClientReqMsgType.ChatItemInfo:
                    res = HandleChatItemLinkItemInfo(session, msg);
                    break;
                case FilterClientReqMsgType.DynamicRankingInfo:
                    res = HandleDynamicRankReq(session, msg);
                    break;
                case FilterClientReqMsgType.DynamicRankingOwnInfo:
                    res = HandleDynamicRankOwnInfoReq(session, msg);
                    break;
                case FilterClientReqMsgType.ItemChestItemList:
                    res = HandleItemChestItemListReq(session, msg);
                    break;
                case FilterClientReqMsgType.ItemChestTakeItem:
                    res = HandleItemChestTakeItemReq(session, msg);
                    break;
                case FilterClientReqMsgType.GuiEventScheduleGetInfo:
                    res = HandleGuiEventScheduleGetInfo(session, msg);
                    break;

                case FilterClientReqMsgType.UpdateStallName:
                    res = HandleUpdateStallNameReq(session, msg);
                    break;
                case FilterClientReqMsgType.UpdateStallMessage:
                    res = HandleUpdateStallMessageReq(session, msg);
                    break;

                case FilterClientReqMsgType.PinCreate:
                    res = HandleSecondaryPassCreateRequest(session, msg);
                    break;

                case FilterClientReqMsgType.PinChangeReq:
                    res = HandleSecondaryPassChangeRequest(session, msg);
                    break;
                case FilterClientReqMsgType.PinEnterReq:
                    res = HandleSecondaryPassCheckRequest(session, msg);
                    break;

                case FilterClientReqMsgType.AccountLockBtnClick:
                    res = HandleAccountLockButtonClick(session, msg);
                    break;
                case FilterClientReqMsgType.AccountLockDisable:
                    res = HandleAccountLockDisableClick(session, msg);
                    break;
                default:
                    Logger.Error($"Unknown filter msg req type [{reqType}], address [{session.RemoteAddress}].");
                    return ProxyMsgResult.Block;
            }

            return res;
        }

        private ProxyMsgResult HandleAccountLockDisableClick(AgentSession session, Message msg)
        {
            string pin = msg.ReadStringASCII();

            //todo: write responses
            if (pin.Length < MinPinLength || pin.Length > MaxPinLength)
            {
                FilterClientMsgBuilder.SendTopMsg(session, "Secodary password must be 6 - 8 numbers long.", AutoTopMsgType.Warning);
                return ProxyMsgResult.Block;
            }


            if (SecurityManager.IsSqlInjectionString(pin))
                return ProxyMsgResult.Block;

            AccountLockVerifyResult info = DbManager.FilterDB.AccountLockVerify(
                session.State.CharDataRecord.AccountJID, pin
            );

            if (!info.IsValid)
            {
                FilterClientMsgBuilder.SendTopMsg(session, "Old pin is not valid.", AutoTopMsgType.Warning);
                return ProxyMsgResult.Block; 
            }

            DbManager.FilterDB.AccountLockDelete(session.State.CharDataRecord.AccountJID);
            FilterClientMsgBuilder.SendTopMsg(session, "Pin lock disabled.", AutoTopMsgType.Warning);

            session.State.IsAccountLocked = false;

            //hide form on success
            var resp = new Message(FilterClientMsgID.Remote.FilterClientResp);
            resp.Write(FilterClientAckMsgType.PinEnterResponse);
            resp.Write<byte>(3);
            session.SendMessage(ProxyEndpoint.Client, resp);

            return ProxyMsgResult.Block;
        }
        private ProxyMsgResult HandleAccountLockButtonClick(AgentSession session, Message msg)
        {
            AccountLockVerifyResult res = DbManager.FilterDB.AccountLockVerify(session.State.CharDataRecord.AccountJID, string.Empty);

            if(!res.IsSet)
            {
                var resp = new Message(FilterClientMsgID.Remote.FilterClientResp);
                resp.Write(FilterClientAckMsgType.PinCreate);
                resp.Write<byte>(2);
                session.SendMessage(ProxyEndpoint.Client, resp);
                return ProxyMsgResult.Block;
            }
            else
            {
                var resp = new Message(FilterClientMsgID.Remote.FilterClientResp);
                resp.Write(FilterClientAckMsgType.PinEnterResponse);
                resp.Write<byte>(2);
                //resp.Write<bool>(res.IsLocked);
                resp.Write<bool>(session.State.IsAccountLocked);
                session.SendMessage(ProxyEndpoint.Client, resp);
                return ProxyMsgResult.Block;
            }
        }

        private ProxyMsgResult HandleSecondaryPassCreateRequest(AgentSession session, Message msg)
        {
            if (!ConfigManager.Misc.EnableAccountLockSys)
                return ProxyMsgResult.Block;

            //Logger.Info($"{nameof(HandleSecondaryPassCreateRequest)} entered");
            string pin1 = msg.ReadStringASCII();
            string pin2 = msg.ReadStringASCII();

            //todo: write responses
            if(pin1.Length < MinPinLength || pin1.Length > MaxPinLength)
            {
                FilterClientMsgBuilder.SendTopMsg(session, "Secodary password must be 6 - 8 numbers long.", AutoTopMsgType.Warning);
                return ProxyMsgResult.Block;
            }

            if(pin2.Length < MinPinLength || pin2.Length > MaxPinLength)
            {
                FilterClientMsgBuilder.SendTopMsg(session, "Secodary password must be 6 - 8 numbers long.", AutoTopMsgType.Warning);
                return ProxyMsgResult.Block;
            }

            if(pin1 != pin2)
            {
                FilterClientMsgBuilder.SendTopMsg(session, "Pins do not match.", AutoTopMsgType.Warning);
                return ProxyMsgResult.Block;
            }

            if(SecurityManager.IsSqlInjectionString(pin1) || SecurityManager.IsSqlInjectionString(pin2))
            {
                return ProxyMsgResult.Block;
            }
            
            if(!int.TryParse(pin1, out _) || !int.TryParse(pin2, out _))
            {
                return ProxyMsgResult.Block;
            }

            AccountLockVerifyResult result = DbManager.FilterDB.AccountLockVerify(
                session.State.CharDataRecord.AccountJID, pin1
            );

            //Wtf?
            if (result.IsSet)
                return ProxyMsgResult.Block;

            bool success = DbManager.FilterDB.AccountLockSetPass(session.State.CharDataRecord.AccountJID, pin1);

            var resp = new Message(FilterClientMsgID.Remote.FilterClientResp);
            resp.Write(FilterClientAckMsgType.PinCreate);
            resp.Write<byte>(1);
            session.SendMessage(ProxyEndpoint.Client, resp);

            //TODO: Send success msg
            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleSecondaryPassChangeRequest(AgentSession session, Message msg)
        {
            if (!ConfigManager.Misc.EnableAccountLockSys)
                return ProxyMsgResult.Block;

            //Logger.Info($"{nameof(HandleSecondaryPassChangeRequest)} entered");
            string oldPin = msg.ReadStringASCII();
            string newPin1 = msg.ReadStringASCII();
            string newPin2 = msg.ReadStringASCII();

            //todo: write responses
            if (newPin1.Length < MinPinLength || newPin1.Length > MaxPinLength)
            {
                FilterClientMsgBuilder.SendTopMsg(session, "Pin must be 6 - 8 numbers long.", AutoTopMsgType.Warning);
                return ProxyMsgResult.Block;
            }

            if (newPin2.Length < MinPinLength || newPin2.Length > MaxPinLength)
            {
                FilterClientMsgBuilder.SendTopMsg(session, "Pin must be 6 - 8 numbers long.", AutoTopMsgType.Warning);
                return ProxyMsgResult.Block;
            }


            if (newPin1 != newPin2)
            {
                FilterClientMsgBuilder.SendTopMsg(session, "New pins do not match.", AutoTopMsgType.Warning);
                return ProxyMsgResult.Block;
            }

            if (SecurityManager.IsSqlInjectionString(oldPin) || SecurityManager.IsSqlInjectionString(newPin1) || SecurityManager.IsSqlInjectionString(newPin2))
            {
                return ProxyMsgResult.Block;
            }

            if (!int.TryParse(oldPin, out _) || !int.TryParse(newPin1, out _) || !int.TryParse(newPin2, out _))
            {
                return ProxyMsgResult.Block;
            }

            AccountLockVerifyResult info = DbManager.FilterDB.AccountLockVerify(session.State.CharDataRecord.AccountJID, oldPin);

            if(!info.IsValid)
            {
                FilterClientMsgBuilder.SendTopMsg(session, "Old pin is not valid.", AutoTopMsgType.Warning);
                return ProxyMsgResult.Block;
            }


            bool success = DbManager.FilterDB.AccountLockSetPass(
                session.State.CharDataRecord.AccountJID, newPin1
            );

            //TODO: Send update password result.
            FilterClientMsgBuilder.SendTopMsg(session, "Pin changed.", AutoTopMsgType.Warning);

            //Success..
            var resp = new Message(FilterClientMsgID.Remote.FilterClientResp);
            resp.Write(FilterClientAckMsgType.PinChangeResponse);
            resp.Write<byte>(1);
            session.SendMessage(ProxyEndpoint.Client, resp);

            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleSecondaryPassCheckRequest(AgentSession session, Message msg)
        {
            if (!ConfigManager.Misc.EnableAccountLockSys)
                return ProxyMsgResult.Block;

            //Logger.Info($"{nameof(HandleSecondaryPassCheckRequest)} entered");
            string pin = msg.ReadStringASCII();
            msg.Read(out bool trustHwid);

            //TODO: Write responses
            if(pin.Length < MinPinLength || pin.Length > MaxPinLength)
            {
                FilterClientMsgBuilder.SendTopMsg(session, "Pin must be 6 - 8 numbers long.", AutoTopMsgType.Warning);
                return ProxyMsgResult.Block;
            }

            if (SecurityManager.IsSqlInjectionString(pin))
            {
                return ProxyMsgResult.Block;
            }

            AccountLockVerifyResult result = DbManager.FilterDB.AccountLockVerify(
                session.State.CharDataRecord.AccountJID, pin
            );

            if(result.IsSet && result.IsValid)
            {
                session.State.IsAccountLocked = false;

                DbManager.FilterDB.AccountLockUpdateLastHwid(
                    session.State.CharDataRecord.AccountJID, session.State.Hwid, trustHwid
                );

                //await DbManager.FilterDB.AccountLockSetIsLocked(session.State.CharDataRecord.AccountJID, false);

                FilterClientMsgBuilder.SendTopMsg(session, "Account unlocked.", AutoTopMsgType.Warning);

                //Success..
                var resp = new Message(FilterClientMsgID.Remote.FilterClientResp);
                resp.Write(FilterClientAckMsgType.PinEnterResponse);
                resp.Write<byte>(1);
                session.SendMessage(ProxyEndpoint.Client, resp);
            }

            
            if(!result.IsSet)
            {
                FilterClientMsgBuilder.SendTopMsg(session, "Can not log in until secondary password is set.", AutoTopMsgType.Warning);
                return ProxyMsgResult.Block;
            }

            if(!result.IsValid)
            {
                FilterClientMsgBuilder.SendTopMsg(session, "Invalid secondary password entered.", AutoTopMsgType.Warning);
                return ProxyMsgResult.Block;
            }

            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleUpdateStallNameReq(AgentSession session, Message msg)
        {
            const int AdhocMaxNameLen = 70;

            msg.Read(out int gameID);
            string textUnicode = msg.ReadStringUnicode();

            if (textUnicode.Length > AdhocMaxNameLen)
                return ProxyMsgResult.Block;

       
            Message updateMsg = FilterClientMsgBuilder.BuildStallInfoUpdateMsg(StallInfoUpdateType.Name, gameID, textUnicode);
            ServiceManager.BroadcastToAllAgentClients(updateMsg);

            //Logger.Info("Server notify stall update name GID {0}", gameID);

            lock (session.State.StallInfo.Lock)
            {
                if (RefDataManager.StallCustomInfoMap.ContainsKey(gameID))
                    RefDataManager.StallCustomInfoMap[gameID].Name = textUnicode;
                else RefDataManager.StallCustomInfoMap.TryAdd(gameID, new StallCustomInfo(textUnicode, string.Empty));
            }

            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleUpdateStallMessageReq(AgentSession session, Message msg)
        {
            const int AdhocMsgMaxLen = 70;

            msg.Read(out int gameID);
            string textUnicode = msg.ReadStringUnicode();

            if (textUnicode.Length > AdhocMsgMaxLen)
                return ProxyMsgResult.Block;

            //todo check owner

            Message updateMsg = FilterClientMsgBuilder.BuildStallInfoUpdateMsg(StallInfoUpdateType.Message, gameID, textUnicode);
            ServiceManager.BroadcastToAllAgentClients(updateMsg);

            lock (session.State.StallInfo.Lock)
            {
                if (RefDataManager.StallCustomInfoMap.ContainsKey(gameID))
                    RefDataManager.StallCustomInfoMap[gameID].Message = textUnicode;
                else RefDataManager.StallCustomInfoMap.TryAdd(gameID, new StallCustomInfo(string.Empty, textUnicode));
            }

            //Logger.Info("Server notify stall update message GID {0}", gameID);

            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleGuiEventScheduleGetInfo(AgentSession session, Message msg)
        {
            FilterClientMsgBuilder.SendGuiEventScheduleMsg(session);
            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleItemChestItemListReq(AgentSession session, Message msg)
        {
            List<ItemChestItemDbRecord> records = DbManager.FilterDB.GetItemChestDbRecords(
                session.State.DBID
            );

            var ackMsg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            ackMsg.Write(FilterClientAckMsgType.ItemChestItemList);

            int nEmptySlotCount = DbManager.FilterDB.GetCharInvEmptySlotCount(session.State.DBID);

            ackMsg.Write<int>(nEmptySlotCount);
            ackMsg.Write<int>(records.Count);
            foreach (ItemChestItemDbRecord record in records)
            {
                ackMsg.Write<int>(record.DBID);
                ackMsg.WriteStringASCII(record.Name);
                ackMsg.Write<int>(record.Quantity);
                ackMsg.WriteStringASCII(record.Date);
                ackMsg.WriteStringASCII(record.Type);
            }

            Engine.SendMessage(ProxyEndpoint.Client, session, ackMsg);
            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleItemChestTakeItemReq(AgentSession session, Message msg)
        {
            msg.Read(out int nRecordDBID);

            bool success = DbManager.FilterDB.ItemChestTakeItem(session.State.DBID, nRecordDBID);

            var ackMsg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            ackMsg.Write(FilterClientAckMsgType.ItemChestTakeItem);

            int nEmptySlotCount = DbManager.FilterDB.GetCharInvEmptySlotCount(session.State.DBID);

            //Meh.. the item is actually delivered with a delay, so, temporally.. hacky way to display slot count..
            if (success)
                --nEmptySlotCount;

            ackMsg.Write<int>(nEmptySlotCount);

            ackMsg.Write<int>(nRecordDBID);
            ackMsg.Write<bool>(success);

            Engine.SendMessage(ProxyEndpoint.Client, session, ackMsg);

            return ProxyMsgResult.Block;
        }

        private static void ReadChatItemLinkBasicState(AgentSessionState state, Message msg)
        {
            //state.ChatItemLinkInfo.Reset();

            state.ChatItemLinkInfo.HasInfo = true;

            msg.Read(out int itemCount);

            for(int i = 0; i < itemCount; i++)
            {
                var itemInfo = new AgentItemLinkItemInfo();
                itemInfo.ItemName = msg.ReadStringUnicode();
                itemInfo.SlotIndex = msg.Read<byte>();
                itemInfo.IsAvatar = msg.Read<bool>();
                state.ChatItemLinkInfo.Items.Add(itemInfo);
            }
        }

        private ProxyMsgResult HandleChatItemLinkItemInfo(AgentSession session, Message msg)
        {
            if (!StaticConfig.EnableChatItemLinkSys_v1)
                return ProxyMsgResult.Block;

            if (!session.State.IsSpawned)
            return ProxyMsgResult.Block;

            msg.Read(out ItemLinkChatType linkType);

            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            if (linkType == ItemLinkChatType.Global)
            {
                if (session.State.BlockGlobalChat)
                {
                    TimeSpan remainTime = (session.State.BlockChatEndTime - DateTime.Now);
                    int remainMinutes = (int)remainTime.TotalMinutes;

                    if (remainMinutes == 0 && remainTime.TotalMinutes > 0.00)
                        remainMinutes = 1;

                    if (remainMinutes > 0)
                    {
                        string str = msgCfg.GlobalChatBlocked.Replace("{time}", remainMinutes.ToString());

                        FilterClientMsgBuilder.SendFilterSystemMsg(session, str);
                        return ProxyMsgResult.Block;
                    }
                }
            }
            else
            {
                if (session.State.BlockNormalChat)
                {

                    TimeSpan remainTime = (session.State.BlockChatEndTime - DateTime.Now);

                    int remainMinutes = (int)remainTime.TotalMinutes;

                    if (remainMinutes == 0 && remainTime.TotalMinutes > 0.00)
                        remainMinutes = 1;

                    if (remainMinutes > 0)
                    {
                        string str = msgCfg.NormalChatBlocked.Replace("{time}", remainMinutes.ToString());
                        FilterClientMsgBuilder.SendFilterSystemMsg(session, str);
                        return ProxyMsgResult.Block;
                    }
                }
            }

            ChatItemLinkConfig cfg = ConfigManager.ChatItemLinking;


            if (linkType == ItemLinkChatType.Global)
            {
                ReadChatItemLinkBasicState(session.State, msg);

                //Special case, the rest is done on 0x3026 parse.
                //string text = msg.ReadStringASCII();
                //await ChatManager.SendGlobalChatMsgWithItemInfo(msg, this.Engine, session);
            }


            if (linkType == ItemLinkChatType.Local)
            {
                //string text = msg.ReadStringASCII();

                return ChatManager.SendLocalChatMsgWithItemInfo(msg, this.Engine, session);
            }

            if (linkType == ItemLinkChatType.Private)
            {
                if (cfg.PrivateOnlyWithPremium)
                {
                    CharMiscInfoDbRecord charMiscInfo =
                        DbManager.FilterDB.GetCharMiscInfo(session.State.DBID);

                    if (!charMiscInfo.HasPremium)
                    {
                        Message resp = FilterClientMsgBuilder.BuildTopMsg(msgCfg.YouNeedActivePremToLinkItemInThisChat, AutoTopMsgType.Warning);
                        session.SendMessage(ProxyEndpoint.Client, resp);
                        return ProxyMsgResult.Block;
                    }
                }

                ReadChatItemLinkBasicState(session.State, msg);

                string receiver = msg.ReadStringASCII();
                string text = msg.ReadStringASCII();

                //return await ChatManager.SendPrivateChatMsgWithItemInfo(receiver, text, Engine, session);
            }

            if (linkType == ItemLinkChatType.Guild)
            {
                if (cfg.GuildOnlyWithPremium)
                {
                    CharMiscInfoDbRecord charMiscInfo =
                        DbManager.FilterDB.GetCharMiscInfo(session.State.DBID);

                    if (!charMiscInfo.HasPremium)
                    {
                        Message resp = FilterClientMsgBuilder.BuildTopMsg(msgCfg.YouNeedActivePremToLinkItemInThisChat, AutoTopMsgType.Warning);
                        session.SendMessage(ProxyEndpoint.Client, resp);
                        return ProxyMsgResult.Block;
                    }
                }

                ReadChatItemLinkBasicState(session.State, msg);

                string text = msg.ReadStringASCII();

                //return await ChatManager.SendGuildChatMsgWithItemInfo(text, Engine, session);
            }

            if (linkType == ItemLinkChatType.Union)
            {
                if (cfg.UnionOnlyWithPremium)
                {
                    CharMiscInfoDbRecord charMiscInfo =
                        DbManager.FilterDB.GetCharMiscInfo(session.State.DBID);

                    if (!charMiscInfo.HasPremium)
                    {
                        Message resp = FilterClientMsgBuilder.BuildTopMsg(msgCfg.YouNeedActivePremToLinkItemInThisChat, AutoTopMsgType.Warning);
                        session.SendMessage(ProxyEndpoint.Client, resp);
                        return ProxyMsgResult.Block;
                    }
                }

                ReadChatItemLinkBasicState(session.State, msg);
                string text = "(Union" + msg.ReadStringASCII();

                //TODO: Check if player has permissions.
                GuildMemberInfo myMemberInfo = session.State.GuildInfo.Members.FirstOrDefault(myInfo => myInfo.CharID == session.State.DBID);
                if (myMemberInfo != null)
                {
                    //if (myMemberInfo.Permission.HasFlag(GuildPermission.Union))
                        //return await ChatManager.SendUnionChatMsgWithItemInfo(text, Engine, session);
                }
            }

            if (linkType == ItemLinkChatType.Party)
            {
                if (cfg.PartyOnlyWithPremium)
                {
                    CharMiscInfoDbRecord charMiscInfo =
                        DbManager.FilterDB.GetCharMiscInfo(session.State.DBID);

                    if (!charMiscInfo.HasPremium)
                    {
                        Message resp = FilterClientMsgBuilder.BuildTopMsg(msgCfg.YouNeedActivePremToLinkItemInThisChat, AutoTopMsgType.Warning);
                        session.SendMessage(ProxyEndpoint.Client, resp);
                        return ProxyMsgResult.Block;
                    }
                }

                ReadChatItemLinkBasicState(session.State, msg);
                string text = msg.ReadStringASCII();

               // return await ChatManager.SendPartyChatMsgWithItemInfo(text, Engine, session);
            }

            return ProxyMsgResult.Block;
        }

        private static ProxyMsgResult HandleHwidInfoReq(AgentSession session, Message msg)
        {
            bool valid = HwidManager.TryParse(out HwidInfo hwidInfo, msg);
            //Logger.Info($"[debug] hwid info ({nameof(HandleHwidInfoReq)}) valid = {valid}.");

            if (!valid)
            {
                Logger.Warn("HWID abuser detected (session will be dropped). Addr = {0}",
                    session.RemoteAddress
                    );

                return ProxyMsgResult.Disconnect;
            }

            //Challenge char data hash.
            string dynInfoHash = DbManager.FilterDB.GetHwidDynInfoHash(session.State.DBID);
            if (dynInfoHash.Length == 0)
            {
                Logger.Warn("HWID abuser detected (failed to obtain dyn info hash from db, session will be dropped). Addr = {0}",
                    session.RemoteAddress);

                return ProxyMsgResult.Disconnect;
            }

            if (hwidInfo.DynInfoHash.ToLower() != dynInfoHash.ToLower())
            {
                Logger.Warn("HWID abuser detected (dyn hash challenge failed, session will be dropped). Addr = {0}",
                    session.RemoteAddress
                    );

                return ProxyMsgResult.Disconnect;
            }


            session.State.Hwid = hwidInfo.Hwid;
            session.State.IsHwidVerified = true;
            session.State.IsUsingExternalTool = hwidInfo.IsExtTool;

            //Logger.Warn("IsUsingExtTool = {0}", session.State.IsUsingExternalTool);

            return ProxyMsgResult.Block;
        }


        private ProxyMsgResult HandleLastUniqueKillInfo(AgentSession session)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;

            if (!guiCfg.EnableUniqueHistory)
                return ProxyMsgResult.Block;

            //Logger.Trace($"{nameof(HandleLastUniqueKillInfo)} entered.");

            List<UniqueKillLogDbRecord> records = DbManager.AddonDB.GetLastUniqueKillRecords();

            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);

            msg.Write(FilterClientAckMsgType.LastUniqueKillInfo);
            msg.Write<int>(records.Count);

            foreach (UniqueKillLogDbRecord record in records)
            {
                //TODO: Format KillTime propertly, as it will appear @ game client.
                msg.WriteStringASCII(record.UniqueName);
                msg.WriteStringASCII(record.KillerName);

                if (record.Status != "ALIVE")
                {
                    //0h 00m 00s ago
                    TimeSpan span = (DateTime.Now - DateTime.Parse(record.Status));

                    //Logger.Info(span.ToString());

                    msg.WriteStringASCII(string.Format("{0}d {1:D2}:{2:D2}:{3:D2} ago",
                        span.Days,
                        span.Hours, span.Minutes, span.Seconds));
                }
                else msg.WriteStringASCII(record.Status); //"ALIVE"
            }

            session.SendMessage(ProxyEndpoint.Client, msg);

            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleAvailableTitleListReq(AgentSession session)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;

            if (!guiCfg.EnableTitleManager)
                return ProxyMsgResult.Block;

            //Logger.Trace($"{nameof(HandleAvailableTitleListReq)}");

            CharTitleDbRecord curTitle =
                DbManager.FilterDB.GetCurrentTitle(session.State.DBID);

            List<AvailableTitleDbRecord> availableTitles =
                DbManager.FilterDB.GetAvailableTitleRecords(session.State.DBID);

            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);

            //Write current title info.
            msg.Write(FilterClientAckMsgType.AvailableTitleList);
            msg.WriteStringASCII(curTitle.TitleText);
            msg.Write(curTitle.ColorR);
            msg.Write(curTitle.ColorG);
            msg.Write(curTitle.ColorB);

            //Write available title list.
            msg.Write<int>(availableTitles.Count);

            foreach (AvailableTitleDbRecord record in availableTitles)
                msg.WriteStringASCII(record.Text);

            session.SendMessage(ProxyEndpoint.Client, msg);

            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleTitleChangeReq(
            AgentSession session, Message req
            )
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;

            if (!guiCfg.EnableTitleManager)
                return ProxyMsgResult.Block;


            //Logger.Trace($"{nameof(HandleTitleChangeReq)}");

            string titleText = req.ReadStringASCII();
            if (titleText.Length > MaxTitleTextLength)
            {
                Logger.Warn($"Someone trying to abuse title change req (title text len > max). Address {session.RemoteAddress}.");
                return ProxyMsgResult.Disconnect;
            }

            if (SecurityManager.IsSqlInjectionString(titleText))
            {
                Logger.Warn($"Someone trying to abuse title change req(sql inj). Address {session.RemoteAddress}.");
                return ProxyMsgResult.Disconnect;
            }

            var colorR = req.Read<byte>();
            var colorG = req.Read<byte>();
            var colorB = req.Read<byte>();

            // Logger.Info($"Filter receiving R {colorR} G {colorG} B {colorB}.");
            bool success = DbManager.FilterDB.UpdateCurrentCharTitle(
                session.State.DBID, titleText, colorR, colorG, colorB);

            var resp = new Message(FilterClientMsgID.Remote.FilterClientResp);
            resp.Write(FilterClientAckMsgType.ChangeTitle);
            resp.Write<bool>(success);

            if (success)
            {
                var titleUpdateBroadcast = new Message(FilterClientMsgID.Remote.FilterClientResp);
                titleUpdateBroadcast.Write(FilterClientAckMsgType.BroadcastPlayerTitleChange);

                titleUpdateBroadcast.WriteStringASCII(session.State.CharName);
                titleUpdateBroadcast.WriteStringASCII(titleText);
                titleUpdateBroadcast.Write<byte>(colorR);
                titleUpdateBroadcast.Write<byte>(colorG);
                titleUpdateBroadcast.Write<byte>(colorB);

                ServiceManager.BroadcastToAllSpawnedAgentClients(titleUpdateBroadcast);

                //Trigger the GS addon to reload char data.
                DbManager.AddonDB.ScheduleCharDataReload(session.State.DBID);
            }

            Engine.SendMessage(ProxyEndpoint.Client, session, resp);
            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandlePlayerAssignedTitleListReq(AgentSession session)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;

            if (!guiCfg.EnableTitleManager)
                return ProxyMsgResult.Block;


            List<CharTitleDbRecord> records = DbManager.FilterDB.GetPlayerAssignedTitleList();

            //There are no records at all - nothing to do !
            if (records.Count == 0)
                return ProxyMsgResult.Block;

            const int nMaxRecordsInPacket = 50;

            #region The total count of records is below max records in packet

            if (records.Count <= nMaxRecordsInPacket)
            {
                var resp = new Message(FilterClientMsgID.Remote.FilterClientResp);
                resp.Write(FilterClientAckMsgType.BroadcastPlayerAssignedTitleList);
                resp.Write(records.Count);

                foreach (CharTitleDbRecord record in records)
                {
                    resp.WriteStringASCII(record.CharName);
                    resp.WriteStringASCII(record.TitleText);
                    resp.Write<byte>(record.ColorR);
                    resp.Write<byte>(record.ColorG);
                    resp.Write<byte>(record.ColorB);
                }

                Engine.SendMessage(ProxyEndpoint.Client, session, resp);
                return ProxyMsgResult.Block;
            }

            #endregion

            //Full packet count, no tail here.
            int nFullPacketCount = (records.Count / nMaxRecordsInPacket);

            //Prevent issue that can happen when there would be less than nMaxRecordsInPacket in total.
            //For example, 35 / 50 = 0 !
            if (nFullPacketCount == 0)
                nFullPacketCount = 1;

            var recordsSplit = new List<List<CharTitleDbRecord>>();

            for (int i = 0; i < nFullPacketCount; i++)
            {
                List<CharTitleDbRecord> lst = records.GetRange(0, nMaxRecordsInPacket);
                recordsSplit.Add(lst);

                //Remove obtained records from old list.
                records.RemoveRange(0, nMaxRecordsInPacket);
            }

            //If there is anything remaining add it.
            if (records.Count > 0)
                recordsSplit.Add(records);

            foreach (var item in recordsSplit)
            {
                var resp = new Message(FilterClientMsgID.Remote.FilterClientResp);
                resp.Write(FilterClientAckMsgType.BroadcastPlayerAssignedTitleList);
                resp.Write(item.Count);

                foreach (CharTitleDbRecord record in item)
                {
                    resp.WriteStringASCII(record.CharName);
                    resp.WriteStringASCII(record.TitleText);
                    resp.Write<byte>(record.ColorR);
                    resp.Write<byte>(record.ColorG);
                    resp.Write<byte>(record.ColorB);
                }

                Engine.SendMessage(ProxyEndpoint.Client, session, resp);
            }
            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleDynamicRankReq(AgentSession session, Message msg)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;

            if (!guiCfg.EnableDynamicRanking)
                return ProxyMsgResult.Block;

            msg.Read(out DynamicRankingType rankingType);
            if (!Enum.IsDefined<DynamicRankingType>(rankingType))
            {
                Logger.Error($"Invalid dynamic ranking type (client req) - [{rankingType}].");
                return ProxyMsgResult.Disconnect;
            }

            List<DynamicRankDbRecord> records = CacheManager.DynamicRankings[rankingType];

            var resp = new Message(FilterClientMsgID.Remote.FilterClientResp);
            resp.Write(FilterClientAckMsgType.DynamicRankingInfo);
            resp.Write(rankingType);

            resp.Write<int>(records.Count);
            foreach (DynamicRankDbRecord record in records)
            {
                resp.WriteStringASCII(record.CharName);
                resp.WriteStringASCII(record.GuildName);
                resp.WriteStringASCII(record.Points);
            }

            Engine.SendMessage(ProxyEndpoint.Client, session, resp);

            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleDynamicRankOwnInfoReq(AgentSession session, Message msg)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;

            if (!guiCfg.EnableDynamicRanking)
                return ProxyMsgResult.Block;


            var resp = new Message(FilterClientMsgID.Remote.FilterClientResp);
            resp.Write(FilterClientAckMsgType.DynamicRankingOwnInfo);

            foreach (DynamicRankingType type in Enum.GetValues<DynamicRankingType>())
            {
                resp.Write(type);

                //Find myself in cache.
                DynamicRankDbRecord record = CacheManager.DynamicRankings[type].FirstOrDefault(
                    curRecord => curRecord.CharName == session.State.CharName);

                int rankID = record != null ? CacheManager.DynamicRankings[type].IndexOf(record) + 1 : 0;

                resp.Write<int>(rankID);

                if (record != null)
                {
                    resp.WriteStringASCII(record.CharName);
                    resp.WriteStringASCII(record.GuildName);
                    resp.WriteStringASCII(record.Points);
                }
                else
                {
                    resp.WriteStringASCII(session.State.CharName);
                    if (session.State.HasGuild)
                        resp.WriteStringASCII(session.State.GuildInfo.Name);
                    else resp.WriteStringASCII("<None>");

                    resp.WriteStringASCII("<None>");
                }
            }

            Engine.SendMessage(ProxyEndpoint.Client, session, resp);

            return ProxyMsgResult.Block;
        }


        private ProxyMsgResult HandleGrantNameChangeReq(AgentSession session, Message msg)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;

            if (!guiCfg.EnableGrantNameManager)
                return ProxyMsgResult.Block;

            // Logger.Trace($"{nameof(HandleGrantNameChangeReq)}");

            string newName = msg.ReadStringASCII();

            var req = new Message(AgentMsgID.Client.GuildChangeGrantNameRequest);
            req.Write<int>(session.State.DBID);
            req.WriteStringASCII(newName);

            Engine.SendMessage(ProxyEndpoint.Remote, session, req);

            return ProxyMsgResult.Block;
        }
    }
}
