using System.Collections.Generic;
using System.Threading;

namespace Phoenix.FilterApp.Agent.Session.Guild
{
    public class UnionInfo
    {
        public readonly object Lock;

        public int ID;
        public int CurCrestRev;
        public int LeadGuildID;
        public byte MemberCount;

        public List<UnionMemberInfo> Members { get; private set; }

        public UnionInfo()
        {
            this.Lock = new object();
            this.Members = new List<UnionMemberInfo>();
        }
    }
}
