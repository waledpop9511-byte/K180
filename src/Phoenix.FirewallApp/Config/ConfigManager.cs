using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config.Database;
using Phoenix.Persistence;

namespace Phoenix.FirewallApp.Config
{
    internal class ConfigManager
    {
        private const string ConfigDir = "FwConfig";
        private const string BasicConfigFileName = "basic_config.json";
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public static FwBasicConfig BasicConfig;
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

        public static bool LoadBasicConfig()
        {
            var watch = new Stopwatch();
            watch.Start();

            Logger.Info("Loading config files.");

            if (!LoadBasicConfigEx())
            {
                Logger.Fatal("Failed to load config.");
                return false;
            }

            Logger.Info($"Config files loaded in [{watch.ElapsedMilliseconds:N0}] ms.");

            return true;
        }

        public static bool LoadBasicConfigEx()
        {
            string path = string.Format("{0}{1}{2}",
                ConfigDir, Path.DirectorySeparatorChar, BasicConfigFileName);

            FwBasicConfig config = null;

            if (!File.Exists(path))
            {
                Logger.Info($"[{path}] not found - creating default.");

                config = new FwBasicConfig();
                //config.LoadDefaults();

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
