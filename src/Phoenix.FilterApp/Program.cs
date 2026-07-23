using System;
using System.Collections.Generic;
using System.Net.NetworkInformation;
using System.Text;
using System.Threading.Tasks;
using NLog;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Managers;
using Phoenix.Network;
using Phoenix.Shared.Extensions;
using Phoenix.Shared;
using System.Threading;

namespace Phoenix.FilterApp
{
    class Program
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        static void StatusReportWorker()
        {
            while (true)
            {

                var sb = new StringBuilder();
                sb.Append("Phoenix.FilterApp - " + CommandManager.GetGlobalSessionCountString());
                Console.Title = sb.ToString();
                //sb.Append($" | SAEA NetIo Pool Size = {commandManager.GetGlobalNetEventArgsIoPoolSize()}");

                /*
                Console.Clear();
                ServiceManager.GetGatewayProxies().ForEach(
                    gw =>
                    {
                        string poolMetrics = gw.GetEventArgsPoolInfoString();
                        Logger.Info($"[Gateway #{gw.RefServerID} Pool metrics = {poolMetrics}.");
                    });

                ServiceManager.GetDownloadProxies().ForEach(
                   dl =>
                   {
                       string poolMetrics = dl.GetEventArgsPoolInfoString();
                       Logger.Info($"[Download #{dl.RefServerID} Pool metrics = {poolMetrics}.");
                   });

                ServiceManager.GetAgentProxies().ForEach(
                   ag =>
                   {
                       string poolMetrics = ag.GetEventArgsPoolInfoString();
                       Logger.Info($"[Agent #{ag.RefServerID} Pool metrics = {poolMetrics}.");
                   });

                */
                Thread.Sleep(1000);
                // Console.Clear();
            }
        }

        static void Main(string[] args)
        {
            System.Runtime.GCSettings.LatencyMode = System.Runtime.GCLatencyMode.LowLatency;
            //FirewallHelper.AddIpBlock("123.123.123.124");

            System.Text.Encoding.RegisterProvider(System.Text.CodePagesEncodingProvider.Instance);


            Logger.Info("GC Mode = {0} Latency Mode = {1}", System.Runtime.GCSettings.IsServerGC, System.Runtime.GCSettings.LatencyMode);

            /*
            AppDomain.CurrentDomain.FirstChanceException += (sender, eventArgs) =>
            {
                Logger.Warn("First ChanceException - Sender = {0} Exception: {1}", 
                    sender, eventArgs.Exception.ToString()
                    );
            };
            */
            /*
            AppDomain.CurrentDomain.UnhandledException += (sender, eventArgs) =>
            {
                Logger.Warn("UnhandledException - Sender = {0}, Exception: {1}", 
                    sender, eventArgs.ExceptionObject
                    );

            };
            */

            /* for testing global ex handlers..
            int x = 1;
            x--;
            int y = x / 0;
           */

            Logger.Info(StringBuilderExtensions.CommentLine);
            Logger.Info("Phoenix.FilterApp v1.1.8 - Chernobyl, 2023");
            Logger.Info("For command list type /commands and hit enter");
            Logger.Info(StringBuilderExtensions.CommentLine);

            ConfigManager.CreateConfigDir();

            if (!ConfigManager.LoadPersistenceConfig())
            {
                Logger.Fatal("Failed to load persistence config. Press any key to exit.");
                Console.ReadKey();
                Environment.Exit(0);
            }

            if (!DbManager.Initialize())
            {
                Logger.Fatal("Failed to initialize db manager. Press any key to exit.");
                Console.ReadKey();
                Environment.Exit(0);
            }

            if (!DbManager.TryOpenConnections())
            {
                Logger.Fatal("Failed to open db connection(s).");

                ServiceManager.ShutdownServices();
                Logger.Info("All proxy services were shut down. Press any key to exit.");

                Console.ReadKey();
                Environment.Exit(0);
            }


            Logger.Info("Database connectivity confirmed.");

            DbManager.PrepareDbs();
            Logger.Info("Database preparations complete.");

            if (!RefDataManager.TryLoad())
            {
                Logger.Fatal("Failed to load reference data.");

                ServiceManager.ShutdownServices();
                Logger.Info("All proxy services were shut down. Press any key to exit.");

                Console.ReadKey();
                Environment.Exit(0);
            }

            Logger.Info("Reference data loaded.");

            //Now when the SQL connection is established we can load the
            //actual game configs. Some may need to load defaults from the DB,
            //so the sql connection must be opened before this is done.
            if (!ConfigManager.LoadGameConfigs())
            {
                Logger.Fatal("Failed to load configs. Press any key to exit.");
                Console.ReadKey();
                Environment.Exit(0);
            }

            Logger.Info("Configs loaded.");

            /* pool metrics test
            Task.Factory.StartNew(async () => 
            {
                while (true)
                {
                    try
                    {
                        Console.Title = ServiceManager.GetAgentProxies()[0].GetPoolMetrics();
                    }
                    catch(Exception ex)
                    {

                    }
                    await Task.Delay(50);
                }
            });
            */

            if (!ServiceManager.StartServices())
            {
                Logger.Fatal("Failed to start one or multiple services.");

                ServiceManager.ShutdownServices();
                Logger.Info("All proxy services were shut down. Press any key to exit.");

                Console.ReadKey();
                Environment.Exit(0);
            }
            else
            {
                Logger.Info("All proxy services were started.");
            }

            Task.Factory.StartNew(() => StatusReportWorker(), TaskCreationOptions.LongRunning);

            // List<string> texts = DbManager.FilterDB.AutoNoticeGetStringsAsync().GetAwaiter().GetResult();

            NetHelper.TryGetConnInfosByRemoteIP(out List<TcpConnectionInformation> connInfos, "192.168.0.130");


            AppDomain.CurrentDomain.ProcessExit += (s, e) =>
            {
                Logger.Info("AppDomain.CurrentDomain.ProcessExit entered (process shutdown)");
                ServiceManager.ShutdownServices();
            };


            Logger.Info(CommandManager.GetCommandListString());
            CommandManager.RunCommandLoop();
        }
    }
}
