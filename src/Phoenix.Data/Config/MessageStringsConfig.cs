using Newtonsoft.Json;

namespace Phoenix.Data.Config
{
    [JsonObject(MemberSerialization.OptIn)]
    public class MessageStringsConfig
    {
        [JsonProperty(PropertyName = "Welcome notice ({charname}])")]
        public string WelcomeNotice { get; private set; }

        [JsonProperty(PropertyName = "Job HWID limit reached")]
        public string JobHwidLimitReached { get; private set; }

        [JsonProperty(PropertyName = "Max item plus reached")]
        public string MaxItemPlusReached { get; private set; }

        [JsonProperty(PropertyName = "Level too low to enter battle arena")]
        public string BattleArenaLevelTooLow { get; private set; }

        [JsonProperty(PropertyName = "Level too low to enter flag world")]
        public string FlagWorldLevelTooLow { get; private set; }

        [JsonProperty(PropertyName = "Battle arena HWID limit reached")]
        public string BattleArenaHwidLimitReached { get; private set; }

        [JsonProperty(PropertyName = "Cos cannot be terminated at this time")]
        public string CosCannotBeTerminated { get; private set; }

        [JsonProperty(PropertyName = "Action not allowed")]
        public string ActionNotAllowed { get; private set; }

        [JsonProperty(PropertyName = "Flag world HWID limit reached")]
        public string FlagWorldHwidLimitReached { get; private set; }

        [JsonProperty(PropertyName = "Guild max members limit reached")]
        public string GuildMaxMembersLimitReached { get; private set; }

        [JsonProperty(PropertyName = "Union max members limit reached")]
        public string UnionMaxMembersLimitReached { get; private set; }

        [JsonProperty(PropertyName = "Item usage restriction applies")]
        public string ItemUsageRestrictionApplies { get; private set; }

        [JsonProperty(PropertyName = "Exploit abuser notification")]
        public string ExploitAbuserNotification { get; private set; }

        [JsonProperty(PropertyName = "AFK restriction")]
        public string AfkRestriction { get; private set; }

        [JsonProperty(PropertyName = "Teleport HWID limit reached")]
        public string TeleportHwidLimitReached { get; private set; }

        [JsonProperty(PropertyName = "Teleport allowed only on job")]
        public string TeleportAllowedOnlyOnJob { get; private set; }

        [JsonProperty(PropertyName = "Cannot use this teleport at this time")]
        public string TeleportCannotUseAtThisTime { get; private set; }

        [JsonProperty(PropertyName = "Fortress hwid limit reached.")]
        public string FortressHwidLimitReached { get; private set; }

        [JsonProperty(PropertyName = "HWID validation failed")]
        public string HwidValidationFailed { get; private set; }

        [JsonProperty(PropertyName = "HWID limit reached")]
        public string HwidLimitReached { get; private set; }

        [JsonProperty(PropertyName = "Normal chat blocked")]
        public string NormalChatBlocked { get; private set; }

        [JsonProperty(PropertyName = "Global chat blocked")]
        public string GlobalChatBlocked { get; private set; }

        [JsonProperty(PropertyName = "Cannot mount fellow pet on job")]
        public string CannotMountFellowPetOnJob { get; private set; }

        [JsonProperty(PropertyName = "Hwid blocked")]
        public string HwidBlocked { get; private set; }

        [JsonProperty(PropertyName = "Roc HWID limit reached")]
        public string RocHwidLimitReached { get; private set; }

        [JsonProperty(PropertyName = "You have gained your hourly silk reward")]
        public string YouHaveGainedYourHourlySilkReward { get; private set; }

        [JsonProperty(PropertyName = "This buff can not be cancelled")]
        public string ThisBuffCanNotBeCancelled { get; private set; }

        [JsonProperty(PropertyName = "Jobbing is not allowed while using external tools")]
        public string JobbingNotAllowedWhileUsingExtTools { get; private set; }

        [JsonProperty(PropertyName = "External tools are not allowed in the current region")]
        public string ExtToolsNotAllowedInCurRegion { get; private set; }

        [JsonProperty(PropertyName = "Lucky party event has started")]
        public string LuckyPartyEventStarted { get; private set; }

        [JsonProperty(PropertyName = "Lucky party event has ended (with winner)")]
        public string LuckyPartyEventEndedWithWinner { get; private set; }

        [JsonProperty(PropertyName = "Lucky party event has ended (no winner)")]
        public string LuckyPartyEventEndedWithNoWinner { get; private set; }

        [JsonProperty(PropertyName = "You are using this teleport too fast")]
        public string YouAreUsingThisTeleportTooFast { get; private set; }

        [JsonProperty(PropertyName = "Job HWID limit reached in this region.")]
        public string JobHwidLimitReachedInThisRegion { get; private set; }

        [JsonProperty(PropertyName = "You need a active premium subscription to link item in this chat type")]
        public string YouNeedActivePremToLinkItemInThisChat { get; private set; }

        [JsonProperty(PropertyName = "This place is currently closed")]
        public string ThisPlaceIsCurrentlyClosed { get; private set; }

        [JsonProperty(PropertyName = "Job suit is required in this place")]
        public string JobSuitRequiredInThisPlace { get; private set; }

        [JsonProperty(PropertyName = "Daily event join count limit reached")]
        public string DailyEventJoinCountLimitReached { get; private set; }

        [JsonProperty(PropertyName = "Banm chat command - You don't have required item in your inventory")]
        public string ChatCmdBanmYouDontHaveRequiredItemInInventory { get; private set; }

        [JsonProperty(PropertyName = "Banm chat command - The target player is offline")]
        public string ChatCmdBanmTheTargetPlayerIsOffline { get; private set; }

        [JsonProperty(PropertyName = "Banm chat command - The players chat was banned successfuly")]
        public string ChatCmdBanmThePlayersChatWasBannedSuccessfuly { get; private set; }

        [JsonProperty(PropertyName = "Banm chat command - Invalid command format")]
        public string ChatCmdBanmInvalidCommandFormat { get; private set; }

        [JsonProperty(PropertyName = "Banm chat command - Someone blocked [{targetCharName}]s chat for {minutes} minutes.")]
        public string ChatCmdBanmPlayerChatBlockedNotify { get; private set; }

        [JsonProperty(PropertyName = "Daily event play time reached.")]
        public string EventPlayTimeLimitReached { get; private set; }

        [JsonProperty(PropertyName = "Your account is locked.")]
        public string YourAccountLocked { get; private set; }

        [JsonProperty(PropertyName = "Your account does not have secondary password set.")]
        public string YourAccountDoesNotHaveSecondaryPassSet { get; private set; }

        [JsonProperty(PropertyName = "Your account is locked - please, enter your secondary password.")]
        public string YourAccountIsLockedEnterSecondaryPass { get; private set; }

        [JsonProperty(PropertyName = "Invalid secondary password entered. Please, try again.")]
        public string InvalidSecondaryPassEntered { get; private set; }

        [JsonProperty(PropertyName = "Account successfully unlocked.")]
        public string AccountUnlockSuccess { get; private set; }

        [JsonProperty(PropertyName = "Account secondary password is now set.")]
        public string AccountSecondaryPassIsNowSet { get; private set; }

        [JsonProperty(PropertyName = "Can not change secondary password while account locked.")]
        public string CanNotChangeSecondaryPassWhileAccountLocked { get; private set; }

        [JsonProperty(PropertyName = "Logged in from recent hwid, account unlocked.")]
        public string LoggedInFromRecentHwidAccountUnlocked { get; private set; }

        public MessageStringsConfig()
        {
            this.WelcomeNotice = "Welcome, {charname}";
            this.JobHwidLimitReached = "Job HWID limit reached.";
            this.MaxItemPlusReached = "The item has the maximum plus value allowed already.";
            this.BattleArenaLevelTooLow = "Your level is too low to enter battle arena event.";
            this.FlagWorldLevelTooLow = "Your level is too low to enter capture the flag event.";
            this.BattleArenaHwidLimitReached = "Battle arena HWID limit reached.";
            this.CosCannotBeTerminated = "You cannot terminate your pet right now.";
            this.ActionNotAllowed = "Can't perform this action at this moment.";
            this.FlagWorldHwidLimitReached = "Flag world HWID limit reached.";
            this.GuildMaxMembersLimitReached = "You cannot invite more players to your guild.";
            this.UnionMaxMembersLimitReached = "You cannot invite more guilds to your union.";
            this.ItemUsageRestrictionApplies = "You cannot use this item right now.";
            this.ExploitAbuserNotification = "This wont work on this server, buddy.";
            this.AfkRestriction = "You have been disconnected because of being AFK for too long.";
            this.TeleportHwidLimitReached = "Your have maximum characters on the teleport target region already.";
            this.TeleportAllowedOnlyOnJob = "This teleport can be used only on job mode.";
            this.TeleportCannotUseAtThisTime = "This teleport is currently closed.";
            this.FortressHwidLimitReached = "Fortress HWID limit reached.";
            this.HwidValidationFailed = "Failed to validate your HWID. You will be disconnected.";
            this.HwidLimitReached = "HWID limit reached, you will be disconnected.";
            this.NormalChatBlocked = "Your chat is currently blocked [{time} minutes remaining].";
            this.GlobalChatBlocked = "Your global chat is currently blocked [{time} minutes remaining].";
            this.CannotMountFellowPetOnJob = "Cannot mount fellow pet while on job mode.";
            this.HwidBlocked = "Your HWID is blocked.";
            this.RocHwidLimitReached = "Roc HWID limit reached.";
            this.YouHaveGainedYourHourlySilkReward = "You have gained your hourly silk reward.";
            this.ThisBuffCanNotBeCancelled = "This buff can not be cancelled.";
            this.JobbingNotAllowedWhileUsingExtTools = "Jobbing is not allowed while using external tools.";
            this.ExtToolsNotAllowedInCurRegion = "External tools are not allowed in the current region.";
            this.LuckyPartyEventStarted = "Lucky party event has started (party matching nr = {party_matching_nr})";
            this.LuckyPartyEventEndedWithWinner = "Lucky party event has ended (winner = {charname}, party matching nr = {party_matching_nr})";
            this.LuckyPartyEventEndedWithNoWinner = "Lucky party event has ended, but there is no winner";
            this.YouAreUsingThisTeleportTooFast = "You are using this teleport too fast.";
            this.JobHwidLimitReachedInThisRegion = "You have reached job HWID limit reached in this region.";
            this.YouNeedActivePremToLinkItemInThisChat = "You need a active premium subscribtion to link item in this chat type.";
            this.ThisPlaceIsCurrentlyClosed = "You are not allowed to enter this place right now.";
            this.JobSuitRequiredInThisPlace = "Job suit is required in this place.";
            this.DailyEventJoinCountLimitReached = "You have reached you daily event join count for this event.";

            this.ChatCmdBanmYouDontHaveRequiredItemInInventory = "You don't own item required to use this command.";
            this.ChatCmdBanmTheTargetPlayerIsOffline = "The target player is offline.";
            this.ChatCmdBanmThePlayersChatWasBannedSuccessfuly = "The players chat has been successfully blocked.";
            this.ChatCmdBanmInvalidCommandFormat = "Invalid command, format, usage: .banm xxx";
            this.ChatCmdBanmPlayerChatBlockedNotify = "Someone blocked [{targetCharName}]s chat for [{minutes}] minutes.";

            this.EventPlayTimeLimitReached = "Daily event play time limit reached.";

            this.YourAccountLocked = "Your account is currently locked.";
            this.YourAccountDoesNotHaveSecondaryPassSet = "You need to set secondary password.";
            this.YourAccountIsLockedEnterSecondaryPass = "Your account is locked, please enter your secondary password.";
            this.InvalidSecondaryPassEntered = "Invalid secondary password entered, try again.";
            this.AccountUnlockSuccess = "Account unlocked, enjoy the game.";
            this.AccountSecondaryPassIsNowSet = "Account secondary password set successfully.";

            this.CanNotChangeSecondaryPassWhileAccountLocked = "Can not update secondary password while the account is locked.";
            this.LoggedInFromRecentHwidAccountUnlocked = "You logged in with recent hwid, account unlocked.";

        } 
    }
}
