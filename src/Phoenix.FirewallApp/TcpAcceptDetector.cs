using System.Net;
using System.Net.Sockets;
using Phoenix.Shared;
using Phoenix.Network.Extensions;
using NLog;
using Phoenix.FirewallApp.Config;

namespace Phoenix.FirewallApp
{
    internal class TcpAcceptDetector
    {

        private const string FwRuleName = "#FwTrapApp - TcpAcceptDetector";
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private readonly int _bindPort;
        private readonly bool _blockOnConnected;

        private readonly Socket _listener;

        public TcpAcceptDetector(int bindPort, bool blockOnConnected)
        {
            _bindPort = bindPort;
            _blockOnConnected = blockOnConnected;
            _listener = new Socket(AddressFamily.InterNetwork, SocketType.Stream, ProtocolType.Tcp);
        }

        public bool StartAccept()
        {

            try
            {
                _listener.Bind(new IPEndPoint(IPAddress.Any, _bindPort));
                _listener.Listen(5);

                _listener.BeginAccept(OnAcceptCallback, null);
            }
            catch (Exception ex)
            {
                Logger.Warn("Failed to start listener on port {0}", _bindPort);
                return false;
            }


            //Console.WriteLine("Listener started");
            return true;
        }

        private void OnAcceptCallback(IAsyncResult iar)
        {
            try
            {
                Socket client = _listener.EndAccept(iar);

                string remoteIp = ((IPEndPoint)client.RemoteEndPoint).Address.ToString();
                Logger.Warn("[!!!] Connected client: {0}", remoteIp);

                if (_blockOnConnected)
                {
                   Logger.Warn("Blocking {0} because connected to a trap port {1}", remoteIp, _bindPort);

                    if (ConfigManager.BasicConfig.WhitelistIPs.Contains(remoteIp))
                    {
                        Logger.Warn("This ip ({0}) is whitelisted, do not block", remoteIp);
                    }
                    else
                    {
                        FirewallHelper.AddIpBlock(remoteIp, FwRuleName);
                    }
                }

                client?.CloseNoThrow();
            }
            catch (Exception ex)
            {
                Logger.Warn("Exception occoured on accept callback, ex = {0}", ex);
            }

            _listener.BeginAccept(OnAcceptCallback, null);
        }
    }
}
