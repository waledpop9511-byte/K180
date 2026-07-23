namespace Phoenix.FilterApp.Database.ShardDB
{
    public class CharDataDbRecord
    {
        public bool IsGameMaster { get; set; }

        public bool IsGuildMaster { get; set; }

        public bool IsOnJob { get; set; }

        public bool IsHavingJobPetAndGoods { get; set; }

        public int GuildMemberCount { get; set; }

        public int UnionMemberCount { get; set; }

        public int LoggedInCharCount { get; set; }

        public int LoggedInCharOnJobCount { get; set; }

        public short CurRegionID { get; set; }

        public byte CurLevel { get; set; }

        public int RefObjID { get; set; }

        public string NickName { get; set; }

        public int AccountJID { get; set; }
    }
}
