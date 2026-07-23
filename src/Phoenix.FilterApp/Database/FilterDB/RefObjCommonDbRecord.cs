using System;
using System.Data.SqlClient;
using NLog;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public class RefObjCommonDbRecord
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public int Service { get; set; }
        public int ID { get; set; }
        public string CodeName128 { get; set; }
        public string ObjName128 { get; set; }
        public string OrgObjCodeName128 { get; set; }
        public string NameStrID128 { get; set; }
        public string DescStrID128 { get; set; }

        public bool CashItem { get; set; }
        public bool Bionic { get; set; }
        public byte TypeID1 { get; set; }
        public byte TypeID2 { get; set; }
        public byte TypeID3 { get; set; }
        public byte TypeID4 { get; set; }

        public int DecayTime { get; set; }
        public byte Country { get; set; }
        public byte Rarity { get; set; }
        public bool CanTrade { get; set; }
        public bool CanSell { get; set; }
        public bool CanBuy { get; set; }
        public bool CanBorrow { get; set; }
        public bool CanDrop { get; set; }
        public bool CanPick { get; set; }
        public bool CanRepair { get; set; }
        public bool CanRevive { get; set; }
        public bool CanUse { get; set; }
        public bool CanThrow { get; set; }

        public int Price { get; set; }
        public int CostRepair { get; set; }
        public int CostRevive { get; set; }
        public int CostBorrow { get; set; }
        public int KeepingFee { get; set; }
        public int SellPrice { get; set; }

        public int ReqLevelType1 { get; set; }
        public byte ReqLevel1 { get; set; }
        public int ReqLevelType2 { get; set; }
        public byte ReqLevel2 { get; set; }
        public int ReqLevelType3 { get; set; }
        public byte ReqLevel3 { get; set; }
        public int ReqLevelType4 { get; set; }
        public byte ReqLevel4 { get; set; }

        public int MaxContain { get; set; }

        public short RegionID { get; set; }
        public byte Dir { get; set; }
        public short OffsetX { get; set; }
        public short OffsetY { get; set; }
        public short OffsetZ { get; set; }
        public ushort Speed1 { get; set; }
        public ushort Speed2 { get; set; }
        public int Scale { get; set; }
        public ushort BCHeight { get; set; }
        public ushort BCRadius { get; set; }
        public int EventID { get; set; }

        public string AssocFileObj128 { get; set; }
        public string AssocFileDrop128 { get; set; }
        public string AssocFileIcon128 { get; set; }
        public string AssocFile1_128 { get; set; }
        public string AssocFile2_128 { get; set; }

        public int Link { get; set; }

        public bool TryRead(in SqlDataReader reader)
        {
            bool result = false;
            int idx = 0;

            try
            {
                Service = Convert.ToInt32(reader[idx++]);
                ID = Convert.ToInt32(reader[idx++]);
                CodeName128 = Convert.ToString(reader[idx++]);
                ObjName128 = Convert.ToString(reader[idx++]);
                OrgObjCodeName128 = Convert.ToString(reader[idx++]);
                NameStrID128 = Convert.ToString(reader[idx++]);
                DescStrID128 = Convert.ToString(reader[idx++]);

                CashItem = Convert.ToBoolean(reader[idx++]);
                Bionic = Convert.ToBoolean(reader[idx++]);
                TypeID1 = Convert.ToByte(reader[idx++]);
                TypeID2 = Convert.ToByte(reader[idx++]);
                TypeID3 = Convert.ToByte(reader[idx++]);
                TypeID4 = Convert.ToByte(reader[idx++]);

                DecayTime = Convert.ToInt32(reader[idx++]);
                Country = Convert.ToByte(reader[idx++]);

                Rarity = Convert.ToByte(reader[idx++]);
                CanTrade = Convert.ToBoolean(reader[idx++]);
                CanSell = Convert.ToBoolean(reader[idx++]);
                CanBuy = Convert.ToBoolean(reader[idx++]);
                CanBorrow = Convert.ToBoolean(reader[idx++]);
                CanDrop = Convert.ToBoolean(reader[idx++]);
                CanPick = Convert.ToBoolean(reader[idx++]);
                CanRepair = Convert.ToBoolean(reader[idx++]);
                CanRevive = Convert.ToBoolean(reader[idx++]);
                CanUse = Convert.ToBoolean(reader[idx++]);
                CanThrow = Convert.ToBoolean(reader[idx++]);

                Price = Convert.ToInt32(reader[idx++]);
                CostRepair = Convert.ToInt32(reader[idx++]);
                CostRevive = Convert.ToInt32(reader[idx++]);
                CostBorrow = Convert.ToInt32(reader[idx++]);
                KeepingFee = Convert.ToInt32(reader[idx++]);
                SellPrice = Convert.ToInt32(reader[idx++]);

                ReqLevelType1 = Convert.ToInt32(reader[idx++]);
                ReqLevel1 = Convert.ToByte(reader[idx++]);
                ReqLevelType2 = Convert.ToInt32(reader[idx++]);
                ReqLevel2 = Convert.ToByte(reader[idx++]);
                ReqLevelType3 = Convert.ToInt32(reader[idx++]);
                ReqLevel3 = Convert.ToByte(reader[idx++]);
                ReqLevelType4 = Convert.ToInt32(reader[idx++]);
                ReqLevel4 = Convert.ToByte(reader[idx++]);

                MaxContain = Convert.ToInt32(reader[idx++]);

                RegionID = Convert.ToInt16(reader[idx++]);
                Dir = Convert.ToByte(reader[idx++]);
                OffsetX = Convert.ToInt16(reader[idx++]);
                OffsetY = Convert.ToInt16(reader[idx++]);
                OffsetZ = Convert.ToInt16(reader[idx++]);

                Speed1 = Convert.ToUInt16(reader[idx++]);
                Speed2 = Convert.ToUInt16(reader[idx++]);

                Scale = Convert.ToInt32(reader[idx++]);
                BCHeight = Convert.ToUInt16(reader[idx++]);
                BCRadius = Convert.ToUInt16(reader[idx++]);
                EventID = Convert.ToInt32(reader[idx++]);

                AssocFileObj128 = Convert.ToString(reader[idx++]);
                AssocFileDrop128 = Convert.ToString(reader[idx++]);
                AssocFileIcon128 = Convert.ToString(reader[idx++]);
                AssocFile1_128 = Convert.ToString(reader[idx++]);
                AssocFile2_128 = Convert.ToString(reader[idx++]);
                Link = Convert.ToInt32(reader[idx++]);
                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to read RefObjCommon db record.");
            }

            return result;
        }

    }
}
