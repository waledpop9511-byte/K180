using System;
using System.Reflection;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.Data.Config.Protection;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Managers.IngameEvents;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    public enum InventoryActionType : byte
    {
        UpdateSlotsInv = 0,
        UpdateSlotsChest = 1,
        DepositItem = 2,
        WithdrawItem = 3,
        AddExchange = 4,
        DelExchange = 5,
        PickItem = 6,
        DropItem = 7,
        BuyItem = 8,
        SellItem = 9,
        DropGold = 10,
        DepositGold = 11,
        WithdrawGold = 12,
        UpdateExchangeGold = 13,
        AddItemByServer = 14,
        DelItemByServer = 15,
        UpdateSlotsInvCos = 16,
        PickItemCos = 17,
        DropItemCos = 18,
        BuyItemCos = 19,
        SellItemCos = 20,
        DelCosItemByServer = 22,
        BuyCashItem = 14,
        MoveItemPetPc = 26,
        MoveItemPcPet = 27,
        PickItemByOther = 28,
        GuildChestUpdateSlot = 29,
        GuildChestDepositItem = 30,
        GuildChestWithdrawItem = 31,
        GuildChestDepositGold = 32,
        GuildHestWithdrawGold = 33,
        RestoreSoldItemInShop  = 34,
        MoveItemAvatarPC = 35,
        MoveItemPcAvatar = 36,
        MoveItemTradeNow = 38,
        PushItemIntoMagicCube = 39,
        PopItemFromMagicCube = 40,
        DelItemInMagicCube = 41,
        BuyItemWithToken = 43
    }

    public enum EquipmentSlot : byte
    {
        Helm = 0,
        Mail = 1,
        Shoulder = 2,
        Gauntlet = 3,
        Pants = 4,
        Boots = 5,
        Weapon = 6,
        Shield = 7,
        Ammo = 7,
        Extra = 8,
        Earring = 9,
        Necklace = 10,
        LeftRing = 11,
        RightRing = 12
    }

    public enum ReverseScrollOption : byte
    {
        LastRecallPoint = 2,
        DeathPlace = 3,
        MapLocation = 7,
        None = 0xFF
    }



    sealed class ItemMsgHandler : AgentNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public ItemMsgHandler(AgentNetEngine engine) :
           base(engine)
        {
            engine.MsgHandlerManager.SetHandler(
                this,
                AgentMsgID.Client.ItemUseRequest,
                AgentMsgID.Client.ItemActionRequest,
                AgentMsgID.Client.ItemTimedUseRequest);
        }

        public override ProxyMsgResult Execute(
            ProxyEndpoint source, AgentSession session, Message msg
            )
        {
            if (msg.ID == AgentMsgID.Client.ItemUseRequest)
                return HandleItemUseRequest(session, msg);

            if (msg.ID == AgentMsgID.Client.ItemActionRequest)
                return HandleItemActionRequest(session, msg);

            if (msg.ID == AgentMsgID.Client.ItemTimedUseRequest)
                return HandleTimedItemUseRequest(session, msg);

            Logger.Debug($"{nameof(ItemMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleItemActionRequest(AgentSession session, Message msg)
        {
            //NOTE: Currently locking *all* actions.
            if (ConfigManager.Misc.EnableAccountLockSys && session.State.IsAccountLocked)
            {
                FilterClientMsgBuilder.SendTopMsg(
                    session, ConfigManager.MessageStrings.YourAccountLocked, AutoTopMsgType.Warning
                    );


                msg.Read(out InventoryActionType tmpType);

                var resp = new Message(AgentMsgID.Remote.ItemActionResponse);
                resp.Write<byte>(2);
                resp.Write<ushort>(0x0000);

                session.SendMessage(ProxyEndpoint.Client, resp);

                return ProxyMsgResult.Block;
            }

            msg.Read(out InventoryActionType actionType);

            if (actionType != InventoryActionType.UpdateSlotsInv)
                return ProxyMsgResult.PassThrough;

            msg.Read(out byte srcSlot);
            msg.Read(out EquipmentSlot destSlot);
            msg.Read(out ushort quantity);


            if (destSlot != EquipmentSlot.Extra)
                return ProxyMsgResult.PassThrough;

            ItemInfoDbRecord itemInfo = DbManager.FilterDB.GetItemInfo(
                session.State.DBID, srcSlot
            );

            if (!itemInfo.IsJobSuit)
                return ProxyMsgResult.PassThrough;

            //HWID check.
            HwidLimitsConfig hwidLimitCfg = ConfigManager.Hwid;
            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            int countOnJob = SecurityManager.GetTotalPlayersOnJobByHwid(session.State.Hwid);

            if (countOnJob >= hwidLimitCfg.MaxPlayersOnJobPerPC)
            {
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.JobHwidLimitReached);
                return ProxyMsgResult.Block;
            }

            ExtToolsConfig extToolsCfg = ConfigManager.ExtTools;

            if (extToolsCfg.EnableSystem && session.State.IsUsingExternalTool)
            {
                bool isExcludedRegion = extToolsCfg.ExtToolCheckExcludedRegions.Contains(
                      session.State.CurRegionID
                      );

                if (!isExcludedRegion)
                {
                    if (!extToolsCfg.AllowJobbingWithExtTool)
                    {
                        FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.JobbingNotAllowedWhileUsingExtTools);
                        return ProxyMsgResult.Block;
                    }
                }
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

        private ProxyMsgResult HandleItemUseRequest(AgentSession session, Message msg)
        {
            RegionRestrictionConfig regionRestrictionCfg = ConfigManager.RegionRestrictions;

            AlchemyDungeonConfig alchemyDungeonCfg = ConfigManager.AlchemyDungeon;
            SurvivalDesertConfig survivalCfg = ConfigManager.SurvivalDesert;
            //DwCaveConfig dwCaveCfg = ConfigManager.DwCave;
            SurvivalPalaceConfig survivalPalaceCfg = ConfigManager.SurvivalPalace;
            SurvivalArenaScoreConfig survivalArenaScoreCfg = ConfigManager.SurvivalArenaScore;
   

            msg.Read(out byte slotIndex);
            msg.Read(out ushort itemBitMap);

            var itemType = new TypeID(itemBitMap);

            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            #region REVERSE_SCROLL for going back to special regions like survival desert

            //REVERSE_SCROLL, Ensured by DB.
            if (itemType.First == 3 && itemType.Second == 3 && itemType.Third == 3 && itemType.Fourth == 3)
            {
                msg.Read(out ReverseScrollOption option);

                if (option == ReverseScrollOption.LastRecallPoint || option == ReverseScrollOption.DeathPlace)
                {
                    foreach (var evType in IngameEventManager.ManagedEventTypes)
                    {
                        ProxyMsgResult res = IngameEventManager.PerformEventZoneJoinCheck(
                            evType, session, isUsingReverse: true, option
                        );

                        if (res != ProxyMsgResult.PassThrough)
                            return res;
                    }
                }
            }

            #endregion

            #region REPAIR_HAMMER (premium restriction by race etc)

            //REPAIR_HAMMER (not fortress, normal one)
            if (itemType.First == 3 && itemType.Second == 3 && itemType.Third == 13 && itemType.Fourth == 7)
            {
                bool reqPremCh = ConfigManager.Misc.ReqPremToUseRepairHammerCh;
                bool reqPremEu = ConfigManager.Misc.ReqPremToUseRepairHammerEu;

                //No restriction, don't need to do any db query
                if (!reqPremCh && !reqPremEu)
                    return ProxyMsgResult.PassThrough;

                CharMiscInfoDbRecord charMiscInfo =
                     DbManager.FilterDB.GetCharMiscInfo(session.State.DBID);

            
                bool isRaceRestricted = false;

                if (reqPremCh && session.State.IsChinese && !charMiscInfo.HasPremium)
                    isRaceRestricted = true;

                if (reqPremEu && session.State.IsEuropean && !charMiscInfo.HasPremium)
                    isRaceRestricted = true;

                if(isRaceRestricted)
                {
                    Message ackMsg = FilterClientMsgBuilder.BuildTopMsg(
                        msgCfg.ItemUsageRestrictionApplies, AutoTopMsgType.Quest
                        );

                    session.SendMessage(ProxyEndpoint.Client, ackMsg);
                    return ProxyMsgResult.Block;
                }

                return ProxyMsgResult.PassThrough;
            }

            #endregion

            /*
             * ItemInfoDbRecord itemInfo = await DbManager.FilterDB.GetItemInfoAsync(
                       session.State.DBID, slotIndex
                       );
            Logger.Info("Using item id {0} typeid = {1:X}", itemInfo.RefItemID, itemBitMap);
            */
            #region Old item restriction system, filter based, causing lags.

            /*
            //Converts region restricted item def to type id..
            static TypeID ItemDefToTypeID(RegionRestrictedItemDef itemDef) =>
                new TypeID(itemDef.IsCashItem, itemDef.IsBionic, itemDef.TID1, itemDef.TID2, itemDef.TID3, itemDef.TID4);

            var curItemType = new TypeID(itemBitMap);

            RegionRestrictionDef restriction = regionRestrictionCfg.RegionRestrictions.FirstOrDefault(
                def =>
                def.RegionID == session.State.CurRegionID &&
                def.ItemRestrictions.Any(itemDef => ItemDefToTypeID(itemDef) == curItemType) &&
                def.RestrictionType.HasFlag(RegionRestrictionType.DisableItem));
            
          

            //Only query item info if TID is in restricted group..
            if (restriction != default)
            {
                ItemInfoDbRecord record = await DbManager.FilterDB.GetItemInfoAsync(
                    session.State.DBID, slotIndex
                    );

                if (record == null)
                    return ProxyMsgResult.Disconnect;

                if (restriction.ItemRestrictions.Any(item => item.CodeNames.Contains(record.CodeName)))
                {
                    FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ItemUsageRestrictionApplies);
                    return ProxyMsgResult.Block;
                }
            }
            */
            #endregion


            #region 10.07.2021 update - block item after skill

            /*
            BasicLimitConfig limitCfg = ConfigManager.GetBasicLimitsConfig();

            if (limitCfg.EnableSkillChainUsageCooldownSys)
            {
                //This ia chain "cooldown target" skill.
                //Get list records that refer to the skill...
                RefDataManager.TryGetSkillChainRecordsByItemType(
                    itemType, out IEnumerable<SkillChainCooldownDbRecord> recordsWithItemType
                    );

                //Loop through rows with same item TID as the one play it trying to use.
                if (recordsWithItemType.Count() > 0)
                {
                    //Get the item info the player wanted to use, only needs to be done once.
                    ItemInfoDbRecord itemInfo = await DbManager.FilterDB.GetItemInfoAsync(
                       session.State.DBID, slotIndex
                       );

                    foreach (SkillChainCooldownDbRecord record in recordsWithItemType)
                    {
                        SkillChainCooldownDbRecord matchingRecord = recordsWithItemType.FirstOrDefault(
                            record =>
                            record.InitRefSkillID == session.State.LastSkillChainSkillRefID &&
                            record.BlockRefItemID == itemInfo.RefItemID
                            );

                        if (matchingRecord != default)
                        {
                            if (session.State.LastSkillChainInitSkillUsageTimes.TryGetValue(
                                session.State.LastSkillChainSkillRefID, out DateTime time
                                ))
                            {
                                TimeSpan elapsed = (DateTime.Now - time);

                                if (elapsed.TotalMilliseconds <= record.ItemCooldownMs)
                                {
                                    //The item usage needs to be blocked.
                                    return ProxyMsgResult.Block;
                                }

                            }
                        }
                        
                    }
                }
            }
            */

            #endregion


            //===================================================================================

            //This is not a global chat packet.
            //0x29EC = ITEM_EVENT_GLOBAL_CHATTING
            //0x29ED = ITEM_MALL_GLOBAL_CHATTING
            if (itemBitMap != 0x29EC && itemBitMap != 0x29ED)
                return ProxyMsgResult.PassThrough;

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


            //24.08.2022 - Get global ref item id for chat colors etc
            BasicItemInfoDbRecord globalInfo = DbManager.FilterDB.GetBasicItemInfo(
                session.State.DBID, slotIndex, isAvatar: false
            );

            session.State.LastGlobalChatRefItemID = globalInfo.RefItemID;

            string text = msg.ReadStringASCII();
            //text = text.Replace(session.State.GlobalLinkedItemName, "");
            ChatManager.RemoveForbiddenWords(ref text);

            //Replace the original message.
            Message newMsg = new(AgentMsgID.Client.ItemUseRequest, encrypted: true);
            newMsg.Write<byte>(slotIndex);
            newMsg.Write<ushort>(itemBitMap);
            newMsg.WriteStringASCII(text);

            ChatManager.IsSendingPrivateMsg = false;
            ChatManager.LastGlobalMsgSession = session;

            string unicodeText = msg.ReadStringUnicode();

            //TEST: 29.01.2023
            if (msg.RemainRead > 0)
            {
                ChatManager.LastGlobalMsgSession = null;
                ReadChatItemLinkBasicState(session.State, msg);

                FilterClientMsgBuilder.SendChatMsgNew(session, msg, ChatType.Global, 0, string.Empty, unicodeText, asciiText: text);
                ChatManager.LastChatItemLinkSession = session;
            }
            else
            {
                ChatManager.LastGlobalMsgSession = null;
                FilterClientMsgBuilder.SendChatMsgNew(session, msg, ChatType.Global, 0, string.Empty, unicodeText, asciiText : text);
                ChatManager.LastChatItemLinkSession = session;
            }

            Engine.SendMessage(ProxyEndpoint.Remote, session, newMsg);

          

            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleTimedItemUseRequest(AgentSession session, Message msg)
        {
            //Logger.Warn(Environment.NewLine + msg.GetBytes().GetHexDump());
            TimedItemUseRestrictionsConfig timedUseRestrictions = ConfigManager.TimedItemUse;
            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            if (!timedUseRestrictions.Enabled)
                return ProxyMsgResult.PassThrough;

            //4 bytes PremiumItemRefID (seems like the 'source' item)
            //4 bytes PremiumPseudoItemID (like reverse scroll or instant return scroll) (seems like the 'target' item)
            //1 byte optional, type (7 = reverse)
            msg.Read(out int refItemIdFirst);
            msg.Read(out int refItemIdSecond);

            const int nPremReverseScrollRefItemID = 3795;


            //Special restriction for using premim reverse scroll to teleport to special event zones.
            if (refItemIdSecond == nPremReverseScrollRefItemID)
            {
                #region REVERSE_SCROLL for going back to special regions like survival desert

                msg.Read(out ReverseScrollOption option);

                if (option == ReverseScrollOption.LastRecallPoint || option == ReverseScrollOption.DeathPlace)
                {
                    foreach (var evType in IngameEventManager.ManagedEventTypes)
                    {
                        ProxyMsgResult res = IngameEventManager.PerformEventZoneJoinCheck(
                            evType, session, isUsingReverse: true, option
                        );

                        if (res != ProxyMsgResult.PassThrough)
                            return res;
                    }

                }
                #endregion

                //NOTE: Not returning, because we may also have other restrictions on this one :)
            }


            bool isOnJob = session.State.CharDataRecord.IsOnJob;
            bool isInFortress = RefDataManager.GetFortressRegionType(session.State.CurRegionID) != RegionType.None;
            bool isInBa = RefDataManager.IsRegionOfType(RegionType.BattleArena, session.State.CurRegionID);

            if (
                (isOnJob && timedUseRestrictions.DisableOnJobRefItemIDs.Contains(refItemIdFirst)) ||
                (isInFortress && timedUseRestrictions.DisableOnFortressRefItemIDs.Contains(refItemIdFirst)) ||
                (isInBa && timedUseRestrictions.DisableOnBattleArenaRefItemIDs.Contains(refItemIdFirst))
                )
            {
                FilterClientMsgBuilder.SendFilterSystemMsg(session, msgCfg.ItemUsageRestrictionApplies);
                return ProxyMsgResult.Block;
            }

            return ProxyMsgResult.PassThrough;
        }
    }
}
