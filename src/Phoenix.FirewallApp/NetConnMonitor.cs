using System;
using System.Collections.Generic;
using System.Linq;
using System.Net;
using System.Net.NetworkInformation;
using System.Text;
using System.Threading.Tasks;
using NLog;
using Phoenix.Network;

namespace Phoenix.FirewallApp
{
    internal class NetConnMonitor
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private Task _workerTask;

        public void Initialize()
        {
            using var cts = new CancellationTokenSource();
            _workerTask = Task.Factory.StartNew(() => WorkerTaskAsync(), cts.Token, TaskCreationOptions.LongRunning, TaskScheduler.Default);
        }

        private async void WorkerTaskAsync()
        {
            const int AdhocTopCount = 15;

            while(true)
            {
                try
                {
                    Console.Clear();

                    NetworkInterface[] interfaces = NetworkInterface.GetAllNetworkInterfaces();
                    IPGlobalProperties ipGlobalProps = IPGlobalProperties.GetIPGlobalProperties();

                    var allConns = ipGlobalProps.GetActiveTcpConnections();

                    Dictionary<string, int> map = allConns.
                        DistinctBy(conn => (conn.RemoteEndPoint as IPEndPoint).Address.ToString())
                        .ToDictionary
                        (
                        conn => (conn.RemoteEndPoint as IPEndPoint).Address.ToString(),
                        conn => allConns.Count(inner => inner.RemoteEndPoint.Address.ToString() == conn.RemoteEndPoint.Address.ToString())
                        )
                        .OrderByDescending(kvp => kvp.Value)
                        .Take(AdhocTopCount)
                        .ToDictionary(kvp => kvp.Key, kvp => kvp.Value);


                    foreach (var kvp in map)
                    {
                        Logger.Info("{0}\t -> {1}", kvp.Key, kvp.Value);
                    }

                }
                catch (Exception ex)
                {

                }
                await Task.Delay(500).ConfigureAwait(false);
            }
        }
    }
}
