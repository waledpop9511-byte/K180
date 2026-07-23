using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.FilterApp
{
    /// <summary>
    /// Game client related msgs.
    /// </summary>
    public static class FilterClientMsgID
    {
        //#define MSGID_CLIENT_TO_FILTER			0x5009
        //#define MSGID_FILTER_OR_GS_TO_CLIENT	    0x5010
        public static class Client
        {
            /// <summary>
            /// <para>CLIENT -> SERVER 0x5009</para>
            /// Client library -> filter req.
            /// </summary>
            public static readonly MessageID FilterClientReq =
                new(0x5009);
        }

        public static class Remote
        {
            /// <summary>
            /// <para>SERVER -> CLIENT 0x5010</para>
            /// Response / normal msg sent to client lib by the filter.
            /// </summary>
            public static readonly MessageID FilterClientResp =
                new(0x5010); //
        }
    }

    /// <summary>
    /// Gameserver addon related msgs.
    /// </summary>
    public static class FilterGsMsgID
    {
        public static readonly string FilterApiKey = "FILTER API SECRET KEY";

        public static class Client
        {
            /// <summary>
            /// <para>FILTER -> GS 0x5012</para>
            /// Filter packet that goes to gameservers.
            /// </summary>
            public static readonly MessageID FilterGsReq =
                new(0x5012);
        }

        public static class Remote
        {
            /// <summary>
            /// <para>SERVER (GS) -> FILTER 0x7777</para>
            /// Gameserver response for filter packet.
            /// </summary>
            public static readonly MessageID FilterGsResp =
                new(0x7777);
        }
    }


    public enum FilterClientReqMsgType : int
    {
        /// <summary>
        /// Request all the initial information filter has to offer once 
        /// player enters game. For example, info about last uniques killed.
        /// </summary>
        FirstSpawnInfo = 0,

        /// <summary>
        /// Request last unique kill information (when re-opening unique list form
        /// or pressing the refresh button etc).
        /// </summary>
        LastUniqueKillInfo = 1,

        /// <summary>
        /// Request for the available title list (for current player).
        /// </summary>
        AvailableTitleList = 2,

        /// <summary>
        /// Player requests to change his current title.
        /// </summary>
        ChangeTitle = 3,

        /// <summary>
        /// Player requests the initial list of titles titles that are already assigned.
        /// </summary>
        PlayerAssignedTitleList = 4,

        /// <summary>
        /// Player requests the unique rank info.
        /// </summary>
        UniqueRank = 5,

        /// <summary>
        /// Player requests the job rank info.
        /// </summary>
        JobRank = 6,

        /// <summary>
        /// Player requests his own rank info.
        /// </summary>
        OwnRankInfo = 7,

        /// <summary>
        /// Player requests to change his own grant name.
        /// </summary>
        ChangeGrantName = 8,

        /// <summary>
        /// Player requests pin creation.
        /// </summary>
        PinCreate = 9,

        /// <summary>
        /// Client sends hardware identity.
        /// </summary>
        HwidInfo = 10,

        /// <summary>
        /// Client sends item info for chat item linking.
        /// </summary>
        ChatItemInfo = 11,

        /// <summary>
        /// Clients sends dynamic ranking info request.
        /// </summary>
        DynamicRankingInfo = 12,

        /// <summary>
        /// Client sends own dynamic ranking info request.
        /// </summary>
        DynamicRankingOwnInfo = 13,

        /// <summary>
        /// Client sends item chest item list request.
        /// </summary>
        ItemChestItemList = 14,

        /// <summary>
        /// Client sends request to take item from his item chest.
        /// </summary>
        ItemChestTakeItem = 15,

        GuiEventScheduleGetInfo = 16,

        UpdateStallName = 17,
        UpdateStallMessage = 18,

        //Unused
        StallCreateReq = 19, 

        //25.03.2023
        PinChangeReq = 20,
        PinEnterReq = 21,

        AccountLockBtnClick = 22,

        AccountLockDisable = 23
    }

    public enum FilterClientAckMsgType : int
    {
        /// <summary>
        /// Filter sends all the initial information once player spawns for the first time.
        /// </summary>
        FirstSpawnInfo = 0,

        /// <summary>
        /// Filter sends info about last uniques killed.
        /// </summary>
        LastUniqueKillInfo = 1,

        /// <summary>
        /// Filter sends player a list of titles he can use.
        /// </summary>
        AvailableTitleList = 2,

        /// <summary>
        /// Filter sends result of changing title.
        /// </summary>
        ChangeTitle = 3,

        /// <summary>
        /// Filter sends a list of titles which other players have assigned.
        /// </summary>
        BroadcastPlayerAssignedTitleList = 4,

        /// <summary>
        /// Filter sends broadcast msg for the title change by any player on the server.
        /// </summary>
        BroadcastPlayerTitleChange = 5,

        /// <summary>
        /// Filter sends unique rank info.
        /// </summary>
        UniqueRank = 6,

        /// <summary>
        /// Filter sends the job rank info.
        /// </summary>
        JobRank = 7,

        /// <summary>
        /// Filter sends players own ranking info.
        /// </summary>
        OwnRankInfo = 8,

        /// <summary>
        /// Filter sends fortress guild kill rank info.
        /// </summary>
        FortressKillRank = 9,

        /// <summary>
        /// Filter sends fortress kill rank form visibility change.
        /// </summary>
        FortressKillRankFormVisibility = 10,

        /// <summary>
        /// Filter sends info about last unique kill (dps).
        /// </summary>
        UniqueDamageInfo = 11,

        /// <summary>
        /// Filter sends notification that unique damage form needs to be hidden.
        /// </summary>
        HideUniqueDamageForm = 12,

        /// <summary>
        /// Filter sends pin creation result.
        /// </summary>
        PinCreate = 13,

        /// <summary>
        /// Filter sends client command to show the pin creation form.
        /// </summary>
        ShowPinCreateForm = 14,

        /// <summary>
        /// Filter sends client hwid info request.
        /// </summary>
        RequestHwidInfo = 15,

        /// <summary>
        /// Filter sends message that appears on top (like gm notice or quest notice).
        /// </summary>
        ShowTopMessage = 16,

        /// <summary>
        /// Filter sends message that appears on right bottom corner.
        /// </summary>
        ShowSysMessage = 17,

        /// <summary>
        /// Filter sends chat item link info.
        /// </summary>
        ChatItemLinkInfo = 18,

        /// <summary>
        /// Filter sends client req to forcibly reset chat item link info
        /// </summary>
        ChatItemLinkResetState = 19,

        /// <summary>
        /// Filter sends client hide cloth region ids.
        /// </summary>
        HideClothRegionIDs = 20,

        /// <summary>
        /// Filter sends dynamic ranking info (new).
        /// </summary>
        DynamicRankingInfo = 21,

        /// <summary>
        /// Filter sends dynamic ranking info (player own rank).
        /// </summary>
        DynamicRankingOwnInfo = 22,

        /// <summary>
        /// Filter sends item chest item list.
        /// </summary>
        ItemChestItemList = 23,

        /// <summary>
        /// Filter sends item chest item take result.
        /// </summary>
        ItemChestTakeItem = 24,

        /// <summary>
        /// Filter sends char icon ref mapping info (only once, check IsFirstSpawn).
        /// </summary>
        CharIconRefMappings = 25,

        /// <summary>
        /// Filter sends char - char icon mappings.
        /// </summary>
        CharIconCharMappings = 26,

        /// <summary>
        /// Filter sends a list of charname / color assignments.
        /// </summary>
        CharNameColors = 27,

        /// <summary>
        /// Filter sends req to show msg on bottom (like chat block cooldown)
        /// </summary>
        ShowBottomMsg = 28,

        /// <summary>
        /// Filter sends req to make bottom msg visible or hidden
        /// </summary>
        SetBottomMsgVisible = 29,

        /// <summary>
        /// Filter sends req to show bottom msg (cooldown, with seconds).
        /// </summary>
        ShowBottomCooldownMsg = 30,

        /// <summary>
        /// Filter sends list of regions where minimap & worldmap must be unaccessable.
        /// </summary>
        HideMapRegionIDs = 31,

        /// <summary>
        /// Filter seconds request to change player cloth (like setoptimizecloth).
        /// </summary>
        SetCloth = 32,

        /// <summary>
        /// Filter sends event schedule data to client.
        /// </summary>
        GuiEventSchedule = 33,

        /// <summary>
        /// Filter sends a list of players being AFK to client.
        /// </summary>
        AfkPlayerList = 34,

        /// <summary>
        /// Filter seconds a update msg for AFK players list (add / remove).
        /// </summary>
        AfkPlayerListUpdate = 35,

        ChatInfoNew = 37,

        HidePlayerInfoRegionList = 38,

        UpdateStallName = 39,
        UpdateStallMsg = 40,
        PinnedTopMsg = 42,

        //20.03.2023
        StallInfoList = 43,
        StallInfoUpdate = 44,

        PartyMatchInfoList = 45,
        PartyMatchInfoUpdate = 46,

        PinChangeResponse = 47,
        PinEnterResponse = 48,

        PinLockState = 49,

        ItemAskBeforeUseList = 50,

        ShowEventTimer = 51
    }

    public enum FilterGsReqMsgType : int
    {
        CurrentRegion = 0,
        SessionInfo = 1,
        TeleportToTown = 2
    }

    public enum FilterGsAckMsgType : int
    {
        CurrentRegion = 0,
        UniqueDamageInfo = 1,
        ReportPlayerKill = 2,
        RelayMsg = 3,
        TopNoticeMsg = 4,
        TopWarningMsg = 5,
        TopQuestMsg = 6,
        RightMsg = 7
    }

}
