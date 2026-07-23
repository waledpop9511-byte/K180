using System.Collections.Generic;
using Newtonsoft.Json;

namespace Phoenix.Data.Config.Protection
{
    [JsonObject(MemberSerialization.OptIn)]
    public class ProtectionConfig
    {
        #region Default download msg whitelist

        private static readonly List<ProtectionOpcodeDef> DefaultDownloadOpcodeWhitelist =
            new()
        {
            //================================================================================================
            new ProtectionOpcodeDef("GLOBAL_IDENTIFICATION", 0x2001),
            new ProtectionOpcodeDef("CLIENT_GLOBAL_PING", 0x2002),
            new ProtectionOpcodeDef("CLIENT_GLOBAL_HANDSHAKE_ACCEPT", 0x9000),

            //================================================================================================
            new ProtectionOpcodeDef("CLIENT_DOWNLOAD_FILE_REQUEST", 0x6004)

             //================================================================================================
        };

        #endregion

        #region Default gateway msg whitelist

        private static readonly List<ProtectionOpcodeDef> DefaultGatewayOpcodeWhitelist =
            new()
        {
            //================================================================================================
            new ProtectionOpcodeDef("GLOBAL_IDENTIFICATION", 0x2001),
            new ProtectionOpcodeDef("CLIENT_GLOBAL_PING", 0x2002),
            new ProtectionOpcodeDef("CLIENT_GLOBAL_HANDSHAKE_ACCEPT", 0x9000),

            //================================================================================================
            new ProtectionOpcodeDef("CLIENT_GATEWAY_PATCH_REQUEST", 0x6100),
            new ProtectionOpcodeDef("CLIENT_GATEWAY_SHARD_LIST_REQUEST", 0x6101),
            new ProtectionOpcodeDef("CLIENT_GATEWAY_LOGIN_REQUEST", 0x6102),
            new ProtectionOpcodeDef("CLIENT_GATEWAY_NOTICE_REQUEST", 0x6104),
            new ProtectionOpcodeDef("CLIENT_GATEWAY_SHARD_LIST_PING_REQUEST", 0x6106),
            new ProtectionOpcodeDef("CLIENT_GATEWAY_LOGIN_IBUV_ANSWER", 0x6323)

            //================================================================================================
        };


        #endregion

        #region Default agent msg whitelist

        private static readonly List<ProtectionOpcodeDef> DefaultAgentOpcodeWhitelist =
            new()
        {
            //================================================================================================
            new ProtectionOpcodeDef("GLOBAL_IDENTIFICATION", 0x2001),
            new ProtectionOpcodeDef("CLIENT_GLOBAL_PING", 0x2002),
            new ProtectionOpcodeDef("CLIENT_GLOBAL_HANDSHAKE_ACCEPT", 0x9000),

            //================================================================================================
            new ProtectionOpcodeDef("AGENT_AUTH", 0x6103),
            new ProtectionOpcodeDef("AGENT_GAME_READY", 0x3012),
            new ProtectionOpcodeDef("AGENT_GAME_INVITE", 0x3080),
            new ProtectionOpcodeDef("AGENT_OPERATOR_COMMAND", 0x7010), //What is this doing @ client ?
            new ProtectionOpcodeDef("AGENT_OBJECT_INTERACTION_START", 0x7045),
            new ProtectionOpcodeDef("AGENT_OBJECT_INTERACTION_END", 0x704B),
            new ProtectionOpcodeDef("AGENT_OBJECT_ACTION_REQUEST", 0x7074),
            new ProtectionOpcodeDef("AGENT_XTRAP_CHALLENGE", 0x2113),

            //================================================================================================
            //Config
            new ProtectionOpcodeDef("AGENT_CONFIG_UPDATE", 0x7158),

            //================================================================================================
            //Character selection.
            new ProtectionOpcodeDef("AGENT_CHARACTER_SELECTION_ACTION", 0x7007),
            new ProtectionOpcodeDef("AGENT_CHARACTER_SELECT_RENAME", 0x7450),
            new ProtectionOpcodeDef("AGENT_CHARACTER_SELECTION_JOIN", 0x7001),

            //================================================================================================
            //Inventory.
            new ProtectionOpcodeDef("AGENT_INVENTORY_ITEM_USE", 0xB04C),     //s->c?
            new ProtectionOpcodeDef("AGENT_INVENTORY_ITEM_REPAIR", 0xB03E),  //s->c???
            new ProtectionOpcodeDef("AGENT_INVENTORY_OPERATION", 0x7034),
            new ProtectionOpcodeDef("AGENT_INVENTORY_OPERATION", 0xB034), //s->c??
            new ProtectionOpcodeDef("AGENT_INVENTORY_ITEM_USE", 0x704C),
            new ProtectionOpcodeDef("AGENT_INVENTORY_ITEM_REPAIR", 0x703E),
            new ProtectionOpcodeDef("AGENT_INVENTORY_STORAGE_OPEN", 0x703C),

            //================================================================================================
            //Chat.
            new ProtectionOpcodeDef("AGENT_CHAT", 0x7025),

            //================================================================================================
            //FlagWorld & BA.
            new ProtectionOpcodeDef("AGENT_BARENA_REQUEST", 0x74D3),
            new ProtectionOpcodeDef("AGENT_FLAGWAR_REGISTER", 0x74B2),

            //================================================================================================
            //Consignment.
            new ProtectionOpcodeDef("AGENT_CONSIGNMENT_UNREGISTER", 0x7509),
            new ProtectionOpcodeDef("AGENT_CONSIGNMENT_DETAIL", 0x7506),
            new ProtectionOpcodeDef("AGENT_CONSIGNMENT_BUY", 0x750A),
            new ProtectionOpcodeDef("AGENT_CONSIGNMENT_SETTLE", 0x750B),
            new ProtectionOpcodeDef("AGENT_CONSIGNMENT_SEARCH", 0x750C),
            new ProtectionOpcodeDef("AGENT_CONSIGNMENT_CLOSE", 0x7507),
            new ProtectionOpcodeDef("AGENT_CONSIGNMENT_REGISTER", 0x7508),
            new ProtectionOpcodeDef("AGENT_CONSIGNMENT_LIST", 0x750E),

            //================================================================================================
            //Guild.
            new ProtectionOpcodeDef("AGENT_GUILD_CREATE", 0x70F0),
            new ProtectionOpcodeDef("AGENT_GUILD_DISBAND", 0x70F1),
            new ProtectionOpcodeDef("AGENT_GUILD_LEAVE", 0x70F2),
            new ProtectionOpcodeDef("AGENT_GUILD_UPDATE_NICKNAME", 0x7256),
            new ProtectionOpcodeDef("AGENT_GUILD_UPDATE_SIEGEAUTH", 0x70FF),
            new ProtectionOpcodeDef("AGENT_GUILD_DONATE", 0x7258),
            new ProtectionOpcodeDef("AGENT_GUILD_INVITE", 0x70F3),
            new ProtectionOpcodeDef("AGENT_GUILD_DONATE_OBSOLETE", 0x70F6),
            new ProtectionOpcodeDef("AGENT_GUILD_PROMOTE", 0x70FA),
            new ProtectionOpcodeDef("AGENT_GUILD_TRANSFER", 0x7103),
            new ProtectionOpcodeDef("AGENT_GUILD_UPDATE_PERMISSION", 0x7104),
            new ProtectionOpcodeDef("AGENT_GUILD_ELECTION_START", 0x7105),
            new ProtectionOpcodeDef("AGENT_GUILD_ELECTION_PARTICIPATE", 0x7106),
            new ProtectionOpcodeDef("AGENT_GUILD_ELECTION_VOTE", 0x7107),
            new ProtectionOpcodeDef("AGENT_GUILD_UNION_INVITE", 0x70FB),
            new ProtectionOpcodeDef("AGENT_GUILD_UNION_LEAVE", 0x70FC),
            new ProtectionOpcodeDef("AGENT_GUILD_UNION_KICK", 0x70FD),
            new ProtectionOpcodeDef("AGENT_GUILD_WAR_START", 0x7110),
            new ProtectionOpcodeDef("AGENT_GUILD_WAR_END", 0x7112),
            new ProtectionOpcodeDef("AGENT_GUILD_WAR_REWARD", 0x7114),
            new ProtectionOpcodeDef("AGENT_GUILD_GP_HISTORY", 0x7501),
            new ProtectionOpcodeDef("AGENT_GUILD_MERCENARY_TERMINATE", 0x725A),
            new ProtectionOpcodeDef("AGENT_GUILD_STORAGE_OPEN", 0x7250),
            new ProtectionOpcodeDef("AGENT_GUILD_STORAGE_CLOSE", 0x7251),
            new ProtectionOpcodeDef("AGENT_GUILD_STORAGE_LIST", 0x7252),
            new ProtectionOpcodeDef("AGENT_GUILD_MERCENARY_ATTR", 0x7259),
            new ProtectionOpcodeDef("AGENT_GUILD_KICK", 0x70F4),
            new ProtectionOpcodeDef("AGENT_GUILD_UPDATE_NOTICE", 0x70F9),

            //================================================================================================
            //Party
            new ProtectionOpcodeDef("AGENT_PARTY_CREATE", 0x7060),
            new ProtectionOpcodeDef("AGENT_PARTY_INVITE", 0x7062),
            new ProtectionOpcodeDef("AGENT_PARTY_LEAVE", 0x7061),
            new ProtectionOpcodeDef("AGENT_PARTY_KICK", 0x7063),
            new ProtectionOpcodeDef("AGENT_PARTY_MATCHING_DELETE", 0x706B),
            new ProtectionOpcodeDef("AGENT_PARTY_MATCHING_LIST", 0x706C),
            new ProtectionOpcodeDef("AGENT_PARTY_MATCHING_JOIN", 0x706D),
            new ProtectionOpcodeDef("AGENT_PARTY_MATCHING_PLAYER_JOIN", 0x306E),
            new ProtectionOpcodeDef("AGENT_PARTY_MATCHING_FORM", 0x7069),
            new ProtectionOpcodeDef("AGENT_PARTY_MATCHING_CHANGE", 0x706A),

            //================================================================================================
            //Exchange.
            new ProtectionOpcodeDef("AGENT_EXCHANGE_START", 0x7081),
            new ProtectionOpcodeDef("AGENT_EXCHANGE_CONFIRM", 0x7082),
            new ProtectionOpcodeDef("AGENT_EXCHANGE_APPROVE", 0x7083),
            new ProtectionOpcodeDef("AGENT_EXCHANGE_CANCEL", 0x7084),
            new ProtectionOpcodeDef("AGENT_EXCHANGE_CONFIRM", 0xB082),   //s->c??

            //================================================================================================
            //Movement & teleports.
            new ProtectionOpcodeDef("AGENT_MOVEMENT_REQUEST", 0x7021),
            new ProtectionOpcodeDef("AGENT_TELEPORT_USE", 0x705A),
            new ProtectionOpcodeDef("AGENT_TELEPORT_DESIGNATE", 0x7059),
            new ProtectionOpcodeDef("AGENT_TELEPORT_CANCEL", 0x705B),

            //================================================================================================
            //Job
            new ProtectionOpcodeDef("AGENT_JOB_JOIN", 0x70E1),
            new ProtectionOpcodeDef("AGENT_JOB_LEAVE", 0x70E2),
            new ProtectionOpcodeDef("AGENT_JOB_RANKING", 0x70E4),
            new ProtectionOpcodeDef("AGENT_JOB_OUTCOME", 0x70E5),
            new ProtectionOpcodeDef("AGENT_JOB_PREV_INFO", 0x70E6),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0xB070),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7046),
            new ProtectionOpcodeDef("AGENT_JOB_EXPORT_DETAIL", 0x74D4),
            new ProtectionOpcodeDef("AGENT_JOB_ALIAS", 0x70E3),

            //================================================================================================
            //Stall.
            new ProtectionOpcodeDef("AGENT_STALL_CREATE", 0x70B1),
            new ProtectionOpcodeDef("AGENT_STALL_DESTROY", 0x70B2),
            new ProtectionOpcodeDef("AGENT_STALL_TALK", 0x70B3),
            new ProtectionOpcodeDef("AGENT_STALL_LEAVE", 0x70B5),
            new ProtectionOpcodeDef("AGENT_STALL_BUY", 0x70B4),
            new ProtectionOpcodeDef("AGENT_STALL_UPDATE", 0x70BA),

            //================================================================================================
            //COS.
            new ProtectionOpcodeDef("AGENT_COS_TERMINATE", 0x70C6),
            new ProtectionOpcodeDef("AGENT_COS_UNSUMMON", 0x7116),
            new ProtectionOpcodeDef("AGENT_COS_UPDATE_SETTINGS", 0x7420),
            new ProtectionOpcodeDef("AGENT_COS_UPDATE_RIDSTATE", 0x70CB),
            new ProtectionOpcodeDef("AGENT_COS_NAME", 0x7117),

            //================================================================================================
            //Community.
            new ProtectionOpcodeDef("AGENT_COMMUNITY_FRIEND_DELETE", 0x7304),
            new ProtectionOpcodeDef("AGENT_COMMUNITY_FRIEND_RESPONSE", 0x3303),
            new ProtectionOpcodeDef("AGENT_COMMUNITY_MEMO_LIST", 0x730B),
            new ProtectionOpcodeDef("AGENT_COMMUNITY_MEMO_OPEN", 0x7308),
            new ProtectionOpcodeDef("AGENT_COMMUNITY_MEMO_DELETE", 0x730A),
            new ProtectionOpcodeDef("AGENT_COMMUNITY_MEMO_SEND", 0x7309),
            new ProtectionOpcodeDef("AGENT_COMMUNITY_FRIEND_ADD", 0x7302),
            new ProtectionOpcodeDef("AGENT_COMMUNITY_BLOCK", 0x730D),
            new ProtectionOpcodeDef("AGENT_COMMUNITY_MEMO_SEND_GROUP", 0x730C),

            //================================================================================================
            //Alchemy.
            new ProtectionOpcodeDef("AGENT_ALCHEMY_DISMANTLE", 0x7157),
            new ProtectionOpcodeDef("AGENT_ALCHEMY_REINFORCE", 0x7150),
            new ProtectionOpcodeDef("AGENT_ALCHEMY_ENCHANT", 0x7151),
            new ProtectionOpcodeDef("AGENT_ALCHEMY_MANUFACTURE", 0x7155),
            new ProtectionOpcodeDef("AGENT_ALCHEMY_SOCKET", 0x716A),

            //================================================================================================
            //Skill.
            new ProtectionOpcodeDef("AGENT_SKILL_WITHDRAW", 0x7202),
            new ProtectionOpcodeDef("AGENT_SKILL_MASTERY_WITHDRAW", 0x7203),
            new ProtectionOpcodeDef("AGENT_SKILL_LEARN", 0x70A1),
            new ProtectionOpcodeDef("AGENT_SKILL_MASTERY_LEARN", 0x70A2),

            //================================================================================================
            //Academy.
            new ProtectionOpcodeDef("AGENT_ACADEMY_CREATE", 0x7470),
            new ProtectionOpcodeDef("AGENT_ACADEMY_DISBAND", 0x7471),
            new ProtectionOpcodeDef("AGENT_ACADEMY_KICK", 0x7473),
            new ProtectionOpcodeDef("AGENT_ACADEMY_LEAVE", 0x7474),
            new ProtectionOpcodeDef("AGENT_ACADEMY_GRADE", 0x7475),
            new ProtectionOpcodeDef("AGENT_ACADEMY_MATCHING_DELETE", 0x747C),
            new ProtectionOpcodeDef("AGENT_ACADEMY_MATCHING_LIST", 0x747D),
            new ProtectionOpcodeDef("AGENT_ACADEMY_MATCHING_JOIN", 0x747E),
            new ProtectionOpcodeDef("AGENT_ACADEMY_MATCHING_RESPONSE", 0x347F),
            new ProtectionOpcodeDef("AGENT_ACADEMY_HONOR_RANK", 0x7478),
            new ProtectionOpcodeDef("AGENT_ACADEMY_MATCHING_REGISTER", 0x747A),
            new ProtectionOpcodeDef("AGENT_ACADEMY_MATCHING_CHANGE", 0x747B),
            new ProtectionOpcodeDef("AGENT_ACADEMY_UPDATE_COMMENT", 0x7477),
            new ProtectionOpcodeDef("AGENT_MAGICOPTION_GRANT", 0x34A9),

            //================================================================================================
            //FGW.
            new ProtectionOpcodeDef("AGENT_FGW_RECALL_LIST", 0x7519),
            new ProtectionOpcodeDef("AGENT_FGW_RECALL_MEMBER", 0x751A),
            new ProtectionOpcodeDef("AGENT_FGW_RECALL_RESPONSE", 0x751C),
            new ProtectionOpcodeDef("AGENT_FGW_EXIT", 0x751D),

            //================================================================================================
            //Logout.
            new ProtectionOpcodeDef("AGENT_LOGOUT", 0x7005),
            new ProtectionOpcodeDef("AGENT_LOGOUT_CANCEL", 0x7006),

            //================================================================================================
            //Quest
            new ProtectionOpcodeDef("AGENT_QUEST_DINGDONG", 0x70D8),
            new ProtectionOpcodeDef("AGENT_QUEST_ABANDON", 0x70D9),
            new ProtectionOpcodeDef("AGENT_QUEST_GATHER_CANCEL", 0x70DB),
            new ProtectionOpcodeDef("AGENT_QUEST_TALK", 0x30D4),
            new ProtectionOpcodeDef("AGENT_QUEST_REWARD_SELECT", 0x7515),

            //================================================================================================
            //Silk.
            new ProtectionOpcodeDef("AGENT_SILK_GACHA_EXCHANGE", 0x7119),
            new ProtectionOpcodeDef("AGENT_SILK_GACHA_PLAY", 0x7118),
            new ProtectionOpcodeDef("AGENT_SILK_HISTORY", 0x711A),

            //================================================================================================
            //Guide.
            new ProtectionOpcodeDef("AGENT_GUIDE", 0x70EA),

            //================================================================================================
            //Fortress.
            new ProtectionOpcodeDef("AGENT_SIEGE_ACTION", 0x705E),
            new ProtectionOpcodeDef("AGENT_SIEGE_RETURN", 0x705D),

            //================================================================================================
            //TAP.
            new ProtectionOpcodeDef("AGENT_TAP_INFO", 0x74DF),
            new ProtectionOpcodeDef("AGENT_TAP_UPDATE", 0x74E0),

            //================================================================================================
            //FRPVP.
            new ProtectionOpcodeDef("AGENT_FRPVP_UPDATE", 0x7516),

            //================================================================================================
            //Trade?.
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x70C5),

            //================================================================================================
            //Unknown... for now.
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x30C4),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7483),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x34BF),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7051),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7050),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7402),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x703F),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7168),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x3091),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x3053),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x70C0),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7031),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x70A7),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x704F),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x70C7),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7113),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x715F),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7160),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7161),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7462),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7463),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7121),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7472),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x34B6),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x3019),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7024),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7023),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x3014),
            new ProtectionOpcodeDef("AGENT_UNKNOWN", 0x7476),

            //20.11.2021
            new ProtectionOpcodeDef("AGENT_CLIENT_CONFIRM_SPAWN", 0x34C5)

            //================================================================================================
        };

        #endregion

        [JsonProperty(PropertyName = "Allow only whitelisted opcodes")]
        public bool AllowOnlyWhitelistedOpcodes { get; private set; }

        [JsonProperty(PropertyName = "Enable max connections override system")]
        public bool EnableMaxConnsPerIpOverrideSys { get; private set; }

        [JsonProperty(PropertyName = "Max connections per IP")]
        public int MaxConnsPerIP { get; private set; }

        [JsonProperty(PropertyName = "Download packet whitelist")]
        public List<ProtectionOpcodeDef> DownloadProxyPacketWhitelist { get; private set; }

        [JsonProperty(PropertyName = "Gateway packet whitelist")]
        public List<ProtectionOpcodeDef> GatewayProxyPacketWhitelist { get; private set; }

        [JsonProperty(PropertyName = "Agent packet whitelist")]
        public List<ProtectionOpcodeDef> AgentProxyPacketWhitelist { get; private set; }

  

        public ProtectionConfig()
        {
            AllowOnlyWhitelistedOpcodes = false;
            MaxConnsPerIP = 10;
            EnableMaxConnsPerIpOverrideSys = false;
            DownloadProxyPacketWhitelist = new List<ProtectionOpcodeDef>();
            GatewayProxyPacketWhitelist = new List<ProtectionOpcodeDef>();
            AgentProxyPacketWhitelist = new List<ProtectionOpcodeDef>();
        }


        public void LoadDefaults()
        {
            AllowOnlyWhitelistedOpcodes = true;
            EnableMaxConnsPerIpOverrideSys = false;
            MaxConnsPerIP = 10;
            DownloadProxyPacketWhitelist = DefaultDownloadOpcodeWhitelist;
            GatewayProxyPacketWhitelist = DefaultGatewayOpcodeWhitelist;
            AgentProxyPacketWhitelist = DefaultAgentOpcodeWhitelist;
        }
    }
}
