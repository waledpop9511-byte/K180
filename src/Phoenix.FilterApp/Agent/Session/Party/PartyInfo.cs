using System.Collections.Generic;

namespace Phoenix.FilterApp.Agent.Session.Party
{
    public class PartyInfo
    {
        public readonly object Lock;
        public byte UnkFirst;
        public int ID;
        public int MasterIndex;
        public byte SettingsFlag;
        public byte MemberCount;

        //NOTE: Non-TS ! Needs to be locked !
        public List<PartyMemberInfo> Members { get; private set; }

        public PartyInfo()
        {
            this.Lock = new object();
            this.Members = new List<PartyMemberInfo>();
        }

        public void Reset()
        {
            lock (this.Lock)
            {
                UnkFirst = 0;
                ID = -1;
                MasterIndex = 0;
                SettingsFlag = 0;
                MemberCount = 0;
                Members.Clear();
            }
        }
    }
}
