using System.Collections.Generic;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class BasicItemInfoDbRecord
    {
        public long ID64 { get; set; }
        public int RefItemID { get; set; }
        public byte OptLevel { get; set; }
        public long Variance { get; set; }
        public int Data { get; set; }
        public byte MagParamNum { get; set; }

        //max count 12
        public List<long> MagParams;

        public BasicItemInfoDbRecord()
        {
            MagParams = new List<long>();
        }

    }
}
