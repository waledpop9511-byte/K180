using System.Diagnostics;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Master;
using Phoenix.Persistence;

namespace Phoenix.MasterApp.Managers
{
    internal class ConfigManager
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private const string ConfigDir = "Configs";
        private const string NetConfigFileName = "net_config.json";
        private const string BasicConfigFileName = "basic_config.json";


        public static ServerNetConfig NetConfig;
        public static MasterServerBasicConfig BasicConfig;

        static ConfigManager()
        {
            NetConfig = new ServerNetConfig();
            BasicConfig = new MasterServerBasicConfig();
        }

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

        public static bool LoadConfigs()
        {
            var watch = new Stopwatch();
            watch.Start();

            Logger.Info("Loading config files.");

            if (!LoadConfigsEx())
            {
                Logger.Fatal("Failed to load config.");
                return false;
            }

            Logger.Info($"Config files loaded in [{watch.ElapsedMilliseconds:N0}] ms.");

            return true;
        }

        private static bool LoadConfigsEx()
        {
            if (!LoadNetConfig())
                return false;

            if (!LoadBasicConfig())
                return false;

            return true;
        }

        private static bool LoadNetConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, NetConfigFileName);

            ServerNetConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new ServerNetConfig();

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

            NetConfig = config;
            return true;
        }


        private static bool LoadBasicConfig()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, BasicConfigFileName);

            MasterServerBasicConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new MasterServerBasicConfig();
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

            BasicConfig = config;
            return true;
        }
    }
}
