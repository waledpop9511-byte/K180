using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class CustomAcademyRankDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public string NickName { get; set; }
        public int Points { get; set; }
    }
}