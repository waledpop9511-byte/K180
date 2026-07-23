using NLog;
using Phoenix.MasterApp.Managers;

public static class Program
{
    private static readonly Logger Logger = LogManager.GetCurrentClassLogger();
    public static void Main(string[] args)
    {
        System.Text.Encoding.RegisterProvider(System.Text.CodePagesEncodingProvider.Instance);

        Logger.Info("Phoenix MasterServer");


        ConfigManager.CreateConfigDir();
        ConfigManager.LoadConfigs();

        if (!ServiceManager.StartServices())
        {
            ServiceManager.ShutdownServices();
            Logger.Warn("Press any key to exit.");
            Console.ReadKey();
            return;
        }

        Logger.Info("Services started, operating.");
        //TODO: Move this to some more proper place & improve mby
        Task.Factory.StartNew(async() =>
        {
            while(true)
            {
               // ServiceManager.MasterNetEngine.GetPoolMetrics();
                ServiceManager.UpdateConsoleTitle();
                await Task.Delay(100).ConfigureAwait(false);
            }
        });
        Console.ReadLine();
    }

}