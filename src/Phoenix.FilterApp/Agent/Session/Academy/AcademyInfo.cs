using System.Collections.Generic;
using Phoenix.FilterApp.Agent.Handlers;

namespace Phoenix.FilterApp.Agent.Session.Academy
{
    public class AcademyInfo
    {
        public readonly object Lock;
        public List<AcademyMemberInfo> Members;

        public AcademyInfo()
        {
            this.Lock = new object();
            this.Members = new List<AcademyMemberInfo>();
        }

        public void Reset()
        {
            lock(this.Lock)
                this.Members.Clear();
        }
    }
}
