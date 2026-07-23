namespace Phoenix.FilterApp.Agent.Session.Guild
{
    public class GuildMemberInfo
    {
        public int CharID;
        public string Name;
        public GuildMemberClass MemberClass;
        public byte Level;
        public uint DonatedGP;
        public GuildPermission Permission;
        public uint Contribution;
        public uint GuildWarKill;
        public uint GuildWarKilled;
        public string Nickname;
        public uint RefObjID;
        public SiegeAuthorityFlag SiegeAuthority;
        public bool IsOffline;
    }
}
