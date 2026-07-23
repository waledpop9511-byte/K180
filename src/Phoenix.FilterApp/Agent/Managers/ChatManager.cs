using System;
using System.Collections.Generic;
using System.Linq;
using System.Text.RegularExpressions;
using NLog;
using Phoenix.Data.Config.Agent;
using Phoenix.Data.Config.Master;
using Phoenix.FilterApp.Agent.Handlers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Agent.Session.Guild;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.FilterApp.Master;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Managers
{
    public enum ItemLinkChatType : byte
    {
        Global = 0,
        Local = 1,
        Private = 2,
        Party = 3,
        Guild = 4,
        Union = 5
    }

    public enum ChatErrorCode : ushort
    {
        CannotFindTarget = 3,
    }

    public class ChatManager
    {
        private const bool UseChatUpdateAppend = true;
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();
        private static readonly string PartyChatString = "(Party)";
        private static readonly string GuildChatString = "(Guild)";
        private static readonly string UnionChatString = "(Union)";
        private static readonly string PrivateToString = "(TO)";
        private static readonly string PrivateFromString = "(FROM)";

        private static readonly object _sync = new object();
        private static bool isSendingPrivateMsg;

        public static AgentSession LastChatItemLinkSession = null;
        public static AgentSession LastGlobalMsgSession = null;

        public static bool IsSendingPrivateMsg
        {
            get
            {
                lock (_sync)
                    return isSendingPrivateMsg;
            }
            set
            {
                lock (_sync)
                    isSendingPrivateMsg = value;
            }
        }

        struct SocketItemData
        {
            public byte Slot { get; set; }
            public int OptID { get; set; }
            public byte OptLevel { get; set; }
            public int Param1 { get; set; }
            public int Param2 { get; set; }

        }

        struct AdvData
        {
            public byte Slot { get; set; }
            public int OptID { get; set; }
            public int OptValue { get; set; }
        }

        private const char BadWordReplacementSymbol = '*';

        public static void RemoveForbiddenWords(ref string text)
        {
            ChatConfig cfg = ConfigManager.Chat;
            string tmp = text;


            cfg.BadWords.ForEach(
                word =>
                {
                    string replacement = new(BadWordReplacementSymbol, word.Length);
                    tmp = Regex.Replace(tmp, word, replacement, RegexOptions.IgnoreCase);
                });

            text = tmp;
        }


        public static void UpdateChatBlockInfo(AgentSession session)
        {
            //Chat block.
            ChatBlockDbRecord chatBlockByCharIDRecord = DbManager.FilterDB.GetChatBlockByCharIDRecord(
                session.State.DBID
            );

            ChatBlockDbRecord chatBlockByHwidRecord = DbManager.FilterDB.GetChatBlockByHwidRecord(
                session.State.Hwid);

            bool blockNormal = (chatBlockByCharIDRecord.BlockNormal || chatBlockByHwidRecord.BlockNormal);
            bool blockGlobal = (chatBlockByCharIDRecord.BlockGlobal || chatBlockByHwidRecord.BlockGlobal);

            //Take the "highest" end time from chat block by char id or hwid.
            DateTime chatBlockEndTime;

            if (chatBlockByCharIDRecord.EndTime > chatBlockByHwidRecord.EndTime)
                chatBlockEndTime = chatBlockByCharIDRecord.EndTime;
            else chatBlockEndTime = chatBlockByHwidRecord.EndTime;

            session.State.BlockNormalChat = blockNormal;
            session.State.BlockGlobalChat = blockGlobal;
            session.State.BlockChatEndTime = chatBlockEndTime;
        }

        //Local, Party, Union
        private static Message BuildChatMsgWithItemInfo(ItemLinkChatType chatType, AgentSession session, string text, bool hasItem)
        {
            Message msg = new Message(FilterClientMsgID.Remote.FilterClientResp);

            msg.Write(FilterClientAckMsgType.ChatItemLinkInfo);
            msg.Write(chatType);
            msg.Write<bool>(hasItem);
            msg.WriteStringUnicode(text);

            if (session.State.ChatItemLinkInfo.HasInfo)
            {
                //write item count to msg
                msg.Write<int>(session.State.ChatItemLinkInfo.Items.Count);

                //append items info to msg
                foreach (AgentItemLinkItemInfo itemInfo in session.State.ChatItemLinkInfo.Items)
                {
                    BasicItemInfoDbRecord baseInfo = DbManager.FilterDB.GetBasicItemInfo(
                        session.State.DBID,
                        itemInfo.SlotIndex,
                        itemInfo.IsAvatar
                    );

                    using var tmpMsg = new Message(0x0000);
                    ChatManager.AppendChatLinkItemInfoToMsg(baseInfo, tmpMsg);
                    int itemDataLen = tmpMsg.Length;

                    msg.WriteStringUnicode(itemInfo.ItemName);
                    msg.Write<int>(itemDataLen);
                    ChatManager.AppendChatLinkItemInfoToMsg(baseInfo, msg);
                }
            }

            return msg;
        }

        private static bool AppendItemInfo(Message msg, AgentSession session)
        {
            if (session.State.ChatItemLinkInfo.HasInfo)
            {
                //write item count to msg
                msg.Write<int>(session.State.ChatItemLinkInfo.Items.Count);

                //append items info to msg
                foreach (AgentItemLinkItemInfo itemInfo in session.State.ChatItemLinkInfo.Items)
                {
                    BasicItemInfoDbRecord baseInfo = DbManager.FilterDB.GetBasicItemInfo(
                        session.State.DBID,
                        itemInfo.SlotIndex,
                        itemInfo.IsAvatar
                    );

                    using var tmpMsg = new Message(0x0000);
                    ChatManager.AppendChatLinkItemInfoToMsg(baseInfo, tmpMsg);
                    int itemDataLen = tmpMsg.Length;

                    msg.WriteStringUnicode(itemInfo.ItemName);
                    msg.Write<int>(itemDataLen);
                    ChatManager.AppendChatLinkItemInfoToMsg(baseInfo, msg);
                }
            }

            return true;
        }

        public static ProxyMsgResult SendPrivateChatMsgWithItemInfo(Message origMsg, AgentNetEngine engine, string receiver, string text,  AgentSession session)
        {
            if (!ServiceManager.TryGetAgentSessionByCharname(out AgentSession receiverSession, receiver))
            {
                ChatManager.SendChatErrorCode(
                    engine, session,
                    ChatType.Private,
                    session.State.ChatItemLink.ChatIndex,
                    ChatErrorCode.CannotFindTarget
                    );

                return ProxyMsgResult.Block;
            }

          
            var msgForReceiver = new Message(AgentMsgID.Remote.ChatUpdate);
            msgForReceiver.Write(ChatType.Private);
            msgForReceiver.WriteStringASCII(session.State.CharName);
            msgForReceiver.WriteStringASCII(text);

            origMsg.WriteStringASCII(text);
            AppendItemInfo(origMsg, session);
            AppendItemInfo(msgForReceiver, session);

            session.State.ChatItemLinkInfo.Reset();

            ChatManager.LastChatItemLinkSession = null;
           // ChatManager.IsSendingPrivateMsg = true;

            receiverSession.SendMessage(ProxyEndpoint.Client, msgForReceiver);

            return ProxyMsgResult.PassThrough;
        }

        public static ProxyMsgResult SendUnionChatMsgWithItemInfo(Message origMsg, AgentNetEngine engine, AgentSession session)
        {
            AppendItemInfo(origMsg, session);
            session.State.ChatItemLinkInfo.Reset();

            //Broadcast message to players ingame only.

            List<AgentSession> unionMemberSessions = ServiceManager.GetAgentSessionsByUnionID(session.State.UnionInfo.ID);

            foreach (var memberSession in unionMemberSessions)
                memberSession.SendMessage(ProxyEndpoint.Client, origMsg);

            ChatManager.LastChatItemLinkSession = null;

            return ProxyMsgResult.Block;

        }

        public static ProxyMsgResult SendPartyChatMsgWithItemInfo(Message origMsg, AgentNetEngine engine, AgentSession session)
        {
            AppendItemInfo(origMsg, session);
            session.State.ChatItemLinkInfo.Reset();

            List<AgentSession> memberSessions = ServiceManager.GetAgentsSessionsByPartyID(
                session.State.PartyInfo.ID
                );

            foreach (var memberSession in memberSessions)
                memberSession.SendMessage(ProxyEndpoint.Client, origMsg);

            ChatManager.LastChatItemLinkSession = null;

            return ProxyMsgResult.Block;
        }

       
        public static ProxyMsgResult SendLocalChatMsgWithItemInfo(Message origMsg, AgentNetEngine engine, AgentSession session)
        {
            const float LocalChatRange = 41.00f;

            AppendItemInfo(origMsg, session);
            session.State.ChatItemLinkInfo.Reset();

            List<AgentSession> inRange = ServiceManager.GetAgentSessionsInRange(
                session.State.CurRegionID,
                session.State.LastPosX,
                session.State.LastPosZ,
                LocalChatRange);

            //Broadcast new customized msg.
            foreach (var cur in inRange)
                cur.SendMessage(ProxyEndpoint.Client, origMsg);

            ChatManager.LastChatItemLinkSession = null;

            return ProxyMsgResult.Block;
        }

        public static ProxyMsgResult SendGuildChatMsgWithItemInfo(Message origMsg, AgentNetEngine engine, AgentSession session)
        {
            AppendItemInfo(origMsg, session);
            session.State.ChatItemLinkInfo.Reset();

            //Broadcast message to players ingame only.
            foreach (GuildMemberInfo memberInfo in session.State.GuildInfo.Members)
            {
                if (ServiceManager.TryGetAgentSessionByCharID(out AgentSession memberSession, memberInfo.CharID))
                {
                    memberSession.SendMessage(ProxyEndpoint.Client, origMsg);
                }
            }

             ChatManager.LastChatItemLinkSession = null;

            return ProxyMsgResult.Block;
        }

        public static ProxyMsgResult SendGlobalChatMsg(Message origMsg, string msgText, AgentNetEngine engine, AgentSession session)
        {
            ChatManager.LastGlobalMsgSession = null;
            ChatConfig chatCfg = ConfigManager.Chat;
            MasterClientConfig masterCfg = ConfigManager.MasterClientConfig;

            var newMsg = new Message(AgentMsgID.Remote.ChatUpdate);
            newMsg.Write(ChatType.Global);

            bool isMultiShardGlobal = chatCfg.MultiShardGlobalRefItemIds.Contains(
              session.State.LastGlobalChatRefItemID
              );

            string newText;
            string charname = session.State.CharName;

            if (masterCfg.Enable && chatCfg.EnableMultiShardGlobalBroadcast && isMultiShardGlobal)
                charname = "[" + charname + "]" + chatCfg.MultiShardGlobalMsgHintText;

            newMsg.WriteStringASCII(charname);
            newMsg.WriteStringASCII(msgText);


            GlobalChatColorDef colorDef = null;
            uint chatColor = 0xFFFFFF00;

            //24.08.2022 update - global colors
            colorDef = chatCfg.GlobalColors.FirstOrDefault(
                def => def.RefItemID == session.State.LastGlobalChatRefItemID
                );

            if (colorDef != null)
                chatColor = Convert.ToUInt32(colorDef.ColorHex, 16);

            newMsg.Write<uint>(chatColor);


       

            //Broadcast new customized msg.
            if (!masterCfg.Enable || !chatCfg.EnableMultiShardGlobalBroadcast || !isMultiShardGlobal)
            {
                ServiceManager.BroadcastToAllSpawnedAgentClients(newMsg);
                return ProxyMsgResult.Block;
            }


            if (masterCfg.Enable && chatCfg.EnableMultiShardGlobalBroadcast)
            {
                var broadcastMsg = MasterNetMsgBuilder.BuildMsgForBroadcast(
                    newMsg, Network.MasterBroadcastMsgTargetType.Players, "Phoenix.FilterApp"
                    );

                //Logger.Info("Sending global chat(with info) broadcast req to master srv.");
                ServiceManager.MasterClientSession?.SendMessage(broadcastMsg);
            }

            return ProxyMsgResult.Block;
        }

        //Typically handling 0x3026 here.
        public static ProxyMsgResult SendGlobalChatMsgWithItemInfo(Message origMsg, string msgText, AgentNetEngine engine, AgentSession session)
        {
            ChatConfig chatCfg = ConfigManager.Chat;
            MasterClientConfig masterCfg = ConfigManager.MasterClientConfig;

            var newMsg = new Message(AgentMsgID.Remote.ChatUpdate);
            newMsg.Write(ChatType.Global);

            bool isMultiShardGlobal = chatCfg.MultiShardGlobalRefItemIds.Contains(
                session.State.LastGlobalChatRefItemID
                );

            string newText;
            string charname = session.State.CharName;

            if (masterCfg.Enable && chatCfg.EnableMultiShardGlobalBroadcast && isMultiShardGlobal)
                charname = "[" + charname + "]" + chatCfg.MultiShardGlobalMsgHintText;

            newMsg.WriteStringASCII(charname);
            newMsg.WriteStringASCII(msgText);

            AppendItemInfo(newMsg, session);


            GlobalChatColorDef colorDef = null;
            uint chatColor = 0xFFFFFF00;

            //24.08.2022 update - global colors
            colorDef = chatCfg.GlobalColors.FirstOrDefault(
                def => def.RefItemID == session.State.LastGlobalChatRefItemID
                );

            if (colorDef != null)
                chatColor = Convert.ToUInt32(colorDef.ColorHex, 16);

            newMsg.Write<uint>(chatColor);

            session.State.ChatItemLinkInfo.Reset();
            ChatManager.LastChatItemLinkSession = null;

            //Broadcast new customized msg.
            if (!masterCfg.Enable || !chatCfg.EnableMultiShardGlobalBroadcast || !isMultiShardGlobal)
            {
                ServiceManager.BroadcastToAllSpawnedAgentClients(newMsg);
                return ProxyMsgResult.Block;
            }


            if(masterCfg.Enable && chatCfg.EnableMultiShardGlobalBroadcast)
            {
                var broadcastMsg = MasterNetMsgBuilder.BuildMsgForBroadcast(
                    newMsg, Network.MasterBroadcastMsgTargetType.Players, "Phoenix.FilterApp"
                    );

                //Logger.Info("Sending global chat(with info) broadcast req to master srv.");
                ServiceManager.MasterClientSession?.SendMessage(broadcastMsg);
            }

            return ProxyMsgResult.Block;
        }

        public static bool AppendChatLinkItemInfoToMsg(BasicItemInfoDbRecord basicInfo, Message msg)
        {

            RefObjCommonDbRecord refObjInfo = RefDataManager.GetRefObjCommonDataByRefObjID(basicInfo.RefItemID);

            if (refObjInfo == null)
            {
                Logger.Error("Chat item link = failed to get item ref obj common info.");
                return false;
            }

            var tid = new TypeID
            (
                refObjInfo.CashItem,
                refObjInfo.Bionic,
                refObjInfo.TypeID1,
                refObjInfo.TypeID2,
                refObjInfo.TypeID3,
                refObjInfo.TypeID4
            );

            //30.10.2021, TODO: Add more "specific" checks for this to be the actual PROTECTOR items
            if (tid.IsEquipmentItem())
            {
                msg.Write<int>(0);                         //Don't know about this one yet
                msg.Write<int>(basicInfo.RefItemID);
                msg.Write<byte>(basicInfo.OptLevel);
                msg.Write<long>(basicInfo.Variance);   //Joymax: Consitently inconsistent

                //Special case for devil spirit (nasrun, rent time !)
                msg.Write<int>(basicInfo.Data);            //Data, for current durability and similar stuff ?

                msg.Write<byte>(basicInfo.MagParamNum);

                foreach (long magParam in basicInfo.MagParams)
                {
                    //lower / higher parts ?
                    msg.Write<uint>((uint)(magParam % 4294967296));
                    msg.Write<uint>((uint)(magParam / 4294967296));
                }

                //Get and write the binding options 
                List<BindingOptionWithInfoDbRecord> allBindingOpts =
                    DbManager.FilterDB.GetBindingOptionWithItemDbRecord(basicInfo.ID64);

                List<BindingOptionWithInfoDbRecord> socketBindOpts =
                    allBindingOpts.Where(opt => opt.OptType == 1).ToList();

                //Socket flag.
                msg.Write<byte>(1);
                msg.Write<byte>((byte)socketBindOpts.Count);

                foreach (BindingOptionWithInfoDbRecord opt in socketBindOpts)
                {
                    msg.Write<byte>(opt.Slot);
                    msg.Write<short>((short)opt.OptID);
                    msg.Write<short>(opt.OptLvl);
                    msg.Write<short>((short)opt.Param1);
                    msg.Write<short>((short)opt.Param2);
                }


                List<BindingOptionWithInfoDbRecord> advFlags =
                    allBindingOpts.Where(opt => opt.OptType == 2).ToList();

                //Adv elixit opt
                msg.Write<byte>(2);
                msg.Write<byte>((byte)advFlags.Count);
                foreach (BindingOptionWithInfoDbRecord opt in advFlags)
                {
                    msg.Write<byte>(opt.Slot);
                    msg.Write<int>(opt.OptID);
                    msg.Write<int>(opt.OptValue);
                }

            }

            if (tid.IsCosItem())
            {
                if (tid.IsAttackPetItem() || tid.IsGrabPetItem())
                {
                    bool isNeverUsed = false;

                    msg.Write<int>(0);
                    msg.Write<int>(basicInfo.RefItemID);

                    if (basicInfo.Data != 0)
                    {
                        PetRentTimeInfoDbRecord rentInfo = DbManager.FilterDB.GetPetRentInfo(
                            basicInfo.Data
                        );

                        //There is some data linked, so, the pet was used some time
                        isNeverUsed = false;

                        byte state = 3;

                        //attack pet
                        if (rentInfo.State == 1 || rentInfo.State == 3)
                            state = 3; //when alive
                        else state = 4; //when dead

                        if (tid.IsGrabPetItem())
                        {
                            if (rentInfo.RentEndTime <= 0)
                                state = 4;
                        }

                        msg.Write<byte>(state); //alive? pretty fine for our particular needs
                        msg.Write<int>(rentInfo.RefCharID);
                        msg.WriteStringASCII(rentInfo.PetName);

                        //Special case for pets with rental time.
                        if (tid.IsGrabPetItem())
                            msg.Write<int>(rentInfo.RentEndTime);

                        msg.Write<bool>(isNeverUsed); //dunno
                    }
                    else
                    {
                        isNeverUsed = true;
                        msg.Write<bool>(isNeverUsed);
                    }
                }
            }

            if (tid.IsEtcItem())
            {
                msg.Write<int>(0);
                msg.Write<int>(basicInfo.RefItemID);
                msg.Write<short>((short)basicInfo.Data);
                //Well.. they store the quantity at Data for ETC items, dunno..

                if (tid.IsEtcMagicStone() || tid.IsEtcAttributeStone())
                    msg.Write<short>(basicInfo.OptLevel);

                if (tid.IsEtcGachaCardItem())
                {
                    msg.Write<byte>(basicInfo.MagParamNum);
                    foreach (long magParam in basicInfo.MagParams)
                    {
                        msg.Write<uint>((uint)(magParam % 4294967296));
                        msg.Write<uint>((uint)(magParam / 4294967296));
                    }
                }
            }

            return true;
        }

        //NOTE: Currently only used to tell player the target player for whisper is offline.
        public static void SendChatErrorCode(AgentNetEngine engine, AgentSession session, ChatType chatType, byte chatIndex, ChatErrorCode code)
        {
            var msg = new Message(AgentMsgID.Remote.ChatResponse);
            msg.Write<byte>(0x02);
            msg.Write<ushort>((ushort)code);
            msg.Write<byte>((byte)chatType);
            msg.Write<byte>(chatIndex);
            engine.SendMessage(ProxyEndpoint.Client, session, msg);
        }

        public static void SendChatErrorCode(AgentSession session, ChatType chatType, byte chatIndex, ChatErrorCode code)
        {
            var msg = new Message(AgentMsgID.Remote.ChatResponse);
            msg.Write<byte>(0x02);
            msg.Write<ushort>((ushort)code);
            msg.Write<byte>((byte)chatType);
            msg.Write<byte>(chatIndex);
            session.SendMessage(ProxyEndpoint.Client, msg);
        }
    }
}
