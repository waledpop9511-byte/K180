using System;
using System.Collections.Generic;
using System.Data.SqlTypes;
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

namespace Phoenix.FilterApp.Agent.Handlers
{
    public enum ChatType : byte
    {
        Local = 1,
        Private = 2,
        LocalGameMaster = 3,
        Party = 4,
        Guild = 5,
        Global = 6,
        Notice = 7,
        Stall = 9,
        Union = 11,
        NPC = 13,
        Academy = 16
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

    sealed class ChatMsgHandler : AgentNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public ChatMsgHandler(AgentNetEngine engine) :
           base(engine)
        {
           engine.MsgHandlerManager.SetHandler(this, AgentMsgID.Client.ChatRequest);
           engine.MsgHandlerManager.SetHandler(this, AgentMsgID.Remote.ChatUpdate);
           engine.MsgHandlerManager.SetHandler(this, AgentMsgID.Remote.ChatResponse);
        }

        public override ProxyMsgResult Execute(
            ProxyEndpoint source, AgentSession session, Message msg
            )
        {
            if (msg.ID == AgentMsgID.Client.ChatRequest)
                return HandleChatRequest(session, msg);

            if (msg.ID == AgentMsgID.Remote.ChatUpdate)
                return HandleChatUpdate(session, msg);

            if (msg.ID == AgentMsgID.Remote.ChatResponse)
                return HandleChatResponse(session, msg);

            Logger.Debug($"{nameof(ChatMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleChatResponse(AgentSession session, Message msg)
        {
            msg.Read(out byte res);

            if (res != 1)
                return ProxyMsgResult.PassThrough;

            msg.Read(out ChatType chatType);
            msg.Read(out byte chatIndex);

            if (chatType == ChatType.Global || chatType == ChatType.Private || chatType == ChatType.Guild || chatType == ChatType.Union || chatType == ChatType.Union ||
                chatType == ChatType.Party || chatType == ChatType.Academy)
                return ProxyMsgResult.Block;

            if (chatType == ChatType.Private)
            {
                if (session == ChatManager.LastChatItemLinkSession && session.State.ChatItemLinkInfo.HasInfo)
                {
                    return ChatManager.SendPrivateChatMsgWithItemInfo(
                        msg, this.Engine,
                        session.State.ChatItemLinkInfo.ReceiverName,
                        session.State.ChatItemLinkInfo.MessageText,
                        session);
                }
                //else is sending = false
            }



            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleChatUpdate(AgentSession session, Message msg)
        {
      
            msg.Read(out ChatType chatType);

            if (chatType == ChatType.Global)
                return ProxyMsgResult.Block;

            string receiverName = string.Empty;
            string msgText = string.Empty;
            
            if (chatType == ChatType.Private)
            {
                receiverName = msg.ReadStringASCII();
                msgText = msg.ReadStringASCII();
            }
            else
            {
                ChatManager.IsSendingPrivateMsg = false;
            }

            if (chatType == ChatType.Global)
            {
                msg.ReadStringASCII(); //sender
                msgText = msg.ReadStringASCII();
            }

            bool hasRemainRead = msg.RemainRead > 0;

            msg.Seek(msg.RemainRead, System.IO.SeekOrigin.Current);

            if(chatType == ChatType.Local || chatType == ChatType.LocalGameMaster)
            {
                ChatManager.IsSendingPrivateMsg = false;

                if (session == ChatManager.LastChatItemLinkSession && session.State.ChatItemLinkInfo.HasInfo)
                    return ChatManager.SendLocalChatMsgWithItemInfo(msg, this.Engine, session);

                if(ChatManager.LastChatItemLinkSession != null)
                    return ProxyMsgResult.Block;
            }

            if (chatType == ChatType.Global)
            {
                ChatManager.IsSendingPrivateMsg = false;

                if (session == ChatManager.LastChatItemLinkSession && session.State.ChatItemLinkInfo.HasInfo)
                    return ChatManager.SendGlobalChatMsgWithItemInfo(msg, msgText, this.Engine, session);

                if (session == ChatManager.LastGlobalMsgSession)
                    return ChatManager.SendGlobalChatMsg(msg, msgText, this.Engine, session);

                if (ChatManager.LastChatItemLinkSession != null)
                    return ProxyMsgResult.Block;

                if (ChatManager.LastGlobalMsgSession != null)
                    return ProxyMsgResult.Block;
            }


            if (chatType == ChatType.Private)
            {
                if (ChatManager.IsSendingPrivateMsg)
                {
                    ChatManager.IsSendingPrivateMsg = false;
                    return ProxyMsgResult.Block;
                }
            }
            

            if(chatType == ChatType.Party)
            {
                ChatManager.IsSendingPrivateMsg = false;

                if (session == ChatManager.LastChatItemLinkSession && session.State.ChatItemLinkInfo.HasInfo)
                    return ChatManager.SendPartyChatMsgWithItemInfo(msg, this.Engine, session);

                if (ChatManager.LastChatItemLinkSession != null)
                    return ProxyMsgResult.Block;
            }
            
            if(chatType == ChatType.Guild)
            {
                ChatManager.IsSendingPrivateMsg = false;

                if (session == ChatManager.LastChatItemLinkSession && session.State.ChatItemLinkInfo.HasInfo)
                    return ChatManager.SendGuildChatMsgWithItemInfo(msg, this.Engine, session);

                if (ChatManager.LastChatItemLinkSession != null)
                    return ProxyMsgResult.Block;
            }

            if(chatType == ChatType.Union)
            {
                ChatManager.IsSendingPrivateMsg = false;

                if (session == ChatManager.LastChatItemLinkSession && session.State.ChatItemLinkInfo.HasInfo)
                    return ChatManager.SendUnionChatMsgWithItemInfo(msg, this.Engine, session);

                if (ChatManager.LastChatItemLinkSession != null)
                    return ProxyMsgResult.Block;
            }

            return ProxyMsgResult.PassThrough;
        }

        private static void ReadChatItemLinkBasicState(AgentSessionState state, Message msg)
        {
            //state.ChatItemLinkInfo.Reset();

            state.ChatItemLinkInfo.HasInfo = true;


            msg.Read(out int itemCount);

            for (int i = 0; i < itemCount; i++)
            {
                var itemInfo = new AgentItemLinkItemInfo();
                itemInfo.ItemName = msg.ReadStringUnicode();
                itemInfo.SlotIndex = msg.Read<byte>();
                itemInfo.IsAvatar = msg.Read<bool>();
                state.ChatItemLinkInfo.Items.Add(itemInfo);
            }
        }

        private ProxyMsgResult HandleChatRequest(AgentSession session, Message msg)
        {
            session.State.LastNonAfkActionTime = DateTime.Now;
            session.State.UpdateAfkState(false);

            msg.Read(out ChatType type);
            msg.Read(out byte index);

            string receiverName = string.Empty;

            if (type == ChatType.Private)
                receiverName = msg.ReadStringASCII();


            string text = msg.ReadStringASCII();
            string unicodeText = text;

            if(msg.RemainRead > 0)
                unicodeText =  msg.ReadStringUnicode();

            //14.02.2022 - chat commands update
            ChatConfig chatCfg = ConfigManager.Chat;
            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            ChatManager.RemoveForbiddenWords(ref text);
            ChatManager.RemoveForbiddenWords(ref unicodeText);


            
            //Block all chat messages until player enters password to unlock his account.
            if(ConfigManager.Misc.EnableAccountLockSys && session.State.IsAccountLocked)
            {
                try
                {
                    string[] cmdSplit = text.Split(new char[] { ' ' });
                    string cmd = cmdSplit[0].Trim();
                    string val = cmdSplit[1].Trim();

          
                    if (cmd == ".setpw")
                    {
                        if (AccountLockManager.TrySetSecondaryPassword(session, val))
                        {
                            FilterClientMsgBuilder.SendTopMsg(
                                session, ConfigManager.MessageStrings.AccountSecondaryPassIsNowSet, AutoTopMsgType.Warning
                                );
                        }
                        else
                        {
                            FilterClientMsgBuilder.SendTopMsg(
                                session, ConfigManager.MessageStrings.CanNotChangeSecondaryPassWhileAccountLocked, AutoTopMsgType.Warning
                                );
                        }

                        return ProxyMsgResult.Block;
                    }

                    if (cmd == ".pw")
                    {
                        //using ASCII text for password.    
                        bool isValid = AccountLockManager.CheckIsPasswordValid(session, val);
                        if (!isValid)
                        {
                            FilterClientMsgBuilder.SendTopMsg(
                                session, ConfigManager.MessageStrings.InvalidSecondaryPassEntered, AutoTopMsgType.Warning
                                );

                            session.State.IsAccountLocked = true;
                            return ProxyMsgResult.Block;
                        }

                        session.State.IsAccountLocked = false;

                        FilterClientMsgBuilder.SendTopMsg(
                            session, ConfigManager.MessageStrings.AccountUnlockSuccess, AutoTopMsgType.Warning
                            );

                        return ProxyMsgResult.Block;
                    }
                } 
                catch
                { 
                    //Don't care (could be parsing chat 'command' exception..)
                }

                FilterClientMsgBuilder.SendTopMsg(session, ConfigManager.MessageStrings.YourAccountLocked, AutoTopMsgType.Warning);
                return ProxyMsgResult.Block;
            }

            if (ConfigManager.Misc.EnableAccountLockSys)
            {
                try
                {
                    string[] cmdSplit = text.Split(new char[] { ' ' });
                    string cmd = cmdSplit[0].Trim();
                    string val = cmdSplit[1].Trim();


                    if (cmd == ".setpw")
                    {
                        if (AccountLockManager.TrySetSecondaryPassword(session, val))
                        {
                            FilterClientMsgBuilder.SendTopMsg(
                                session, ConfigManager.MessageStrings.AccountSecondaryPassIsNowSet, AutoTopMsgType.Warning
                                );
                        }
                        else
                        {
                            FilterClientMsgBuilder.SendTopMsg(
                                session, ConfigManager.MessageStrings.CanNotChangeSecondaryPassWhileAccountLocked, AutoTopMsgType.Warning
                                );
                        }

                        return ProxyMsgResult.Block;
                    }
                }
                catch
                {
                    //Don't care (could be parsing chat 'command' exception..)
                }
            }

            //Little security check so user does not write his pw visible to everyone.
            if (text.StartsWith(".pw") || text.StartsWith(".setpw"))
                return ProxyMsgResult.Block;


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


            if (chatCfg.EnableChatCommands)
            {
                if (text.StartsWith("/") && (type == ChatType.Local || type == ChatType.LocalGameMaster))
                {
                    if (SecurityManager.IsSqlInjectionString(text))
                    {
                        Logger.Warn("Player using chat cmd with sql escape characters... CharID = {0}, CharName = {1}, IP = {2}.",
                            session.State.DBID, session.State.CharName, session.RemoteAddress
                            );

                        FilterClientMsgBuilder.SendTopMsg(session, msgCfg.ExploitAbuserNotification, AutoTopMsgType.Quest);
                        return ProxyMsgResult.Block;
                    }

                    DbManager.FilterDB.OnChatCommandExec(session.State.DBID, text);
                    //return ProxyMsgResult.Block;
                }

                //TODO: Move this to sooperate method.
                if (chatCfg.EnableBanmCommand)
                {
                    if (text.StartsWith("/mute"))
                    {
                        try
                        {
                            string[] chunks = text.Split(new char[] { ' ' });
                            string targetCharname = chunks[1];

                            (bool hasReqItem, int reqItemCount) = DbManager.FilterDB.FindItemInInventory(
                                session.State.DBID, chatCfg.BanmItemCodeNameReq
                            );

                            if (!hasReqItem)
                            {
                                var noItemResp = FilterClientMsgBuilder.BuildTopMsg(
                                    msgCfg.ChatCmdBanmYouDontHaveRequiredItemInInventory, AutoTopMsgType.Quest
                                    );

                                Engine.SendMessage(ProxyEndpoint.Client, session, noItemResp);
                                return ProxyMsgResult.Block;
                            }

                            bool isOnline = ServiceManager.TryGetAgentSessionByCharname(
                                out AgentSession targetSession, targetCharname
                                );

                            if (!isOnline)
                            {
                                var targetOfflineResp = FilterClientMsgBuilder.BuildTopMsg(
                                  msgCfg.ChatCmdBanmTheTargetPlayerIsOffline, AutoTopMsgType.Quest
                                  );

                                Engine.SendMessage(ProxyEndpoint.Client, session, targetOfflineResp);
                                return ProxyMsgResult.Block;
                            }

                            //There is really no need to check the target charname for 
                            //sql injection, because the isOnline check.
                            //Any charname which succeeded is OK.

                            //All good, now we can ban the target haha :) 
                            DbManager.FilterDB.ChatCmdBanmExecute(
                                session.State.DBID, targetSession.State.DBID, targetSession.State.Hwid,
                                chatCfg.BanmDurationMinutes, chatCfg.BanmItemCodeNameReq
                            );

                            //After the ChatCmdBanmExecuteAsync(), the HWID chat block restriction will apply, just 
                            //need to reload info.
                            //Update chat block for all sessions with this hwid.
                            List<AgentSession> sameHwidSessions = ServiceManager.GetAgentSessionsByHwid(
                                targetSession.State.Hwid
                                );

                            foreach (var sess in sameHwidSessions)
                                ChatManager.UpdateChatBlockInfo(sess);

                            /*
                             * This notifies the executor character, but meh.. we have msg to all server players so 
                             * this one is kinda useless, yet ill keep it if u will decide to *not* notify server.
                            var successResp = FilterClientMsgBuilder.BuildTopMsg(
                                  msgCfg.ChatCmdBanmThePlayersChatWasBannedSuccessfuly, AutoTopMsgType.Quest
                                  );

                            this.Engine.SendMessage(ProxyEndpoint.Client, session, successResp);
                            */


                            //Notify others haha :)
                            string notifyServerMsgText = msgCfg.ChatCmdBanmPlayerChatBlockedNotify
                                .Replace("{targetCharName}", targetSession.State.CharName)
                                .Replace("{minutes}", chatCfg.BanmDurationMinutes.ToString()
                                );

                            var notifyServerMsg = FilterClientMsgBuilder.BuildTopMsg(notifyServerMsgText, AutoTopMsgType.Quest);
                            ServiceManager.BroadcastToAllSpawnedAgentClients(notifyServerMsg);

                            return ProxyMsgResult.Block;
                        }
                        catch (Exception ex)
                        {
                            var formatErrorMsg = FilterClientMsgBuilder.BuildTopMsg(
                                  msgCfg.ChatCmdBanmInvalidCommandFormat, AutoTopMsgType.Quest
                                  );

                            Engine.SendMessage(ProxyEndpoint.Client, session, formatErrorMsg);
                            return ProxyMsgResult.Block;
                        }
                    }
                }
            }

           

            if (msg.RemainRead > 0)
            {
                ChatItemLinkConfig cfg = ConfigManager.ChatItemLinking;
                MessageStringsConfig msgStrCfg = ConfigManager.MessageStrings;

                CharMiscInfoDbRecord charMiscInfo =
                       DbManager.FilterDB.GetCharMiscInfo(session.State.DBID);

                if (type == ChatType.Private && cfg.PrivateOnlyWithPremium)
                {
                    if (!charMiscInfo.HasPremium)
                    {
                        Message resp = FilterClientMsgBuilder.BuildTopMsg(msgStrCfg.YouNeedActivePremToLinkItemInThisChat, AutoTopMsgType.Warning);
                        session.SendMessage(ProxyEndpoint.Client, resp);
                        return ProxyMsgResult.Block;
                    }
                }

                if (type == ChatType.Local && cfg.LocalOnlyWithPremium)
                {
                    if (!charMiscInfo.HasPremium)
                    {
                        Message resp = FilterClientMsgBuilder.BuildTopMsg(msgStrCfg.YouNeedActivePremToLinkItemInThisChat, AutoTopMsgType.Warning);
                        session.SendMessage(ProxyEndpoint.Client, resp);
                        return ProxyMsgResult.Block;
                    }
                }

                if (type == ChatType.Party && cfg.PartyOnlyWithPremium)
                {
                    if (!charMiscInfo.HasPremium)
                    {
                        Message resp = FilterClientMsgBuilder.BuildTopMsg(msgStrCfg.YouNeedActivePremToLinkItemInThisChat, AutoTopMsgType.Warning);
                        session.SendMessage(ProxyEndpoint.Client, resp);
                        return ProxyMsgResult.Block;
                    }
                }

                if (type == ChatType.Guild && cfg.GuildOnlyWithPremium)
                {
                    if (!charMiscInfo.HasPremium)
                    {
                        Message resp = FilterClientMsgBuilder.BuildTopMsg(msgStrCfg.YouNeedActivePremToLinkItemInThisChat, AutoTopMsgType.Warning);
                        session.SendMessage(ProxyEndpoint.Client, resp);
                        return ProxyMsgResult.Block;
                    }
                }

                if (type == ChatType.Union && cfg.UnionOnlyWithPremium)
                {
                    if (!charMiscInfo.HasPremium)
                    {
                        Message resp = FilterClientMsgBuilder.BuildTopMsg(msgStrCfg.YouNeedActivePremToLinkItemInThisChat, AutoTopMsgType.Warning);
                        session.SendMessage(ProxyEndpoint.Client, resp);
                        return ProxyMsgResult.Block;
                    }
                }

                ReadChatItemLinkBasicState(session.State, msg);
            }

            FilterClientMsgBuilder.SendChatMsgNew(session, msg, type, index, receiverName, unicodeText, asciiText : text);

            return ProxyMsgResult.Block;
        }
    }
}
