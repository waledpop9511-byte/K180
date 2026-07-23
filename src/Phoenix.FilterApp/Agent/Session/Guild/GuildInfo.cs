using System;
using System.Collections.Generic;

namespace Phoenix.FilterApp.Agent.Session.Guild
{
    [Flags]
    public enum GuildPermission : uint
    {
        Join = 1,
        Withdraw = 2,
        Union = 4,
        Storage = 8,
        Notice = 16
    }

    [Flags]
    public enum SiegeAuthorityFlag : byte
    {
        Commander = 1,
        DeputyCommander = 2,
        FortressWarAdministrator = 4,
        ProductionAdministrator = 8,
        TrainingAdministrator = 16,
        MilitaryEngineer = 32
    }

    public enum GuildMemberClass : byte
    {
        Master = 0,
        ViceMaster = 5,
        Member = 10
    }


    //Obtained form 0x3101 typically.
    public class GuildInfo
    {
        public readonly object Lock;

        public uint ID;
        public string Name;
        public byte Level;
        public uint GatheredSP;
        public string MasterCommentTitle;
        public string MasterCommentText;
        public uint CurCrestRev;
        public byte MercenaryAttr;
        public byte MemberCount;

        public List<GuildMemberInfo> Members;

        public GuildInfo()
        {
            this.Lock = new object();
            this.Members = new List<GuildMemberInfo>();
        }
    }
}
