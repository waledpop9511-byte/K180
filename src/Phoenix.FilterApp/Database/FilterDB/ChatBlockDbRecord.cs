using System;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class ChatBlockDbRecord
    {
        public bool BlockNormal { get; init; }
        public bool BlockGlobal { get; init; }
        public DateTime EndTime { get; init; }

        public ChatBlockDbRecord(bool blockNormal, bool blockGlobal, DateTime endTime)
        {
            BlockNormal = blockNormal;
            BlockGlobal = blockGlobal;
            EndTime = endTime;
        }

        private ChatBlockDbRecord()
        {

        }
    }
}
