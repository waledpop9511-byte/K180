using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.Linq;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.Data.Config.Database;
using Phoenix.Data.Config.Download;
using Phoenix.Data.Config.EventBot;
using Phoenix.Data.Config.Gateway;
using Phoenix.Data.Config.GUI;
using Phoenix.Data.Config.Master;
using Phoenix.Data.Config.Protection;
using Phoenix.Persistence;

namespace Phoenix.FilterApp.Managers
{
    class ConfigManager
    {
        private const string ConfigDir = "Configs";
        private const string PersistenceConfigFileName = "persistence.json";
        private const string HwidLimitsConfigFileName = "hwid_limits.json";
        private const string ProtectionConfigFileName = "protection.json";
        private const string CaptchaConfigFileName = "captcha.json";
        private const string CooldownsConfigFileName = "cooldowns.json";
        private const string ChatConfigFileName = "chat.json";
        private const string TeleportRestrictionsConfigFileName = "teleport_restrictions.json";
        private const string RegionRestrictionsConfigFileName = "region_restrictions.json";
        private const string BasicLimitsConfigFileName = "basic_limits.json";
        private const string MessageStringsConfigFileName = "message_strings.json";
        private const string GuiDependentConfigFileName = "gui_dependent.json";
        private const string SilkPerHourConfigFileName = "silk_per_hour.json";
        private const string AutoChatMsgConfigFileName = "auto_chat_msg.json";
        private const string DebugConfigFileName = "debug.json";
        private const string ExtToolsConfigFileName = "ext_tools.json";
        private const string AlchemyDungeonConfigFileName = "ev_alchemy_dungeon.json";
        private const string LuckyPartyConfigFileName = "ev_lucky_party.json";
        private const string PartyRestrictionsConfigFileName = "party_restrictions.json";
        private const string PremiumRestrictionsConfigFileName = "timed_item_use_restrictions.json";
        private const string MiscConfigFileName = "misc_config.json";
        private const string GuiDynamicRankingsConfigFileName = "gui_dynamic_rankings.json";
        private const string SurvivalDesertConfigFileName = "ev_survival_desert.json";
        private const string DownwhangCaveConfigFileName = "ev_dw_cave.json";
        private const string SurvivalPalaceConfigFileName = "ev_survival_palace.json";
        private const string SurvivalArenaScoreConfigFileName = "ev_survival_arena_score.json";

        private const string ChatItemLinkConfigFileName = "chat_item_linking.json";
        private const string DevModeConfigFileName = "dev_mode.json";

        private const string DownloadProxyConfigFileName = "download_proxies.json";
        private const string GatewayProxyConfigFileName = "gateway_proxies.json";
        private const string AgentProxyConfigFileName = "agent_proxies.json";

        private const string MasterClientNetConfigFileName = "master_client_net.json";
        private const string MasterClientConfigFileName = "master_client.json";

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();
        public static PersistenceConfig Persistence;
        public static HwidLimitsConfig Hwid;
        public static ProtectionConfig Protection;
        public static CaptchaConfig Captcha;
        public static CooldownConfig Cooldowns;
        public static ChatConfig Chat;
        public static TeleportRestrictionsConfig TeleportRestrictions;
        public static RegionRestrictionConfig RegionRestrictions;
        public static BasicLimitConfig BasicLimits;
        public static MessageStringsConfig MessageStrings;
        public static GuiDependentConfig GuiDependent;
        public static SilkPerHourConfig SilkPerHour;
        public static AutoChatMsgConfig AutoChatMsg;
        public static DebugConfig Debug;
        public static ExtToolsConfig ExtTools;
        public static AlchemyDungeonConfig AlchemyDungeon;
        public static EvLuckyPartyConfig EvLuckyParty;
        public static TimedItemUseRestrictionsConfig TimedItemUse;
        public static MiscConfig Misc;
        public static GuiDynamicRankingsConfig GuiDynamicRankings;
        public static SurvivalDesertConfig SurvivalDesert;
        public static ChatItemLinkConfig ChatItemLinking;
        public static DwCaveConfig DwCave;
        public static SurvivalPalaceConfig SurvivalPalace;
        public static SurvivalArenaScoreConfig SurvivalArenaScore;
        public static DevModeConfig DevMode;

        public static ClientNetConfig MasterClientNetConfig;
        public static MasterClientConfig MasterClientConfig;

        public static Dictionary<int, DownloadProxyConfig> DownloadProxyConfigs;
        public static Dictionary<int, GatewayProxyConfig> GatewayProxyConfigs;
        public static Dictionary<int, AgentProxyConfig> AgentProxyConfigs;
        public static List<DownloadProxyConfig> DownloadProxyConfigsList;
        public static List<GatewayProxyConfig> GatewayProxyConfigsList;
        public static List<AgentProxyConfig> AgentProxyConfigsList;

        static ConfigManager()
        {
            //Server-shared.
            Persistence = new PersistenceConfig();
            Hwid = new HwidLimitsConfig();
            Protection = new ProtectionConfig();
            Captcha = new CaptchaConfig();
            Cooldowns = new CooldownConfig();
            Chat = new ChatConfig();
            TeleportRestrictions = new TeleportRestrictionsConfig();
            RegionRestrictions = new RegionRestrictionConfig();
            BasicLimits = new BasicLimitConfig();
            MessageStrings = new MessageStringsConfig();
            GuiDependent = new GuiDependentConfig();
            SilkPerHour = new SilkPerHourConfig();
            AutoChatMsg = new AutoChatMsgConfig();
            Debug = new DebugConfig();
            ExtTools = new ExtToolsConfig();
            AlchemyDungeon = new AlchemyDungeonConfig();
            EvLuckyParty = new EvLuckyPartyConfig();
            TimedItemUse = new TimedItemUseRestrictionsConfig();
            Misc = new MiscConfig();
            GuiDynamicRankings = new GuiDynamicRankingsConfig();
            SurvivalDesert = new SurvivalDesertConfig();
            ChatItemLinking = new ChatItemLinkConfig();
            DwCave = new DwCaveConfig();
            SurvivalPalace = new SurvivalPalaceConfig();
            SurvivalArenaScore = new SurvivalArenaScoreConfig();
            DevMode = new DevModeConfig();

            //Master client
            MasterClientNetConfig = new ClientNetConfig();
            MasterClientConfig = new MasterClientConfig();

            DownloadProxyConfigs = new Dictionary<int, DownloadProxyConfig>();
            GatewayProxyConfigs = new Dictionary<int, GatewayProxyConfig>();
            AgentProxyConfigs = new Dictionary<int, AgentProxyConfig>();
            DownloadProxyConfigsList = new List<DownloadProxyConfig>();
            GatewayProxyConfigsList = new List<GatewayProxyConfig>();
            AgentProxyConfigsList = new List<AgentProxyConfig>();
        }

        public static DownloadProxyConfig GetDownloadProxyConfig(int refServerID) => DownloadProxyConfigs[refServerID];
        public static GatewayProxyConfig GetGatewayProxyConfig(int refServerID) => GatewayProxyConfigs[refServerID];
        public static AgentProxyConfig GetAgentProxyConfig(int refServerID) => AgentProxyConfigs[refServerID];

        public static void CreateConfigDir()
        {
            if (!Directory.Exists(ConfigDir))
            {
                Logger.Info($"[{ConfigDir}] - Config dir not found, creating.");

                try
                {
                    Directory.CreateDirectory(ConfigDir);
                }
                catch (Exception ex)
                {
                    Logger.Error(ex, $"[{ConfigDir}] - Failed to create directory.");
                }

                Logger.Info($"[{ConfigDir}] - Config dir created.");

            }
        }

        public static bool LoadGameConfigs()
        {
            var watch = new Stopwatch();
            watch.Start();

            Logger.Info("Loading config files.");

            if (!LoadGameConfigsEx())
            {
                Logger.Fatal("Failed to load config.");
                return false;
            }

            Logger.Info($"Config files loaded in [{watch.ElapsedMilliseconds:N0}] ms.");

            return true;
        }

        //Must be loaded before all other configs to establish sql conns.
        public static bool LoadPersistenceConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, PersistenceConfigFileName);

            PersistenceConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new PersistenceConfig();
                config.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            Persistence = config;
            return true;
        }

        private static bool LoadGameConfigsEx()
        {
            if (!LoadPersistenceConfig())
                return false;

            if (!LoadHwidConfig())
                return false;

            if (!LoadProtectionConfig())
                return false;

            if (!LoadCaptchaConfig())
                return false;

            if (!LoadCooldownConfig())
                return false;

            if (!LoadChatConfig())
                return false;

            if (!LoadTeleportRestrictionsConfig())
                return false;

            if (!LoadRegionRestrictionsConfig())
                return false;

            if (!LoadBasicLimitsConfig())
                return false;

            if (!LoadMessageStringsConfig())
                return false;

            if (!LoadGuiDependentConfig())
                return false;

            if (!LoadSilkPerHourConfig())
                return false;

            if (!LoadAutoChatMsgConfig())
                return false;

            if (!LoadDownloadProxyConfig())
                return false;

            if (!LoadGatewayProxyConfig())
                return false;

            if (!LoadAgentProxyConfig())
                return false;

            if (!LoadDebugConfig())
                return false;

            if (!LoadExtToolsConfig())
                return false;

            if (!LoadAlchemyDungeonConfig())
                return false;

            if (!LoadLuckyPartyConfig())
                return false;

            if (!LoadTimedItemUseConfig())
                return false;

            if (!LoadMiscConfig())
                return false;

            if (!LoadGuiDynamicRankingsConfig())
                return false;

            if (!LoadSurvivalDesertConfig())
                return false;

            if (!LoadChatItemLinkingConfig())
                return false;

            if (!LoadDwCaveConfig())
                return false;

            if (!LoadSurvivalPalaceConfig())
                return false;

            if (!LoadSurvivalArenaScoreConfig())
                return false;

            if (!LoadDevModeConfig())
                return false;

            if (!LoadMasterClientNetConfig())
                return false;

            if (!LoadMasterClientConfig())
                return false;

            return true;
        }


        public static bool ReloadConfigs()
        {
            if (!LoadHwidConfig())
                return false;

            if (!LoadProtectionConfig())
                return false;

            if (!LoadCaptchaConfig())
                return false;

            if (!LoadCooldownConfig())
                return false;

            if (!LoadChatConfig())
                return false;

            if (!LoadTeleportRestrictionsConfig())
                return false;

            if (!LoadRegionRestrictionsConfig())
                return false;

            if (!LoadBasicLimitsConfig())
                return false;

            if (!LoadMessageStringsConfig())
                return false;

            if (!LoadGuiDependentConfig())
                return false;

            if (!LoadDebugConfig())
                return false;

            if (!LoadExtToolsConfig())
                return false;

            if (!LoadTimedItemUseConfig())
                return false;

            if (!LoadMiscConfig())
                return false;

            if (!LoadChatItemLinkingConfig())
                return false;

            if (!LoadDevModeConfig())
                return false;

            return true;
        }
 


        private static bool LoadProtectionConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, ProtectionConfigFileName);

            ProtectionConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new ProtectionConfig();
                config.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            Protection = config;
            return true;
        }



        private static bool LoadHwidConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, HwidLimitsConfigFileName);

            HwidLimitsConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new HwidLimitsConfig();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            Hwid = config;
            return true;
        }

        private static bool LoadCaptchaConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, CaptchaConfigFileName);

            CaptchaConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new CaptchaConfig();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            Captcha = config;
            return true;
        }


        private static bool LoadCooldownConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, CooldownsConfigFileName);

            CooldownConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new CooldownConfig();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            Cooldowns = config;
            return true;
        }

        private static bool LoadChatConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, ChatConfigFileName);

            ChatConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new ChatConfig();
                config.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            Chat = config;
            return true;
        }

        private static bool LoadTeleportRestrictionsConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, TeleportRestrictionsConfigFileName);

            TeleportRestrictionsConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                /*
                config = new TeleportRestrictionsConfig();
                config.TeleportUsageConditions.Add(
                    new TeleportRestrictionDef(2, TeleportRestrictionType.AllowOnlyOnJob | TeleportRestrictionType.HwidLimit, 1));
                */

                config = new TeleportRestrictionsConfig();
                config.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            TeleportRestrictions = config;
            return true;
        }

        private static bool LoadRegionRestrictionsConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, RegionRestrictionsConfigFileName);

            RegionRestrictionConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new RegionRestrictionConfig();

                //Passed by ref.
                if (!LoadRegionRestrictionDefaultsFromDB(config))
                {
                    Logger.Error("Failed to load additional region restriction data from DB.");
                    return false;
                }

                Logger.Info("DB-dependent region restriction data loaded.");

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            RegionRestrictions = config;
            return true;
        }

        private static bool LoadBasicLimitsConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, BasicLimitsConfigFileName);

            BasicLimitConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new BasicLimitConfig();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            BasicLimits = config;
            return true;
        }

        private static bool LoadMessageStringsConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, MessageStringsConfigFileName);

            MessageStringsConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new MessageStringsConfig();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            MessageStrings = config;
            return true;
        }

        private static bool LoadGuiDependentConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, GuiDependentConfigFileName);

            GuiDependentConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new GuiDependentConfig();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            GuiDependent = config;
            return true;
        }


        private static bool LoadSilkPerHourConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, SilkPerHourConfigFileName);

            SilkPerHourConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new SilkPerHourConfig();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            SilkPerHour = config;
            return true;
        }

        private static bool LoadAutoChatMsgConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, AutoChatMsgConfigFileName);

            AutoChatMsgConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new AutoChatMsgConfig();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            AutoChatMsg = config;
            return true;
        }

        private static bool LoadDebugConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, DebugConfigFileName);

            DebugConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new DebugConfig();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            Debug = config;
            return true;
        }


        private static bool LoadExtToolsConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, ExtToolsConfigFileName);

            ExtToolsConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new ExtToolsConfig();
                config.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            ExtTools = config;
            return true;
        }


        private static bool LoadAlchemyDungeonConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, AlchemyDungeonConfigFileName);

            AlchemyDungeonConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new AlchemyDungeonConfig();
                config.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            AlchemyDungeon = config;
            return true;
        }

        private static bool LoadLuckyPartyConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, LuckyPartyConfigFileName);

            EvLuckyPartyConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new EvLuckyPartyConfig();
                config.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            EvLuckyParty = config;
            return true;
        }

        private static bool LoadTimedItemUseConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, PremiumRestrictionsConfigFileName);

            TimedItemUseRestrictionsConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new TimedItemUseRestrictionsConfig();
                config.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            TimedItemUse = config;
            return true;
        }

        private static bool LoadMiscConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, MiscConfigFileName);

            MiscConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new MiscConfig();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            Misc = config;
            return true;
        }

        private static bool LoadGuiDynamicRankingsConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, GuiDynamicRankingsConfigFileName);

            GuiDynamicRankingsConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new GuiDynamicRankingsConfig();
                config.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            GuiDynamicRankings = config;
            return true;
        }

        private static bool LoadSurvivalDesertConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, SurvivalDesertConfigFileName);

            SurvivalDesertConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new SurvivalDesertConfig();
                config.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            SurvivalDesert = config;
            return true;
        }

        private static bool LoadSurvivalPalaceConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, SurvivalPalaceConfigFileName);

            SurvivalPalaceConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new SurvivalPalaceConfig();
                config.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            SurvivalPalace = config;
            return true;
        }


        private static bool LoadSurvivalArenaScoreConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, SurvivalArenaScoreConfigFileName);

            SurvivalArenaScoreConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new SurvivalArenaScoreConfig();
                config.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            SurvivalArenaScore = config;
            return true;
        }


        private static bool LoadChatItemLinkingConfig()
        {
            string path = string.Format("{0}{1}{2}",
               ConfigDir, Path.DirectorySeparatorChar, ChatItemLinkConfigFileName);

            ChatItemLinkConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new ChatItemLinkConfig();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            ChatItemLinking = config;
            return true;
        }

        private static bool LoadDwCaveConfig()
        {
            string path = string.Format("{0}{1}{2}",
              ConfigDir, Path.DirectorySeparatorChar, DownwhangCaveConfigFileName);

            DwCaveConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new DwCaveConfig();
                config.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            DwCave = config;
            return true;
        }


        private static bool LoadDevModeConfig()
        {
            string path = string.Format("{0}{1}{2}",
              ConfigDir, Path.DirectorySeparatorChar, DevModeConfigFileName);

            DevModeConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new DevModeConfig();
                config.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            DevMode = config;

            config.PerShardConfig.ForEach(
                cfg => ServiceManager.ShardDevModeStates[cfg.ShardID] = cfg.EnableOnStartup
                );

            return true;
        }

        private static bool LoadMasterClientNetConfig()
        {
            string path = string.Format("{0}{1}{2}",
              ConfigDir, Path.DirectorySeparatorChar, MasterClientNetConfigFileName);

            ClientNetConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new ClientNetConfig();
                
                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            MasterClientNetConfig = config;

            return true;
        }

        private static bool LoadMasterClientConfig()
        {
            string path = string.Format("{0}{1}{2}",
              ConfigDir, Path.DirectorySeparatorChar, MasterClientConfigFileName);

            MasterClientConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new MasterClientConfig();
                
                if (!JsonSerializationHelper.TrySerializeToFile(in config, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out config, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            MasterClientConfig = config;

            return true;
        }


        private static bool LoadDownloadProxyConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, DownloadProxyConfigFileName);

            DownloadProxyConfig cfg = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                cfg = new DownloadProxyConfig();
                cfg.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in cfg, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }
            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out cfg, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            DownloadProxyConfigs[cfg.RefServerID] = cfg;
            DownloadProxyConfigsList.Add(cfg);
            return true;
        }

        private static bool LoadGatewayProxyConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, GatewayProxyConfigFileName);

            GatewayProxyConfig cfg = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                cfg = new GatewayProxyConfig();
                cfg.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in cfg, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }

            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out cfg, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            GatewayProxyConfigs[cfg.RefServerID] = cfg;
            GatewayProxyConfigsList.Add(cfg);
            return true;
        }

        private static bool LoadAgentProxyConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, AgentProxyConfigFileName);

            AgentProxyConfigSet cfg = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                cfg = new AgentProxyConfigSet();
                cfg.LoadDefaults();

                if (!JsonSerializationHelper.TrySerializeToFile(in cfg, path))
                {
                    Logger.Error($"[{path}] failed to write defaults.");
                    return false;
                }

                Logger.Info($"[{path}] defaults writen.");
            }

            else
            {
                if (!JsonSerializationHelper.TryDeserializeFromFile(out cfg, path))
                {
                    Logger.Error($"[{path}] failed to load config.");
                    return false;
                }

                Logger.Info($"[{path}] config loaded.");
            }

            foreach (AgentProxyConfig item in cfg.Agents)
            {
                AgentProxyConfigs[item.RefServerID] = item;
                AgentProxyConfigsList.Add(item);
            }

            return true;
        }



        private static bool LoadRegionRestrictionDefaultsFromDB(RegionRestrictionConfig cfg)
        {
            //no restrictions for town job drops, event world afk, fortress trace by default.
            List<RegionRestrictionDef> defaultRegionRestrictions =
                DbManager.FilterDB.TryLoadDefaultRegionRestrictionDefinitions(true, true, true);
               

            defaultRegionRestrictions.ForEach(
                restriction => cfg.RegionRestrictions.Add(restriction)
                );

            return true;
        }

        /*
        private static bool LoadTeleportRestrictionDefaultsFromDB(TeleportRestrictionsConfig cfg)
        {
            Dictionary<int, RegionType> map = RefDataManager.GetTeleportIdTargetMap();
            IEnumerable<KeyValuePair<int, RegionType>> fortTeleports = 
                map.Where(kvp => kvp.Value == RegionType.Fortress);

            foreach (var kvp in fortTeleports)
            {
                cfg.TeleportUsageConditions.Add(
                    new TeleportRestrictionDef(kvp.Key, TeleportRestrictionType.HwidLimit, ))
            }
        }*/
    }
}
