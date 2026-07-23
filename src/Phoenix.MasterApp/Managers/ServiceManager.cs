using NLog;
using Phoenix.MasterApp.Services;
using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.MasterApp.Managers
{
    public class ServiceManager
    {
        private const int DefaultKeepAlivePingIntervalMs = 10000;

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public static MasterNetEngine MasterNetEngine { get; private set; }

        public static bool StartServices()
        {
            if (!StartNetEngines())
            {
                Logger.Fatal("Failed to start network engines.");
                return false;
            }

            NetKeepAliveService.Start(DefaultKeepAlivePingIntervalMs);
            Logger.Info("Net keep-alive service started.");
            return true;
        }

        public static void ShutdownServices()
        {
            Logger.Info("All services will now shut down.");

            NetKeepAliveService.Shutdown();

            ServiceManager.MasterNetEngine?.Shutdown();

            ServiceManager.MasterNetEngine = null;
        }

        private static bool StartNetEngines()
        {
            ServiceManager.MasterNetEngine = new MasterNetEngine(ConfigManager.NetConfig, ConfigManager.BasicConfig);

            if (!ServiceManager.MasterNetEngine.Start())
            {
                Logger.Fatal(
                    $"Failed to start master server net engine on [{ConfigManager.NetConfig.BindAddress}:{ConfigManager.NetConfig.BindPort}] !"
                    );

                ServiceManager.MasterNetEngine.Shutdown();
                Console.ReadLine();
                return false;
            }


            Logger.Info($"MasterServer net engine started on [{ConfigManager.NetConfig.BindAddress}:{ConfigManager.NetConfig.BindPort}] !");

            return true;
        }

        /*
        public static int BroadcastMessageToAll(Message msg) => MasterNetEngine.BroadcastMessage(msg);

        public static int BroadcastMessageByClientModuleName(Message msg, string moduleName) => 
            MasterNetEngine.BroadcastMessageByClientModuleName(msg, moduleName);
        */
        public static void UpdateConsoleTitle()
        {
            if (MasterNetEngine == null)
                return;

            Console.Title = String.Format(
                "Phoenix.MasterApp - Master Client Count = [{0}]",
                MasterNetEngine.SessionManager.SessionCount
                );
        }
    }
}
