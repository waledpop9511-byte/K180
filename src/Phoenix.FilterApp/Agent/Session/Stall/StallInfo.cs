using System.Collections.Generic;

namespace Phoenix.FilterApp.Agent.Session.Stall
{
    public class StallInfo
    {
        public readonly object Lock = new object();

        public int UniqueID;
        public List<int> PlayerGameIDs;

        public StallInfo()
        {
            this.UniqueID = -1;
            this.PlayerGameIDs = new();
        }

        public void Reset()
        {
            lock(this.Lock)
            {
                this.UniqueID = -1;
                this.PlayerGameIDs.Clear();
            }
        }
    }
}
