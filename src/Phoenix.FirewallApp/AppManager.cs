using System;
using System.Collections.Generic;
using System.Linq;
using System.Net.NetworkInformation;
using System.Text;
using System.Threading.Tasks;
using NLog;
using Phoenix.FirewallApp.Config;
using Phoenix.Network;

namespace Phoenix.FirewallApp
{
    internal class AppManager
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public void Initialize()
        {

            foreach (var port in ConfigManager.BasicConfig.TrapPorts)
            {
                Logger.Info("Bind trap TCP accept port {0}", port);
                var detector = new TcpAcceptDetector(port, true);
                detector.StartAccept();
            }
        }
    }
}
