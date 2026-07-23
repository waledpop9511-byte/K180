using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config.Agent;
using Phoenix.Data.Config.GUI;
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
    public enum BattleArenaMatchResultType : byte
    {
        Draw = 0,
        Win = 1,
        Loose = 2
    }

    public enum BattleArenaStateUpdateType : byte
    {
        ShowTimer = 8
    }

    enum AfkPlayerListUpdateType : byte
    {
        Add = 0,
        Remove = 1
    }

    public enum StallInfoUpdateType : byte
    {
        Name = 0,
        Message = 1
    }


    class FilterClientMsgBuilder
    {

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private const int MaxFortRankRecords = 6;
        private const int MaxChatMsgTextLen = 300;

        private static void AppendItemLinkInfoFromSessionState(AgentSession sender, Message msg)
        {
            //warning: baseInfo = null, if item moved while writing msg
            msg.Write<int>(sender.State.ChatItemLinkInfo.Items.Count);

            foreach (AgentItemLinkItemInfo itemInfo in sender.State.ChatItemLinkInfo.Items)
            {
                BasicItemInfoDbRecord baseInfo = DbManager.FilterDB.GetBasicItemInfo(
                    sender.State.DBID,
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

        public static void SendHidePlayerInfoRegions(AgentSession session)
        {
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.HidePlayerInfoRegionList);

            List<short> regions = RefDataManager.GetHidePlayerInfoRegions();

            msg.Write<int>(regions.Count);
            regions.ForEach(region => msg.Write<short>(region));

            session.SendMessage(ProxyEndpoint.Client, msg); 
        }
        
        public static Message BuildPartyMatchUpdateMsg(int gameID, string title)
        {
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.PartyMatchInfoUpdate);

            msg.Write<int>(gameID);
            msg.WriteStringUnicode(title);

            return msg;
        }

        public static Message BuildStallInfoUpdateMsg(StallInfoUpdateType type, int gameID, string text)
        {
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.StallInfoUpdate);
            msg.Write(type);

            msg.Write<int>(gameID);
            msg.WriteStringUnicode(text);

            return msg;
        }

        public static void SendStallInfoList(AgentSession session)
        {
            int nMaxRecordsPerPacket = 50;

            if (RefDataManager.StallCustomInfoMap.Count <= nMaxRecordsPerPacket)
            {
                var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                msg.Write(FilterClientAckMsgType.StallInfoList);

                msg.Write<int>(RefDataManager.StallCustomInfoMap.Count);
                foreach (var record in RefDataManager.StallCustomInfoMap)
                {
                    msg.Write<int>(record.Key);
                    msg.WriteStringUnicode(record.Value.Name);
                    msg.WriteStringUnicode(record.Value.Message);
                }

                session.SendMessage(ProxyEndpoint.Client, msg);
                return;
            }

            var copy = new List<KeyValuePair<int, StallCustomInfo>>(RefDataManager.StallCustomInfoMap.ToList());

            int nFullPacketCount = (copy.Count / nMaxRecordsPerPacket);
            if (nFullPacketCount == 0)
                nFullPacketCount = 1;

            var recordsSplit = new List<List<KeyValuePair<int, StallCustomInfo>>>();
            for (int i = 0; i < nFullPacketCount; i++)
            {
                List<KeyValuePair<int, StallCustomInfo>> lst = copy.ToList().GetRange(0, nMaxRecordsPerPacket);
                recordsSplit.Add(lst);
                copy.RemoveRange(0, nMaxRecordsPerPacket);
            }

            if (copy.Count > 0)
                recordsSplit.Add(copy);

            foreach (var recordLst in recordsSplit)
            {
                var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                msg.Write(FilterClientAckMsgType.StallInfoList);
                msg.Write(recordLst.Count);

                foreach (KeyValuePair<int, StallCustomInfo> record in recordLst)
                {
                    msg.Write<int>(record.Key);
                    msg.WriteStringUnicode(record.Value.Name);
                    msg.WriteStringUnicode(record.Value.Message);
                }

                session.SendMessage(ProxyEndpoint.Client, msg);
            }
        }

        public static void SendPartyMatchInfoList(AgentSession session)
        {
            int nMaxRecordsPerPacket = 50;

            if (RefDataManager.PartyMatchInfoMap.Count <= nMaxRecordsPerPacket)
            {
                var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                msg.Write(FilterClientAckMsgType.PartyMatchInfoList);

                msg.Write<int>(RefDataManager.PartyMatchInfoMap.Count);
                foreach (var record in RefDataManager.PartyMatchInfoMap)
                {
                    msg.Write<int>(record.Key);
                    msg.WriteStringUnicode(record.Value.Title);
                }

                session.SendMessage(ProxyEndpoint.Client, msg);
                return;
            }

            var copy = new List<KeyValuePair<int, PartyMatchCustomInfo>>(RefDataManager.PartyMatchInfoMap.ToList());

            int nFullPacketCount = (copy.Count / nMaxRecordsPerPacket);
            if (nFullPacketCount == 0)
                nFullPacketCount = 1;

            var recordsSplit = new List<List<KeyValuePair<int, PartyMatchCustomInfo>>>();
            for (int i = 0; i < nFullPacketCount; i++)
            {
                List<KeyValuePair<int, PartyMatchCustomInfo>> lst = copy.ToList().GetRange(0, nMaxRecordsPerPacket);
                recordsSplit.Add(lst);
                copy.RemoveRange(0, nMaxRecordsPerPacket);
            }

            if (copy.Count > 0)
                recordsSplit.Add(copy);

            foreach (var recordLst in recordsSplit)
            {
                var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                msg.Write(FilterClientAckMsgType.PartyMatchInfoList);
                msg.Write(recordLst.Count);

                foreach (KeyValuePair<int, PartyMatchCustomInfo> record in recordLst)
                {
                    msg.Write<int>(record.Key);
                    msg.WriteStringUnicode(record.Value.Title);
                }

                session.SendMessage(ProxyEndpoint.Client, msg);
            }
        }

        public static void SendChatMsgNew(AgentSession sender, Message reqMsg, ChatType chatType, byte index, string receiver, string unicodeText, string asciiText)
        {
            try
            {
                bool bHasLinkedItems = sender.State.ChatItemLinkInfo.HasInfo;

                var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                msg.Write<FilterClientAckMsgType>(FilterClientAckMsgType.ChatInfoNew);
                var finalText = new StringBuilder();

                if (chatType == ChatType.Local)
                {
                    string name = sender.State.CharName;

                    if (sender.State.CharDataRecord.IsOnJob)
                        name = $"*{sender.State.CharDataRecord.NickName}";

                    finalText.AppendFormat("{0}:{1}", name, unicodeText);

                    if (finalText.Length > MaxChatMsgTextLen)
                        return;

                    
                    msg.Write(chatType);
                    msg.WriteStringUnicode(finalText.ToString());
                    msg.Write<int>(sender.State.GameID);

                    try
                    {
                        if (bHasLinkedItems)
                            AppendItemLinkInfoFromSessionState(sender, msg);
                    }
                    catch
                    {
                        sender.State.ChatItemLinkInfo.Reset();
                        return;
                    }

                    const float LocalChatRange = 41.00f;

                    List<AgentSession> inRange = ServiceManager.GetAgentSessionsInRange(
                      sender.State.CurRegionID,
                      sender.State.LastPosX,
                      sender.State.LastPosZ,
                      LocalChatRange);


                    sender.State.ChatItemLinkInfo.Reset();

                    var msgForBots = new Message(AgentMsgID.Remote.ChatUpdate);
                    msgForBots.Write<ChatType>(ChatType.Local);
                    msgForBots.Write<int>(sender.State.GameID);
                    msgForBots.WriteStringASCII(asciiText);

                    foreach (AgentSession session in inRange)
                    {
                        session.SendMessage(ProxyEndpoint.Client, msg);
                        session.SendMessage(ProxyEndpoint.Client, msgForBots);
                    }
                }

                if (chatType == ChatType.LocalGameMaster)
                {
                    finalText.AppendFormat("{0}:{1}", sender.State.CharName, unicodeText);

                    if (finalText.Length > MaxChatMsgTextLen)
                        return;


                    msg.Write(chatType);
                    msg.WriteStringUnicode(finalText.ToString());
                    msg.Write<int>(sender.State.GameID);

                    try
                    {
                        if (bHasLinkedItems)
                            AppendItemLinkInfoFromSessionState(sender, msg);
                    }
                    catch
                    {
                        sender.State.ChatItemLinkInfo.Reset();
                        return;
                    }

                    const float LocalChatRange = 41.00f;

                    List<AgentSession> inRange = ServiceManager.GetAgentSessionsInRange(
                      sender.State.CurRegionID,
                      sender.State.LastPosX,
                      sender.State.LastPosZ,
                      LocalChatRange);


                    sender.State.ChatItemLinkInfo.Reset();

                    var msgForBots = new Message(AgentMsgID.Remote.ChatUpdate);
                    msgForBots.Write<ChatType>(ChatType.LocalGameMaster);
                    msgForBots.Write<int>(sender.State.GameID);
                    msgForBots.WriteStringASCII(asciiText);

                    foreach (AgentSession session in inRange)
                    {
                        session.SendMessage(ProxyEndpoint.Client, msg);
                        session.SendMessage(ProxyEndpoint.Client, msgForBots);
                    }
                }


                if (chatType == ChatType.Guild)
                {
                    //Restrict using guild chat completely if sender is not in guild.
                    lock(sender.State.GuildInfo.Lock)
                    {
                        if (sender.State.GuildInfo.Members.Count == 0)
                            return;
                    }

                    finalText.AppendFormat("{0}({1}):{2}", sender.State.CharName, "Guild", unicodeText);
                    if (finalText.Length > MaxChatMsgTextLen)
                        return;


                    msg.Write(chatType);
                    msg.WriteStringUnicode(finalText.ToString());

                    try
                    {
                        if (bHasLinkedItems)
                            AppendItemLinkInfoFromSessionState(sender, msg);
                    }
                    catch
                    {
                        sender.State.ChatItemLinkInfo.Reset();
                        return;
                    }

                    sender.State.ChatItemLinkInfo.Reset();

                    var msgForBots = new Message(AgentMsgID.Remote.ChatUpdate);
                    msgForBots.Write<ChatType>(ChatType.Guild);
                    msgForBots.WriteStringASCII(sender.State.CharName);
                    msgForBots.WriteStringASCII(asciiText);

                    List<GuildMemberInfo> memberCopy = new();
                    lock (sender.State.GuildInfo.Lock)
                    {
                        memberCopy = new(sender.State.GuildInfo.Members);
                    }

                    foreach (var memberInfo in memberCopy)
                    {
                        bool gotSession = ServiceManager.TryGetAgentSessionByCharID(out AgentSession session, memberInfo.CharID);
                        if (!gotSession)
                            continue;

                        session.SendMessage(ProxyEndpoint.Client, msg);
                        session.SendMessage(ProxyEndpoint.Client, msgForBots);
                    }
                }

                if (chatType == ChatType.Union)
                {
                    //Restrict using union chat completely if sender is not in union.
                    lock (sender.State.UnionInfo.Lock)
                    {
                        if (sender.State.UnionInfo.Members.Count == 0)
                            return;
                    }

                    finalText.AppendFormat("{0}({1}{2}", sender.State.CharName, "Union", unicodeText);

                    if (finalText.Length > MaxChatMsgTextLen)
                        return;


                    msg.Write(chatType);
                    msg.WriteStringUnicode(finalText.ToString());

                    try
                    {
                        if (bHasLinkedItems)
                            AppendItemLinkInfoFromSessionState(sender, msg);
                    }
                    catch
                    {
                        sender.State.ChatItemLinkInfo.Reset();
                        return;
                    }

                    sender.State.ChatItemLinkInfo.Reset();

                    var msgForBots = new Message(AgentMsgID.Remote.ChatUpdate);
                    msgForBots.Write<ChatType>(ChatType.Union);
                    msgForBots.WriteStringASCII(sender.State.CharName);
                    msgForBots.WriteStringASCII(asciiText);

                    List<AgentSession> sessions = ServiceManager.GetAgentSessionsByUnionID(sender.State.UnionInfo.ID);
                    foreach (AgentSession session in sessions)
                    {
                        session.SendMessage(ProxyEndpoint.Client, msg);
                        session.SendMessage(ProxyEndpoint.Client, msgForBots);
                    }
                }

                if (chatType == ChatType.Party)
                {
                    //Restring party chat usage completely if member not in party.
                    lock(sender.State.PartyInfo.Lock)
                    {
                        if (sender.State.PartyInfo.Members.Count == 0)
                            return;
                    }

                    string name = sender.State.CharName;

                    if (sender.State.CharDataRecord.IsOnJob)
                        name = $"*{sender.State.CharDataRecord.NickName}";

                    finalText.AppendFormat("{0}({1}):{2}", name, "Party", unicodeText);

                    if (finalText.Length > MaxChatMsgTextLen)
                        return;


                    msg.Write(chatType);
                    msg.WriteStringUnicode(finalText.ToString());

                    try
                    {
                        if (bHasLinkedItems)
                            AppendItemLinkInfoFromSessionState(sender, msg);
                    }
                    catch
                    {
                        sender.State.ChatItemLinkInfo.Reset();
                        return;
                    }

                    sender.State.ChatItemLinkInfo.Reset();


                    var msgForBots = new Message(AgentMsgID.Remote.ChatUpdate);
                    msgForBots.Write<ChatType>(ChatType.Party);
                    msgForBots.WriteStringASCII(sender.State.CharName);
                    msgForBots.WriteStringASCII(asciiText);

                    List<AgentSession> sessions = ServiceManager.GetAgentsSessionsByPartyID(sender.State.PartyInfo.ID);
                    foreach (AgentSession session in sessions)
                    {
                        session.SendMessage(ProxyEndpoint.Client, msg);
                        session.SendMessage(ProxyEndpoint.Client, msgForBots);
                    }
                }

                if (chatType == ChatType.Academy)
                {
                    //Restring party chat usage completely if member not in party.
                    lock (sender.State.AcademyInfo.Lock)
                    {
                        if (sender.State.AcademyInfo.Members.Count == 0)
                            return;
                    }

                    finalText.AppendFormat("{0}({1}):{2}", sender.State.CharName, "Academy", unicodeText);
                    if (finalText.Length > MaxChatMsgTextLen)
                        return;


                    msg.Write(chatType);
                    msg.WriteStringUnicode(finalText.ToString());

                    try
                    {
                        if (bHasLinkedItems)
                            AppendItemLinkInfoFromSessionState(sender, msg);
                    }
                    catch
                    {
                        sender.State.ChatItemLinkInfo.Reset();
                        return;
                    }

                    sender.State.ChatItemLinkInfo.Reset();

                    var msgForBots = new Message(AgentMsgID.Remote.ChatUpdate);
                    msgForBots.Write<ChatType>(ChatType.Academy);
                    msgForBots.WriteStringASCII(sender.State.CharName);
                    msgForBots.WriteStringASCII(asciiText);


                    List<AgentSession> sessions = ServiceManager.GetAgentSessionsInSameAcademy(sender);
                    foreach (AgentSession session in sessions)
                    {
                        session.SendMessage(ProxyEndpoint.Client, msg);
                        session.SendMessage(ProxyEndpoint.Client, msgForBots);
                    }
                }

                if(chatType == ChatType.Stall)
                {
                    if (sender.State.StallInfo.UniqueID == -1)
                        return;

                    string name = sender.State.CharName;

                    if (sender.State.CharDataRecord.IsOnJob)
                        name = $"*{sender.State.CharDataRecord.NickName}";

                    finalText.AppendFormat("{0}:{1}", name, unicodeText);

                    if (finalText.Length > MaxChatMsgTextLen)
                        return;


                    msg.Write(chatType);
                    msg.WriteStringUnicode(finalText.ToString());

                    try
                    {
                        if (bHasLinkedItems)
                            AppendItemLinkInfoFromSessionState(sender, msg);
                    }
                    catch
                    {
                        sender.State.ChatItemLinkInfo.Reset();
                        return;
                    }

                    sender.State.ChatItemLinkInfo.Reset();

                    var msgForBots = new Message(AgentMsgID.Remote.ChatUpdate);
                    msgForBots.Write<ChatType>(ChatType.Stall);
                    msgForBots.WriteStringASCII(sender.State.CharName);
                    msgForBots.WriteStringASCII(asciiText);


                    List<AgentSession> sessions = ServiceManager.GetAgentSessionsByStallUniqueID(
                        sender.State.StallInfo.UniqueID
                        );

                    foreach (AgentSession session in sessions)
                    {
                        session.SendMessage(ProxyEndpoint.Client, msg);
                        session.SendMessage(ProxyEndpoint.Client, msgForBots);
                    }
                }

                if (chatType == ChatType.Private)
                {
                    if (!ServiceManager.TryGetAgentSessionByCharname(out AgentSession receiverSession, receiver))
                    {
                        ChatManager.SendChatErrorCode(
                            sender,
                            ChatType.Private,
                            index,
                            ChatErrorCode.CannotFindTarget
                            );

                        return;
                    }

                    //Special case, different for sender and receiver.
                    var sbSender = new StringBuilder();
                    sbSender.AppendFormat("{0}({1}):{2}", receiver, "TO", unicodeText);

                    if (sbSender.Length > MaxChatMsgTextLen)
                        return;


                    var sbReceiver = new StringBuilder();
                    sbReceiver.AppendFormat("{0}({1}):{2}", sender.State.CharName, "FROM", unicodeText);

                    if (sbReceiver.Length > MaxChatMsgTextLen)
                        return;


                    //Message to be sent to sender.
                    var msgForSender = new Message(FilterClientMsgID.Remote.FilterClientResp);
                    msgForSender.Write<FilterClientAckMsgType>(FilterClientAckMsgType.ChatInfoNew);
                    msgForSender.Write(chatType);
                    msgForSender.WriteStringUnicode(sbSender.ToString());

                    //Message to be sent to receiver.
                    var msgForReceiver = new Message(FilterClientMsgID.Remote.FilterClientResp);
                    msgForReceiver.Write<FilterClientAckMsgType>(FilterClientAckMsgType.ChatInfoNew);
                    msgForReceiver.Write(chatType);
                    msgForReceiver.WriteStringUnicode(sbReceiver.ToString());

                    var msgForReceiverBot = new Message(AgentMsgID.Remote.ChatUpdate);
                    msgForReceiverBot.Write<ChatType>(ChatType.Private);
                    msgForReceiverBot.WriteStringASCII(sender.State.CharName);
                    msgForReceiverBot.WriteStringASCII(asciiText);

                    try
                    {
                        if (bHasLinkedItems)
                        {
                            AppendItemLinkInfoFromSessionState(sender, msgForSender);
                            AppendItemLinkInfoFromSessionState(sender, msgForReceiver);
                        }
                    }
                    catch
                    {
                        sender.State.ChatItemLinkInfo.Reset();
                        return;
                    }

                    sender.State.ChatItemLinkInfo.Reset();
                    sender.SendMessage(ProxyEndpoint.Client, msgForSender);
                   
                    receiverSession.SendMessage(ProxyEndpoint.Client, msgForReceiver);
                    receiverSession.SendMessage(ProxyEndpoint.Client, msgForReceiverBot);
                }

                if (chatType == ChatType.Global)
                {
                    ChatConfig chatCfg = ConfigManager.Chat;
                    MasterClientConfig masterCfg = ConfigManager.MasterClientConfig;

                    string charname = sender.State.CharName;
                    bool isMultiShardGlobal = chatCfg.MultiShardGlobalRefItemIds.Contains(
                       sender.State.LastGlobalChatRefItemID
                       );

                    if (masterCfg.Enable && chatCfg.EnableMultiShardGlobalBroadcast && isMultiShardGlobal)
                        charname = "[" + charname + "]" + chatCfg.MultiShardGlobalMsgHintText;


                    finalText.AppendFormat("{0}:{1}", charname, unicodeText);

                    if (finalText.Length > MaxChatMsgTextLen)
                        return;


                    msg.Write(chatType);
                    msg.WriteStringUnicode(finalText.ToString());
                    msg.Write<int>(sender.State.GameID);

                    GlobalChatColorDef colorDef = null;
                    uint chatColor = 0xFFFFFF00;

                    //24.08.2022 update - global colors
                    colorDef = chatCfg.GlobalColors.FirstOrDefault(
                        def => def.RefItemID == sender.State.LastGlobalChatRefItemID
                        );

                    if (colorDef != null)
                        chatColor = Convert.ToUInt32(colorDef.ColorHex, 16);

                    msg.Write<uint>(chatColor);

                    try
                    {
                        if (bHasLinkedItems)
                            AppendItemLinkInfoFromSessionState(sender, msg);
                    }
                    catch
                    {
                        sender.State.ChatItemLinkInfo.Reset();
                        return;
                    }

                    sender.State.ChatItemLinkInfo.Reset();

                    var msgForBots = new Message(AgentMsgID.Remote.ChatUpdate);
                    msgForBots.Write<ChatType>(ChatType.Global);
                    msgForBots.WriteStringASCII(sender.State.CharName);
                    msgForBots.WriteStringASCII(asciiText);


                    List<AgentSession> sessions = ServiceManager.GetAllAgentSessions();


                    //Broadcast new customized msg.
                    if (!masterCfg.Enable || !chatCfg.EnableMultiShardGlobalBroadcast || !isMultiShardGlobal)
                    {
                        ServiceManager.BroadcastToAllSpawnedAgentClients(msg);
                        ServiceManager.BroadcastToAllSpawnedAgentClients(msgForBots);
                        return;
                    }


                    if (masterCfg.Enable && chatCfg.EnableMultiShardGlobalBroadcast)
                    {
                        var broadcastMsg = MasterNetMsgBuilder.BuildMsgForBroadcast(
                            msg, Network.MasterBroadcastMsgTargetType.Players, "Phoenix.FilterApp"
                            );

                        //Logger.Info("Sending global chat(with info) broadcast req to master srv.");
                        ServiceManager.MasterClientSession?.SendMessage(broadcastMsg);

                        var broadcastForBots = MasterNetMsgBuilder.BuildMsgForBroadcast(
                            msgForBots, Network.MasterBroadcastMsgTargetType.Players, "Phoenix.FilterApp"
                            );

                        ServiceManager.MasterClientSession?.SendMessage(broadcastForBots);
                    }

                }
            }
            catch(Exception ex)
            {
                //Logger.Warn(ex, "Exception while building up chat msg occoured");
                sender.State.ChatItemLinkInfo.Reset();
            }
        }
        public static void SendGuiEventScheduleMsg(AgentSession session)
        {
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.GuiEventSchedule);

            List<GuiEventScheduleDbRecord> records = RefDataManager.GetGuiEventScheduleDbRecords();

            int nCount = 0;

            for (int i = 0; i < 10; i++)
                if (GuiEventScheduleHelper.FindClosestEventTime(records, (byte)i) != null)
                    ++nCount;

            msg.Write<int>(nCount);

            for(int i = 0; i < 10; i++)
            {
                GuiEventScheduleDbRecord record = GuiEventScheduleHelper.FindClosestEventTime(records, (byte)i);

                if (record == null)
                    continue;

                msg.WriteStringASCII(record.Name);

                if (string.IsNullOrEmpty(record.DayOfWeek))
                {
                    bool isRunning = GuiEventScheduleHelper.IsEventRunning(records, (byte)i);
                    if(!isRunning)
                    {
                        var now = new TimeSpan(DateTime.Now.Hour, DateTime.Now.Minute, DateTime.Now.Second);
                        var start = new TimeSpan(record.StartTime.Hour, record.StartTime.Minute, record.StartTime.Second);

                        TimeSpan remain;

                        if (now > start)
                            remain = now - start;
                        else remain = start - now;

                        string remainStr = string.Format("In {0:D2}:{1:D2}:{2:D2}", remain.Hours, remain.Minutes, remain.Seconds);
                        msg.WriteStringASCII(remainStr);
                    }
                    else
                    {
                        msg.WriteStringASCII("Running");
                    }
                }
                else
                {
                    bool isRunning = GuiEventScheduleHelper.IsEventRunning(records, (byte)i);
                    
                    if (!isRunning)
                    {
                        var now = new TimeSpan(DateTime.Now.Hour, DateTime.Now.Minute, DateTime.Now.Second);
                        var start = new TimeSpan(record.StartTime.Hour, record.StartTime.Minute, record.StartTime.Second);

                        TimeSpan remain;
                        if (now > start)
                            remain = now - start;
                        else remain = start - now;

                        string remainStr = string.Format("At {0} {1:D2}:{2:D2}:{3:D2}",
                            record.DayOfWeek, record.StartTime.Hour, record.StartTime.Minute, record.StartTime.Minute
                            );
                        msg.WriteStringASCII(remainStr);
                    }
                    else
                    {
                        msg.WriteStringASCII("Running");
                    }
                }
            }

            session.SendMessage(ProxyEndpoint.Client, msg);
        }

        public static Message BuildArenaTimerWindowMsg(int seconds)
        {
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.ShowEventTimer);
            msg.Write<byte>(0);

            msg.Write<int>(seconds);
            return msg;
        }

        public static Message BuildShowBottomMsg(string message)
        {
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.ShowBottomMsg);
            msg.WriteStringUnicode(message);
            return msg;
        }

        public static Message BuildSetTopMsgVisibleMsg(bool visible)
        {
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.SetBottomMsgVisible);
            msg.Write<bool>(visible);
            return msg;
        }

        public static Message BuildShowBottomCooldownMsg(string message, int cooldownSec)
        {
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.ShowBottomCooldownMsg);
            msg.WriteStringUnicode(message);
            msg.Write(cooldownSec);
            return msg;
        }

        public static void SendShowBottomMsg(AgentNetEngine engine, AgentSession session, string msg) =>
            engine.SendMessage(ProxyEndpoint.Client, session, BuildShowBottomMsg(msg));

        public static void SendSetBottomMsgVisible(AgentNetEngine engine, AgentSession session, bool visible) =>
            engine.SendMessage(ProxyEndpoint.Client, session, BuildSetTopMsgVisibleMsg(visible));

        public static void SendShowBottomCooldownMsg(AgentNetEngine engine, AgentSession session, string msg, int cooldownSec) =>
            engine.SendMessage(ProxyEndpoint.Client, session, BuildShowBottomCooldownMsg(msg, cooldownSec));

        public static void BroadcastFortressKillRankInfo(RegionType fortType)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;
            if (!guiCfg.EnableFortressKillRankings)
                return;


            FortressRankingInfo guildRanking = RankingManager.GetFortressGuildRankingInfo(fortType);
            FortressRankingInfo playerRanking = RankingManager.GetFortressPlayerRankingInfo(fortType);

            Dictionary<string, int> guildRankings = guildRanking.GetTop(MaxFortRankRecords);
            Dictionary<string, int> playerRankings = playerRanking.GetTop(MaxFortRankRecords);

            //Build the message.
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.FortressKillRank);

            #region Guild ranking 

            msg.Write<int>(guildRankings.Count);

            foreach (KeyValuePair<string, int> kvp in guildRankings)
            {
                msg.WriteStringASCII(kvp.Key);
                msg.Write<int>(kvp.Value);
            }

            #endregion

            #region Player ranking

            msg.Write<int>(playerRankings.Count);

            foreach (KeyValuePair<string, int> kvp in playerRankings)
            {
                msg.WriteStringASCII(kvp.Key);
                msg.Write<int>(kvp.Value);
            }

            #endregion

            List<AgentNetEngine> agents = ServiceManager.GetAgentProxies();

            int broadcastedCount = 0;

            foreach (var agent in agents)
            {
                ICollection<AgentSession> sessions = agent.SessionManager.GetAllSessions();

                foreach (var session in sessions)
                {
                    if (RefDataManager.IsRegionOfType(fortType, session.State.CurRegionID))
                    {
                        session.SendMessage(ProxyEndpoint.Client, msg);
                        ++broadcastedCount;
                    }
                }
            }

            // Logger.Info($"[FortressKillRankInfo, rank] broadcasted sess cnt {broadcastedCount}.");
        }

        public static void SendFortressRankInfo(
            AgentNetEngine engine, AgentSession session, RegionType fortType)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;
            if (!guiCfg.EnableFortressKillRankings)
                return;


            FortressRankingInfo guildRanking = RankingManager.GetFortressGuildRankingInfo(fortType);
            FortressRankingInfo playerRanking = RankingManager.GetFortressPlayerRankingInfo(fortType);

            Dictionary<string, int> guildRankings = guildRanking.GetTop(MaxFortRankRecords);
            Dictionary<string, int> playerRankings = playerRanking.GetTop(MaxFortRankRecords);


            //Build the message.
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.FortressKillRank);

            #region Guild ranking 

            msg.Write<int>(guildRankings.Count);

            foreach (KeyValuePair<string, int> kvp in guildRankings)
            {
                msg.WriteStringASCII(kvp.Key);
                msg.Write<int>(kvp.Value);
            }

            #endregion

            #region Player ranking

            msg.Write<int>(playerRankings.Count);

            foreach (KeyValuePair<string, int> kvp in playerRankings)
            {
                msg.WriteStringASCII(kvp.Key);
                msg.Write<int>(kvp.Value);
            }

            #endregion

            engine.SendMessage(ProxyEndpoint.Client, session, msg);
        }

        //Only sent to players that are currently in fortress war regions.
        public static void BroadcastFortressRankFormVisibility(RegionType fortType, bool show)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;
            if (!guiCfg.EnableFortressKillRankings)
                return;

            List<AgentNetEngine> agents = ServiceManager.GetAgentProxies();

            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.FortressKillRankFormVisibility);
            msg.Write<bool>(show);

            int broadcastedCount = 0;

            foreach (var agent in agents)
            {
                ICollection<AgentSession> sessions = agent.SessionManager.GetAllSessions();

                foreach (var session in sessions)
                {
                    if (RefDataManager.IsRegionOfType(fortType, session.State.CurRegionID))
                    {
                        FilterClientMsgBuilder.SendFortressRankFormVisibility(agent, session, fortType, show);
                        ++broadcastedCount;
                    }
                }
            }

            //Logger.Info($"[FortressKillRankInfo, form visibility] broadcasted sess cnt {broadcastedCount}.");
        }

        public static void SendFortressRankFormVisibility(AgentNetEngine engine, AgentSession session, RegionType fortType, bool show)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;
            if (!guiCfg.EnableFortressKillRankings)
                return;


            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.FortressKillRankFormVisibility);
            msg.Write<bool>(show);
            engine.SendMessage(ProxyEndpoint.Client, session, msg);
        }

        public static void SendFilterSystemMsg(AgentSession session, string format, params object[] args)
        {
            const bool useNewSystem = false;

            if (useNewSystem)
            {
                FilterClientMsgBuilder.SendTopAndSysMsg(session,
                    string.Format(format, args),
                    AutoTopMsgType.Warning, 0xDEADBEEF, 1);
            }
            else
            {
                var msg = new Message(AgentMsgID.Remote.ChatUpdate);

                msg.Write(ChatType.Notice);
                msg.WriteStringASCII(string.Format(format, args));

                session.SendMessage(ProxyEndpoint.Client, msg);
            }
        }

        public static void SendCosUnsummonReq(
            AgentNetEngine engine, AgentSession session, uint cosGameID
            )
        {
            var msg = new Message(AgentMsgID.Client.CosUnsummonRequest);
            msg.Write<uint>(cosGameID);

            engine.SendMessage(ProxyEndpoint.Remote, session, msg);
        }

        public static void SendCosUnmountReq(
            AgentNetEngine engine, AgentSession session, uint cosGameID)
        {
            var msg = new Message(AgentMsgID.Client.CosUpdateMountState);
            msg.Write<byte>(0x00); //unmount
            msg.Write<uint>(cosGameID);

            engine.SendMessage(ProxyEndpoint.Remote, session, msg);
        }

        public static Message BuildTopMsg(string text, AutoTopMsgType type)
        {
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.ShowTopMessage);
            msg.WriteStringUnicode(text);
            msg.Write(type);
            return msg;
        }

        public static Message BuildSysMsg(string text, uint color, int fontSize)
        {
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.ShowSysMessage);
            msg.WriteStringUnicode(text);
            msg.Write<uint>(color);
            msg.Write<int>(fontSize);
            return msg;
        }

        public static void SendTopMsg(AgentSession session, string text, AutoTopMsgType type)
        {
            Message msg = BuildTopMsg(text, type);
            session.SendMessage(ProxyEndpoint.Client, msg);
        }

        public static void SendSysMsg(AgentSession session, string text, uint color, int fontSize)
        {
            Message msg = BuildSysMsg(text, color, fontSize);
            session.SendMessage(ProxyEndpoint.Client, msg);
        }

        public static void SendTopAndSysMsg(AgentSession session, string text,
            AutoTopMsgType topMsgType,
            uint sysMsgColor,
            int sysMsgFontSize)
        {
            SendTopMsg(session, text, topMsgType);
            SendSysMsg(session, text, sysMsgColor, sysMsgFontSize);
        }

        public static void SendCharIconInfoMsgs(AgentSession session)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;

            if (!guiCfg.EnableCustomCharIcons)
                return;


            //Reference data mappings for icons.
            var iconInfo = new Message(FilterClientMsgID.Remote.FilterClientResp);
            iconInfo.Write(FilterClientAckMsgType.CharIconRefMappings);

            List<CharIconRefMappingDbRecord> refIcons = RefDataManager.GetCharIconRefMappings();

            iconInfo.Write<int>(refIcons.Count);

            foreach (CharIconRefMappingDbRecord record in refIcons)
            {
                iconInfo.Write<int>(record.IconID);
                iconInfo.Write<byte>(record.IconType);
                iconInfo.WriteStringASCII(record.IconPath);
            }

            session.SendMessage(ProxyEndpoint.Client, iconInfo);

            //Now, send the charname - icon mappings.
            List<CharIconCharMappingRecord> charIcons = DbManager.FilterDB.GetCharIconCharMappingDbRecords();

            int nMaxRecordsPerPacket = 50;

            #region All data sent in a single packet

            //The total count of records is below max records in packet, no splitting needed - 
            //all of them can be sent in a single packet.
            if (charIcons.Count <= nMaxRecordsPerPacket)
            {
                //Actual charname : icon type : icon id mappings.
                var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                msg.Write(FilterClientAckMsgType.CharIconCharMappings);

                msg.Write<int>(charIcons.Count);

                foreach (CharIconCharMappingRecord record in charIcons)
                {
                    msg.WriteStringASCII(record.Charname);
                    msg.Write<byte>(record.IconType);
                    msg.Write<int>(record.RefIconID);
                }

                session.SendMessage(ProxyEndpoint.Client, msg);
                return;
            }

            #endregion

            #region Data split into multiple packets

            //==========================================================================
            //The total record count exeeds max records per packet.. 
            //so, the data needs to be split into multiple packets.
            int nFullPacketCount = (charIcons.Count / nMaxRecordsPerPacket);

            if (nFullPacketCount == 0)
                nFullPacketCount = 1;

            var recordsSplit = new List<List<CharIconCharMappingRecord>>();

            for (int i = 0; i < nFullPacketCount; i++)
            {
                List<CharIconCharMappingRecord> lst = charIcons.GetRange(0, nMaxRecordsPerPacket);
                recordsSplit.Add(lst);
                charIcons.RemoveRange(0, nMaxRecordsPerPacket);
            }

            //Add tail.
            if (charIcons.Count > 0)
                recordsSplit.Add(charIcons);

            foreach (var recordLst in recordsSplit)
            {
                var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                msg.Write(FilterClientAckMsgType.CharIconCharMappings);
                msg.Write(recordLst.Count);

                foreach (CharIconCharMappingRecord record in recordLst)
                {
                    msg.WriteStringASCII(record.Charname);
                    msg.Write<byte>(record.IconType);
                    msg.Write<int>(record.RefIconID);
                }

                session.SendMessage(ProxyEndpoint.Client, msg);
            }

            #endregion

        }

        //Send on spawn
        public static void SendCharNameColors(AgentSession session, bool onlyNonUpdated)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;
            if (!guiCfg.EnableCharnameColorsByDB)
                return;

            List<CharNameColorDbRecord> records = DbManager.FilterDB.GetCharNameColors(onlyNonUpdated);

            const int nMaxRecordsPerPacket = 50;

            #region All data sent in single packet

            if (records.Count <= nMaxRecordsPerPacket)
            {
                var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                msg.Write(FilterClientAckMsgType.CharNameColors);

                msg.Write<int>(records.Count);

                foreach (var record in records)
                {
                    msg.WriteStringASCII(record.CharName);
                    msg.Write<byte>(record.ColorR);
                    msg.Write<byte>(record.ColorG);
                    msg.Write<byte>(record.ColorB);
                }

                session.SendMessage(ProxyEndpoint.Client, msg);
                return;
            }

            #endregion

            #region Data split into multiple packets

            int nFullPacketCount = (records.Count / nMaxRecordsPerPacket);

            if (nFullPacketCount == 0)
                nFullPacketCount = 1;

            var recordsSplit = new List<List<CharNameColorDbRecord>>();

            for (int i = 0; i < nFullPacketCount; i++)
            {
                List<CharNameColorDbRecord> lst = records.GetRange(0, nMaxRecordsPerPacket);
                recordsSplit.Add(lst);
                records.RemoveRange(0, nMaxRecordsPerPacket);
            }

            //Add tail
            if (records.Count > 0)
                recordsSplit.Add(records);


            foreach (var recordList in recordsSplit)
            {
                var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                msg.Write(FilterClientAckMsgType.CharNameColors);

                msg.Write(recordList.Count);

                foreach (CharNameColorDbRecord cur in recordList)
                {
                    msg.WriteStringASCII(cur.CharName);
                    msg.Write<byte>(cur.ColorR);
                    msg.Write<byte>(cur.ColorG);
                    msg.Write<byte>(cur.ColorB);
                }

                session.SendMessage(ProxyEndpoint.Client, msg);
            }
            #endregion
        }

        public static void SendHideMapRegionIDs(AgentSession session)
        {
            List<short> records = RefDataManager.GetHideMapRegionIDs();

            const int nMaxRecordsPerPacket = 500;

            #region All data sent in single packet

            if (records.Count <= nMaxRecordsPerPacket)
            {
                var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                msg.Write(FilterClientAckMsgType.HideMapRegionIDs);

                msg.Write<int>(records.Count);

                foreach (short regionID in records)
                    msg.Write(regionID);

                session.SendMessage(ProxyEndpoint.Client, msg);
                return;
            }

            #endregion

            #region Data split into multiple packets

            int nFullPacketCount = (records.Count / nMaxRecordsPerPacket);

            if (nFullPacketCount == 0)
                nFullPacketCount = 1;

            var recordsSplit = new List<List<short>>();

            for (int i = 0; i < nFullPacketCount; i++)
            {
                List<short> lst = records.GetRange(0, nMaxRecordsPerPacket);
                recordsSplit.Add(lst);
                records.RemoveRange(0, nMaxRecordsPerPacket);
            }

            //Add tail
            if (records.Count > 0)
                recordsSplit.Add(records);


            foreach (var recordList in recordsSplit)
            {
                var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
                msg.Write(FilterClientAckMsgType.HideMapRegionIDs);

                msg.Write(recordList.Count);

                foreach (short regionID in recordList)
                    msg.Write(regionID);

                session.SendMessage(ProxyEndpoint.Client, msg);
            }
            #endregion
        }

        public static Message BuildAfkPlayersListMsg()
        {
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.AfkPlayerList);

            List<int> afkGameIDs = ServiceManager.GetAfkBubbleSessionGameIDs();

            msg.Write<int>(afkGameIDs.Count);
            afkGameIDs.ForEach(gid => msg.Write<int>(gid));

            return msg;
        }

        public static void SendAfkPlayersListMsg(AgentSession session)
        {
            MiscConfig config = ConfigManager.Misc;
            if (config.EnableAfkBubbles)
                session.SendMessage(ProxyEndpoint.Client, BuildAfkPlayersListMsg());
        }

        public static Message BuildAfkPlayersListUpdateMsg(int gid, AfkPlayerListUpdateType updateType)
        {
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.AfkPlayerListUpdate);
            msg.Write(updateType);
            msg.Write<int>(gid);
            return msg;
        }


        public static void SendPinnedTopMsg(AgentSession session)
        {
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.PinnedTopMsg);

            List<TopMsgPinDbRecord> records = DbManager.FilterDB.GetTopMsgPinDbRecords();
            TopMsgPinDbRecord record = records.FirstOrDefault();

            if (record == null)
                return;

            msg.WriteStringUnicode(record.Text);

            //calculate remain time
            TimeSpan remainDuration = record.EndTime - record.StartTime;
            msg.Write<int>((int)remainDuration.TotalSeconds);

            session.SendMessage(ProxyEndpoint.Client, msg);
        } 

        public static void SendAskBeforeUseItemIDs(AgentSession session)
        {
            var msg = new Message(FilterClientMsgID.Remote.FilterClientResp);
            msg.Write(FilterClientAckMsgType.ItemAskBeforeUseList);

            List<int> records = RefDataManager.GetItemAskBeforeUseRecords();

            if (records.Count > 1000)
                Logger.Warn("Warning: AskBeforeUse item count > 1000");

            msg.Write<int>(records.Count);
            foreach (int refItemID in records)
                msg.Write<int>(refItemID);

            session.SendMessage(ProxyEndpoint.Client, msg);
        }
    }
}
