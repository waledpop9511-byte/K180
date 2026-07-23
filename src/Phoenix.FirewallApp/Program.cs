using System.Net.NetworkInformation;
using NLog;
using Phoenix.FirewallApp.Config;
using Phoenix.Shared;

namespace Phoenix.FirewallApp
{
    internal class Program
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        static void Main(string[] args)
        {

            for(int i = 0; i < 250; i++)
            {
                FirewallHelper.AddIpBlock("50.50.51." + i);
            }

            Console.ReadLine();

            Logger.Info("Phoenix.FirewallApp 1.0.0");
            Console.Title = "Phoenix.FirewallApp 1.0.0";
            ConfigManager.CreateConfigDir();
            ConfigManager.LoadBasicConfig();

            var appMgr = new AppManager();
            appMgr.Initialize();

            //var connMonitor = new NetConnMonitor();
            //connMonitor.Initialize();

            while (true)
                Console.ReadLine();
        }
    }
}