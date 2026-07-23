using System;
using System.Collections.Generic;
using System.Data;
using System.Data.SqlClient;
using System.Diagnostics;
using System.Threading;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config.Agent;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Managers.IngameEvents;
using Phoenix.FilterApp.Database.ShardDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Proxy.Sessions;
using Phoenix.Shared.Extensions;

namespace Phoenix.FilterApp.Database.FilterDB
{
    public enum UniqueRankingType : int
    {
        Global = 0,
        Medusa = 1,
        DeathBone = 2,
    }

    public enum JobRankingType : int
    {
        Merchant = 0,
        Thief = 1,
        Hunter = 2,
    }

    //Used for _GetRegionIDs call.
    public enum RegionType : int
    {
        None = 0,
        HotanFortress = 1,
        JanganFortress = 2,
        BanditFortress = 3,
        Fortress = 4,
        BattleArena = 5,
        SafeZone = 6,
        Jupiter = 7,
        Temple = 8,
        Survival = 9,
        CampRoom = 10,
        SurvivalEvent = 11,
        SurvivalUniques = 12,
        DeathBoneStr = 13,
        BoneRoc = 14,
        Medusa = 15,
        FlagWorld = 16,
        RocNest = 17,

        //Special event zones (managed). Remember to add to _GetRegionIDs() and _GetTeleportTargets()
        SurvivalDesert = 18,
        SurvivalPalace = 19,
        SurvivalArenaScore = 20,
        AlchemyDungeon = 21,
        DwCave = 22

    }


    //Custom, not related to original packets.
    public enum EventWorldType : byte
    {
        BattleArena = 0,
        FlagWorld = 1,
    }


    //Custom, not related to original packets.
    public enum RefObjType : int
    {
        None = 0,
        FellowPet = 1,
    }

    public class FilterDbSet
    {
        private const int ReportLongRunningQueryAfterMs = 300;

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private readonly string _connString;
        private readonly CancellationTokenSource _cts;

        public FilterDbSet(string connString)
        {
            _connString = connString;
            _cts = new CancellationTokenSource();
        }

        public bool CheckConnection()
        {
            bool result = false;

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                result = true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to open filter content db connection.");
            }

            return result;
        }

        public void Close()
        {
            try
            {
                //Abort any pending queries first.
                _cts?.Cancel();
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to gracefully close filter content db connection.");
            }
        }


        public int GetCharDBID(string charname)
        {
            var watch = new Stopwatch();
            watch.Start();
            
            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string charname)
            {
                var charNameParam = new SqlParameter("@CharName", SqlDbType.VarChar, 32);
                charNameParam.Value = charname;

                var sqlParams = new SqlParameter[]
                {
                    charNameParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@CharID", SqlDbType.Int),
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_GetCharDBID", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charname);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }


                //Now we have the results in output params.
                int outParamIndex = 0;
                return (int)(outputParams[outParamIndex++]).Value;

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get char dbid.");
                return -1;
            }
        }

        public bool TryUpdateCharDataRecord(CharDataDbRecord record, int charID)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID)
            {
                SqlParameter charIdParam = new("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@IsGameMaster", SqlDbType.Bit),
                    new SqlParameter("@IsGuildMaster", SqlDbType.Bit),
                    new SqlParameter("@IsOnJob", SqlDbType.Bit),
                    new SqlParameter("@IsHavingJobPetAndGoods", SqlDbType.Bit),
                    new SqlParameter("@GuildMemberCount", SqlDbType.Int),
                    new SqlParameter("@UnionMemberCount", SqlDbType.Int),
                    new SqlParameter("@LoggedInCharCount", SqlDbType.Int),
                    new SqlParameter("@LoggedInCharCountOnJob", SqlDbType.Int),
                    new SqlParameter("@CurRegionID", SqlDbType.SmallInt),
                    new SqlParameter("@CurLevel", SqlDbType.TinyInt),
                    new SqlParameter("@RefObjID", SqlDbType.Int),
                    new SqlParameter("@NickName", SqlDbType.VarChar, 32),
                    new SqlParameter("@AccountJID", SqlDbType.Int)
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }



            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_GetCharDataRecord", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                //Now we have the results in output params.
                int outParamIndex = 0;

                record.IsGameMaster = (bool)(outputParams[outParamIndex++]).Value;
                record.IsGuildMaster = (bool)outputParams[outParamIndex++].Value;
                record.IsOnJob = (bool)outputParams[outParamIndex++].Value;
                record.IsHavingJobPetAndGoods =(bool)outputParams[outParamIndex++].Value;
                record.GuildMemberCount = (int)outputParams[outParamIndex++].Value;
                record.UnionMemberCount = (int)outputParams[outParamIndex++].Value;
                record.LoggedInCharCount = (int)outputParams[outParamIndex++].Value;
                record.LoggedInCharOnJobCount = (int)outputParams[outParamIndex++].Value;
                record.CurRegionID = (short)outputParams[outParamIndex++].Value;
                record.CurLevel = (byte)outputParams[outParamIndex++].Value;
                record.RefObjID = (int)outputParams[outParamIndex++].Value;
                record.NickName = (string)(outputParams[outParamIndex++]).Value;
                record.AccountJID = (int)(outputParams[outParamIndex++]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }


                return true;
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get char data.");
                return false;
            }
        }

        public ItemInfoDbRecord GetItemInfo(int charID, byte slotIndex)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new ItemInfoDbRecord();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID, byte slotIndex)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var slotIndexParam = new SqlParameter("@SlotIndex", SqlDbType.TinyInt);
                slotIndexParam.Value = slotIndex;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                    slotIndexParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@RefItemID", SqlDbType.Int),
                    new SqlParameter("@PlusValue", SqlDbType.TinyInt),
                    new SqlParameter("@CodeName", SqlDbType.VarChar, 128),
                    new SqlParameter("@IsJobSuit", SqlDbType.Bit),
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_GetItemInfo", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID, slotIndex);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();


                //Now we have the results in output params.
                int outParamIndex = 0;

                result.RefItemID = (int)(outputParams[outParamIndex++]).Value;
                result.PlusValue = (byte)(outputParams[outParamIndex++]).Value;
                result.CodeName = (string)(outputParams[outParamIndex++]).Value;
                result.IsJobSuit = (bool)(outputParams[outParamIndex++]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get item.");
                return null;
            }

            return result;
        }

        public List<AvailableTitleDbRecord> GetAvailableTitleRecords(int charID)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<AvailableTitleDbRecord>();


            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(
                     $"SELECT Text FROM _AvailableTitles WHERE CharID = {charID}",
                     conn
                     );

                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new AvailableTitleDbRecord();
                    if (!record.TryRead(reader))
                    {
                        Logger.Error("Failed to read available title DB record(s).");
                        break;
                    }

                    result.Add(record);
                }

                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while reading available title DB record(s).");
            }

            return result;
        }

    

        public CharTitleDbRecord GetCurrentTitle(int charID)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new CharTitleDbRecord();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@HasTitle", SqlDbType.Bit),
                    new SqlParameter("@Text", SqlDbType.VarChar, 64),
                    new SqlParameter("@ColorR", SqlDbType.TinyInt),
                    new SqlParameter("@ColorG", SqlDbType.TinyInt),
                    new SqlParameter("@ColorB", SqlDbType.TinyInt)
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_GetCurrentCharTitle", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                //Now we have the results in output params.
                int outParamIndex = 0;

                bool hasTitle = (bool)(outputParams[outParamIndex++]).Value;

                if (!hasTitle)
                {
                    result.TitleText = "< None >";
                    result.ColorR = 0xFF;
                    result.ColorG = 0xFF;
                    result.ColorB = 0xFF;
                }
                else
                {
                    result.TitleText = (string)(outputParams[outParamIndex++]).Value;
                    result.ColorR = (byte)(outputParams[outParamIndex++]).Value;
                    result.ColorG = (byte)(outputParams[outParamIndex++]).Value;
                    result.ColorB = (byte)(outputParams[outParamIndex++]).Value;
                }

                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get current title.");
                return null;
            }

            return result;
        }

        public bool UpdateCurrentCharTitle(int charID, string titleText, byte colorR, byte colorG, byte colorB)
        {
            var watch = new Stopwatch();
            watch.Start();

            bool result = false;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID, string titleText, byte colorR, byte colorG, byte colorB)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var titleTextParam = new SqlParameter("@TitleText", SqlDbType.VarChar, 64);
                titleTextParam.Value = titleText;

                var titleColorRedParam = new SqlParameter("@ColorR", SqlDbType.TinyInt);
                titleColorRedParam.Value = colorR;

                var titleColorGreenParam = new SqlParameter("@ColorG", SqlDbType.TinyInt);
                titleColorGreenParam.Value = colorG;

                var titleColorBlueParam = new SqlParameter("@ColorB", SqlDbType.TinyInt);
                titleColorBlueParam.Value = colorB;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                    titleTextParam,
                    titleColorRedParam,
                    titleColorGreenParam,
                    titleColorBlueParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@IsSuccess", SqlDbType.Bit)
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }


            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_UpdateCurrentCharTitle", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID, titleText, colorR, colorG, colorB);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                //Now we have the results in output params.
                int outParamIndex = 0;

                result = (bool)(outputParams[outParamIndex++]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to update current title.");
                return result;
            }

            return result;
        }


        public List<CharTitleDbRecord> GetPlayerAssignedTitleList()
        {
            var watch = new Stopwatch();

            var result = new List<CharTitleDbRecord>();

            const string query = "SELECT * FROM _GetPlayerAssignedTitles()";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new CharTitleDbRecord();
                    if (!record.TryRead(reader))
                    {
                        Logger.Error("Failed to read char assigned title records.");
                        break;
                    }

                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while reading char assigned title db records.");
            }

            return result;
        }

        public List<UniqueRankDbRecord> GetUniqueRankDbRecords(UniqueRankingType type)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<UniqueRankDbRecord>();

            //NOTE: Enum must be casted to its base type.
            string query = $"SELECT * FROM _GetUniqueRankings({(int)type})";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new UniqueRankDbRecord();

                    if (!record.TryRead(reader))
                    {
                        Logger.Error($"Failed to read unique rank records for type {type}.");
                        break;
                    }

                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while reading unique rank db records for type {type}.");
            }

            return result;
        }


        public List<JobRankDbRecord> GetJobRankDbRecords(JobRankingType type)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<JobRankDbRecord>();

            string query = $"SELECT * FROM _GetJobRankings({(int)type})";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new JobRankDbRecord();

                    if (!record.TryRead(reader))
                    {
                        Logger.Error($"Failed to read job ranking records for type {type}.");
                        break;
                    }

                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while reading job rank db records for type {type}.");
            }

            return result;
        }

        public List<short> GetRegionIDsByType(RegionType type)
        {
            var watch = new Stopwatch();
            watch.Start();
            var result = new List<short>();

            //NOTE: Explicit cast to enum base type required.
            string query = $"SELECT * FROM _GetRegionIDs({(int)type})";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    short regionID = Convert.ToInt16(reader[0]);
                    result.Add(regionID);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while getting region ids by type.");
            }

            return result;
        }

        public List<RegionRestrictionDef> TryLoadDefaultRegionRestrictionDefinitions(
            bool disableJobGoodsDropInTown, bool disableEventWorldAfk, bool disableTraceInFortress)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<RegionRestrictionDef>();

            try
            {
                List<short> safeRegions = DbManager.FilterDB.GetRegionIDsByType(RegionType.SafeZone);

                foreach (short regionID in safeRegions)
                {
                    RegionRestrictionType type = RegionRestrictionType.None;

                    if (disableJobGoodsDropInTown)
                        type |= RegionRestrictionType.DisableTradeGoodsDrop;

                    // type |= RegionRestrictionType.DisableAfk;

                    var item = new RegionRestrictionDef(
                        type, regionID
                        );

                    result.Add(item);
                }

                List<short> ctfRegions = DbManager.FilterDB.GetRegionIDsByType(RegionType.FlagWorld);

                foreach (short regionID in ctfRegions)
                {
                    RegionRestrictionType type = RegionRestrictionType.None;

                    if (disableEventWorldAfk)
                        type |= RegionRestrictionType.DisableAfk;

                    var item = new RegionRestrictionDef(
                        type, regionID
                        );

                    result.Add(item);
                }


                List<short> arenaRegions = DbManager.FilterDB.GetRegionIDsByType(RegionType.BattleArena);

                foreach (short regionID in arenaRegions)
                {
                    RegionRestrictionType type = RegionRestrictionType.None;

                    if (disableEventWorldAfk)
                        type |= RegionRestrictionType.DisableAfk;

                    var item = new RegionRestrictionDef(
                        type, regionID
                       );

                    result.Add(item);
                }

                List<short> fortressRegions = DbManager.FilterDB.GetRegionIDsByType(RegionType.Fortress);

                foreach (short regionID in fortressRegions)
                {
                    RegionRestrictionType type = RegionRestrictionType.None;

                    if (disableTraceInFortress)
                        type |= RegionRestrictionType.DisableTrace;

                    type |= RegionRestrictionType.DisableItem;

                    var item = new RegionRestrictionDef(
                        type, regionID
                        );

                    //OK
                    var firstDef = new RegionRestrictedItemDef(
                        isCashItem: false, isBionic: false, tid1: 3, tid2: 3, tid3: 1, tid4: 8);

                    firstDef.CodeNames.Add("ITEM_EVENT_HWAN_POTION");
                    firstDef.CodeNames.Add("ITEM_EVENT_RENT_HWAN_POTION");
                    firstDef.CodeNames.Add("ITEM_ETC_E080723_HWAN_POTION");
                    firstDef.CodeNames.Add("ITEM_ETC_SECOND_HWAN");
                    firstDef.CodeNames.Add("ITEM_QNO_RM_FLYSHIP2_2_02");

                    //OK
                    var secondDef = new RegionRestrictedItemDef(
                        isCashItem: false, isBionic: false, tid1: 3, tid2: 3, tid3: 13, tid4: 14);

                    secondDef.CodeNames.Add("ITEM_ETC_SECOND_HWAN_SCROLL_01");
                    secondDef.CodeNames.Add("ITEM_ETC_SECOND_HWAN_SCROLL_02");
                    secondDef.CodeNames.Add("ITEM_ETC_SECOND_HWAN_SCROLL_03");
                    secondDef.CodeNames.Add("ITEM_ETC_SECOND_HWAN_SCROLL_04");
                    secondDef.CodeNames.Add("ITEM_ETC_SECOND_HWAN_SCROLL_05");
                    secondDef.CodeNames.Add("ITEM_ETC_SECOND_HWAN_SCROLL_06");

                    //OK
                    var thirdDef = new RegionRestrictedItemDef(
                        isCashItem: true, isBionic: true, tid1: 3, tid2: 3, tid3: 13, tid4: 13);
                    thirdDef.CodeNames.Add("ITEM_PRE_MALL_HWAN");


                    //OK
                    var fourthDef = new RegionRestrictedItemDef(
                        isCashItem: false, isBionic: false, tid1: 3, tid2: 3, tid3: 3, tid4: 2);

                    fourthDef.CodeNames.Add("ITEM_ETC_MONSTERSCROLL_MOB_CH_TIGERWOMAN_L2");
                    fourthDef.CodeNames.Add("ITEM_ETC_MONSTERSCROLL_MOB_EU_KERBEROS_L2");
                    fourthDef.CodeNames.Add("ITEM_ETC_MONSTERSCROLL_MOB_KK_ISYUTARU_L2");
                    fourthDef.CodeNames.Add("ITEM_ETC_MONSTERSCROLL_MOB_OA_URUCHI_L2");
                    fourthDef.CodeNames.Add("ITEM_ETC_MONSTERSCROLL_MOB_RM_TAHOMET_L2");
                    fourthDef.CodeNames.Add("ITEM_ETC_MONSTERSCROLL_MOB_TK_BONELORD_L2");
                    fourthDef.CodeNames.Add("ITEM_ETC_MONSTERSCROLL_MOB_AM_IVY_L2");
                    fourthDef.CodeNames.Add("ITEM_ETC_MONSTERSCROLL_MOB_TQ_BLACKSNAKE_L2");

                    //Currently disabled because implemented in GS addon.
                    //item.ItemRestrictions.Add(firstDef);
                    //item.ItemRestrictions.Add(secondDef);
                    //item.ItemRestrictions.Add(thirdDef);
                    //item.ItemRestrictions.Add(fourthDef);

                    result.Add(item);
                }



                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

                //NOTE: Simple test for leaving party in region if party has members of same race as the player joining.
                //result.Add(new RegionRestrictionDef(RegionRestrictionType.DisableJoinPartyOfOtherRace, 25000));
            }
            catch (Exception ex)
            {
                Logger.Fatal(ex, "Failed to load default region restriction definitions.");
            }
            return result;
        }

        public List<TeleportTargetRegionDbRecord> GetTeleportTargetRegionTypes()
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<TeleportTargetRegionDbRecord>();
            string query = $"SELECT * FROM _GetTeleportTargets()";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new TeleportTargetRegionDbRecord();
                    if (!record.TryRead(in reader))
                    {
                        Logger.Warn("Failed to read one or multiple teleport target region records.");
                        break;
                    }

                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while getting teleport targets.");
            }

            return result;
        }


        public bool CertifyUser(string username, string password)
        {
            var watch = new Stopwatch();
            watch.Start();

            bool result = false;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string username, string password)
            {
                var usernameParam = new SqlParameter("@Username", SqlDbType.VarChar, 32);
                usernameParam.Value = username;

                var passwordParam = new SqlParameter("@Password", SqlDbType.VarChar, 32);
                passwordParam.Value = password;

                var sqlParams = new SqlParameter[]
                {
                    usernameParam,
                    passwordParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@IsValid", SqlDbType.Bit)
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }


            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_CertifyUser", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(username, password);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                //Now we have the results in output params.
                int outParamIndex = 0;

                result = (bool)(outputParams[outParamIndex++]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to certify user.");
                return result;
            }

            return result;
        }



        public PinInfoDbRecord GetPinInfo(string username)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new PinInfoDbRecord();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string username)
            {
                var usernameParam = new SqlParameter("@Username", SqlDbType.VarChar, 16);
                usernameParam.Value = username;

                var sqlParams = new SqlParameter[]
                {
                    usernameParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@RecordExists", SqlDbType.Bit),
                    new SqlParameter("@Pin",SqlDbType.VarChar, 8),
                    new SqlParameter("@FailedAttempts", SqlDbType.TinyInt),
                    new SqlParameter("@IsBlocked", SqlDbType.Bit),
                    new SqlParameter("@BlockLiftTime", SqlDbType.DateTime)
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }


            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_PinGetInfo", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(username);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                //TODO: Handle this case ?
                result.Read(outputParams);



                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get user pin info.");
                return result;
            }

            return result;
        }



        public bool CreateUserPin(string username, string pin)
        {
            var watch = new Stopwatch();
            watch.Start();

            bool result = false;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string username, string pin)
            {
                var usernameParam = new SqlParameter("@Username", SqlDbType.VarChar, 16);
                usernameParam.Value = username;

                var pinParam = new SqlParameter("@Pin", SqlDbType.VarChar, 8);
                pinParam.Value = pin;

                var sqlParams = new SqlParameter[]
                {
                    usernameParam,
                    pinParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@IsSuccess", SqlDbType.Bit),
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_PinCreate", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(username, pin);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                int paramIdx = 0;
                result = (bool)(outputParams[paramIdx++]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to create pin (IsSuccess = false).");
                return result;
            }

            return result;
        }

        public bool ChangeUserPin(string username, string pin)
        {
            var watch = new Stopwatch();
            watch.Start();

            bool result = false;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string username, string pin)
            {
                var usernameParam = new SqlParameter("@Username", SqlDbType.VarChar, 16);
                usernameParam.Value = username;

                var pinParam = new SqlParameter("@Pin", SqlDbType.VarChar, 8);
                pinParam.Value = pin;

                var sqlParams = new SqlParameter[]
                {
                    usernameParam,
                    pinParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@IsSuccess", SqlDbType.Bit),
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_PinChange", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(username, pin);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                int paramIdx = 0;
                result = (bool)(outputParams[paramIdx++]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to change pin (IsSuccess = false).");
                return result;
            }

            return result;
        }


        public bool ResetUserPinBlock(string username)
        {
            var watch = new Stopwatch();
            watch.Start();

            bool result = false;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string username)
            {
                var usernameParam = new SqlParameter("@Username", SqlDbType.VarChar, 16);
                usernameParam.Value = username;

                var sqlParams = new SqlParameter[]
                {
                    usernameParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@IsSuccess", SqlDbType.Bit),
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_PinResetBlock", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(username);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                int paramIdx = 0;
                result = (bool)(outputParams[paramIdx++]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to reset pin block (IsSuccess = false).");
                return result;
            }

            return result;
        }

        public bool RegisterPinInvalidEntry(string username)
        {
            var watch = new Stopwatch();
            watch.Start();

            bool result = false;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string username)
            {
                var usernameParam = new SqlParameter("@Username", SqlDbType.VarChar, 16);
                usernameParam.Value = username;

                var sqlParams = new SqlParameter[]
                {
                    usernameParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@IsSuccess", SqlDbType.Bit),
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_PinRegisterInvalidEntry", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(username);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                int paramIdx = 0;
                result = (bool)(outputParams[paramIdx++]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to register pin entry failure (IsSuccess = false).");
                return result;
            }

            return result;
        }


        public int GetEventWorldApplicationCount(string hwid, EventWorldType eventType)
        {
            var watch = new Stopwatch();
            watch.Start();
            int result = 0;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string hwid, EventWorldType eventType)
            {
                var hwidParam = new SqlParameter("@Hwid", SqlDbType.VarChar, 128);
                hwidParam.Value = hwid;
                var eventTypeParam = new SqlParameter("@EventType", SqlDbType.TinyInt);
                eventTypeParam.Value = eventType;

                var sqlParams = new SqlParameter[]
                {
                    hwidParam,
                    eventTypeParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@AppliedCount", SqlDbType.Int),
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }


            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_EventWorldGetApplicationCount", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(hwid, eventType);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                int idx = 0;
                result = (int)(outputParams[idx++]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get event world application state.");
                return result;
            }

            return result;
        }


        public void EventWorldRegisterApplication(string hwid, EventWorldType eventType)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string hwid, EventWorldType eventType)
            {
                var hwidParam = new SqlParameter("@Hwid", SqlDbType.VarChar, 128);
                hwidParam.Value = hwid;

                //NOTE: Enum must be casted to its base type.
                var eventTypeParam = new SqlParameter("@EventType", SqlDbType.TinyInt);
                eventTypeParam.Value = eventType;

                var sqlParams = new SqlParameter[]
                {
                    hwidParam,
                    eventTypeParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_EventWorldRegisterApplication", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(hwid, eventType);

                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to register event world application.");
            }
        }


        public void EventWorldUnregisterApplication(string hwid, EventWorldType eventType)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string hwid, EventWorldType eventType)
            {
                var hwidParam = new SqlParameter("@Hwid", SqlDbType.VarChar, 128);
                hwidParam.Value = hwid;

                var eventTypeParam = new SqlParameter("@EventType", SqlDbType.TinyInt);
                eventTypeParam.Value = eventType;

                var sqlParams = new SqlParameter[]
                {
                    hwidParam,
                    eventTypeParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_EventWorldUnregisterApplication", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(hwid, eventType);

                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to unregister event world application.");
            }
        }

        public void EventWorldResetApplications(EventWorldType eventType)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(EventWorldType eventType)
            {
                var eventTypeParam = new SqlParameter("@EventType", SqlDbType.TinyInt);
                eventTypeParam.Value = eventType;

                var sqlParams = new SqlParameter[]
                {
                    eventTypeParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_EventWorldResetApplications", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(eventType);

                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to reset event world applications.");
            }
        }


        public bool GetEventWorldJoinState(int charID, EventWorldType eventType)
        {
            var watch = new Stopwatch();
            watch.Start();

            bool result = false;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID, EventWorldType eventType)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var eventTypeParam = new SqlParameter("@EventType", SqlDbType.TinyInt);
                eventTypeParam.Value = eventType;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                    eventTypeParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@IsApplied", SqlDbType.Bit),
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }


            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_EventWorldGetJoinState", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID, eventType);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                //TODO: Handle this case ?
                int idx = 0;
                result = (bool)(outputParams[idx++]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get event join state.");
                return result;
            }

            return result;
        }


        public void EventWorldSetJoinState(int charID, EventWorldType eventType, bool applied)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID, EventWorldType eventType, bool isApplied)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var eventTypeParam = new SqlParameter("@EventType", SqlDbType.TinyInt);
                eventTypeParam.Value = eventType;

                var isAppliedParam = new SqlParameter("@IsApplied", SqlDbType.Bit);
                isAppliedParam.Value = isApplied;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                    eventTypeParam,
                    isAppliedParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_EventWorldSetJoinState", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID, eventType, applied);
                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to set event world join state.");
            }
        }

        public void EventWorldResetJoinStates(EventWorldType eventType)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(EventWorldType eventType)
            {
                var eventTypeParam = new SqlParameter("@EventType", SqlDbType.TinyInt);
                eventTypeParam.Value = eventType;

                var sqlParams = new SqlParameter[]
                {
                    eventTypeParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_EventWorldResetJoinStates", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(eventType);
                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to reset event world join states.");
            }
        }

        public void HwidAddLog(int charID, string hwid, string ip)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID, string hwid, string ip)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var hwidParam = new SqlParameter("@Hwid", SqlDbType.VarChar, 128);
                hwidParam.Value = hwid;

                var ipParam = new SqlParameter("@IP", SqlDbType.VarChar, 32);
                ipParam.Value = ip;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                    hwidParam,
                    ipParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_HwidAddLog", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID, hwid, ip);
                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to add hwid log record.");
            }
        }


        public ChatBlockDbRecord GetChatBlockByCharIDRecord(int charID)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new ChatBlockDbRecord(
                blockNormal: false, blockGlobal: false, endTime: DateTime.MinValue
                );

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@BlockNormal", SqlDbType.Bit),
                    new SqlParameter("@BlockGlobal", SqlDbType.Bit),
                    new SqlParameter("@EndTime", SqlDbType.DateTime)
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_ChatBlockByCharIDGetInfo", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                int idx = 0;

                bool blockNormal = (bool)(outputParams[idx++]).Value;
                bool blockGlobal = (bool)(outputParams[idx++]).Value;
                DateTime endTime = (DateTime)(outputParams[idx++]).Value;

                result = new ChatBlockDbRecord(blockNormal, blockGlobal, endTime);


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get chat block (by char id) info.");
                return result;
            }

            return result;
        }

        public ChatBlockDbRecord GetChatBlockByHwidRecord(string hwid)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new ChatBlockDbRecord(
                blockNormal: false, blockGlobal: false, endTime: DateTime.MinValue
                );

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string hwid)
            {
                var hwidParam = new SqlParameter("@Hwid", SqlDbType.VarChar, 128);
                hwidParam.Value = hwid;

                var sqlParams = new SqlParameter[]
                {
                    hwidParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@BlockNormal", SqlDbType.Bit),
                    new SqlParameter("@BlockGlobal", SqlDbType.Bit),
                    new SqlParameter("@EndTime", SqlDbType.DateTime)
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_ChatBlockByHwidGetInfo", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(hwid);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                int idx = 0;

                bool blockNormal = (bool)(outputParams[idx++]).Value;
                bool blockGlobal = (bool)(outputParams[idx++]).Value;
                DateTime endTime = (DateTime)(outputParams[idx++]).Value;

                result = new ChatBlockDbRecord(blockNormal, blockGlobal, endTime);


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get chat block (by hwid) info.");
                return result;
            }

            return result;
        }


        public List<RefObjDbRecord> GetRefObjects()
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<RefObjDbRecord>();
            string query = $"SELECT * FROM _GetRefObjects()";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new RefObjDbRecord();
                    if (!record.TryRead(in reader))
                    {
                        Logger.Warn("Failed to read one or multiple ref object records.");
                        break;
                    }

                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while getting ref obj records.");
            }

            return result;
        }

        public bool GetHwidIsBlocked(string hwid)
        {
            var watch = new Stopwatch();
            watch.Start();

            bool result = false;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string hwid)
            {
                var hwidParam = new SqlParameter("@Hwid", SqlDbType.VarChar, 128);
                hwidParam.Value = hwid;

                var sqlParams = new SqlParameter[]
                {
                    hwidParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@IsBlocked", SqlDbType.Bit),
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_HwidGetBlock", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(hwid);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                int idx = 0;
                result = (bool)(outputParams[idx++]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get hwid block info.");
                return result;
            }

            return result;
        }


        public int SilkPerHourGetPlayTimeMinutes(int charID)
        {
            var watch = new Stopwatch();
            watch.Start();

            int result = 0;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@MinutesPlayed", SqlDbType.Int),
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_SilkPerHourGetPlayTime", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                int idx = 0;
                result = (int)(outputParams[idx++]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get silk per hour play time info.");
                return result;
            }

            return result;
        }

        public void SilkPerHourResetPlayTime(int charID)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_SilkPerHourResetPlayTime", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID);

                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to reset silk per hour playtime info.");
            }
        }


        public void SilkPerHourUpdatePlayTime(int charID, int addMinutes)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID, int addMinutes)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var addMinutesParam = new SqlParameter("@AddMinutes", SqlDbType.Int);
                addMinutesParam.Value = addMinutes;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                    addMinutesParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_SilkPerHourUpdatePlayTime", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID, addMinutes);

                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to update silk per hour playtime.");
            }
        }

        public void SilkPerHourAddSilk(int charID, int silkOwn, int silkGift, int silkPoint)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID, int silkOwn, int silkGift, int silkPoint)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var silkOwnParam = new SqlParameter("@SilkOwn", SqlDbType.Int);
                silkOwnParam.Value = silkOwn;

                var silkGiftParam = new SqlParameter("@SilkGift", SqlDbType.Int);
                silkGiftParam.Value = silkGift;

                var silkPointParam = new SqlParameter("@SilkPoint", SqlDbType.Int);
                silkPointParam.Value = silkPoint;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                    silkOwnParam,
                    silkGiftParam,
                    silkPointParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_SilkPerHourAddSilk", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID, silkOwn, silkGift, silkPoint);

                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to update silk per hour (reward).");
            }
        }

        public List<AutoTopMsgDbRecord> GetAutoTopMsgRecords()
        {
            var watch = new Stopwatch();
            watch.Start();
            var result = new List<AutoTopMsgDbRecord>();
            string query = $"SELECT * FROM _GetAutoTopMsgs()";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new AutoTopMsgDbRecord();

                    if (!record.TryRead(in reader))
                    {
                        Logger.Error("Failed to read one or multiple auto top msg records.");
                        break;
                    }

                    result.Add(record);
                }

                AutoTopMsgDeleteRecords();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while getting auto top msg records.");
            }

            return result;
        }

        public List<AutoTopMsgByCharIdDbRecord> GetAutoTopMsgByCharIdRecords()
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<AutoTopMsgByCharIdDbRecord>();
            string query = $"SELECT * FROM _GetAutoTopMsgsByCharID()";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new AutoTopMsgByCharIdDbRecord();

                    if (!record.TryRead(in reader))
                    {
                        Logger.Error("Failed to read one or multiple auto top msg by char id records.");
                        break;
                    }

                    result.Add(record);
                }

                AutoTopMsgByCharIdDeleteRecords();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while getting auto top msg by char id records.");
            }

            return result;
        }

        private void AutoTopMsgDeleteRecords()
        {
            var watch = new Stopwatch();
            watch.Start();

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_AutoTopMsgDeleteRecords", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while deleting auto top msg records.");
            }
        }


        private void AutoTopMsgByCharIdDeleteRecords()
        {
            var watch = new Stopwatch();
            watch.Start();

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_AutoTopMsgByCharIdDeleteRecords", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while deleting auto top msg by char id records.");
            }
        }



        public List<AutoSysMsgDbRecord> GetAutoSysMsgRecords()
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<AutoSysMsgDbRecord>();
            string query = $"SELECT * FROM _GetAutoSysMsgs()";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new AutoSysMsgDbRecord();

                    if (!record.TryRead(in reader))
                    {
                        Logger.Error("Failed to read one or multiple auto sys msg records.");
                        break;
                    }

                    result.Add(record);
                }

                AutoSysMsgDeleteRecords();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while getting auto sys msg records.");
            }

            return result;
        }

        private void AutoSysMsgDeleteRecords()
        {
            var watch = new Stopwatch();
            watch.Start();

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_AutoSysMsgDeleteRecords", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                command.ExecuteNonQuery();

                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while deleting auto-sys-msg records.");
            }
        }

        //bool override flag (true = override), int custom value.
        public KeyValuePair<bool, int> IpLimitOverrideGetInfo(string ip)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new KeyValuePair<bool, int>(false, 0);

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string ip)
            {
                var ipParam = new SqlParameter("@IP", SqlDbType.VarChar, 32);
                ipParam.Value = ip;

                var sqlParams = new SqlParameter[]
                {
                    ipParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@IsOverriden", SqlDbType.Bit),
                    new SqlParameter("@Limit", SqlDbType.Int)
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_IpLimitGetOverrideInfo", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(ip);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                int idx = 0;

                result = new KeyValuePair<bool, int>(
                    (bool)(outputParams[idx++]).Value,
                    (int)(outputParams[idx++]).Value
                );


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get ip limit override info.");
                return result;
            }

            return result;
        }


        public CustomAcademyRankDbRecord GetCustomAcademyRankDbRecord(string charname)
        {
            var watch = new Stopwatch();

            watch.Start();

            var result = new CustomAcademyRankDbRecord();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string charname)
            {
                var charnameParam = new SqlParameter("@CharName", SqlDbType.VarChar, 64);
                charnameParam.Value = charname;

                var sqlParams = new SqlParameter[]
                {
                    charnameParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@NickName", SqlDbType.VarChar, 64),
                    new SqlParameter("@Points", SqlDbType.Int)
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_GetCustomAcademyRankInfo", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charname);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                int idx = 0;

                result.NickName = (string)(outputParams[idx++]).Value;
                result.Points = (int)(outputParams[idx++]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Failed to char academy custom rank info for charname [{charname}].");
                return result;
            }

            return result;
        }

        public List<int> GetNonCancellableBuffRefSkillIDs()
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<int>();
            string query = $"SELECT * FROM _GetNonCancellableBuffs()";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    int refSkillID = (int)reader[0];
                    result.Add(refSkillID);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while getting non-cancellable buff records.");
            }

            return result;
        }

        public List<SkillChainCooldownDbRecord> GetSkillChainCooldowns()
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<SkillChainCooldownDbRecord>();
            string query = $"SELECT * FROM _GetSkillChainCooldowns()";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new SkillChainCooldownDbRecord();

                    if (!record.TryRead(in reader))
                    {
                        Logger.Error("Failed to read one or multiple skill chain cooldown skill records.");
                        break;
                    }

                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while getting skill chain cooldown skill records.");
            }

            return result;
        }


        public void DebugLogLastMsgs(ProxyNetSession session, int charDBID)
        {
            var watch = new Stopwatch();
            watch.Start();

            ushort clientMsgID = 0;
            string clientMsgDump = "[None]";
            if (session.LastMsgFromClient != null)
            {
                clientMsgID = session.LastMsgFromClient.ID.Value;
                clientMsgDump = session.LastMsgFromClient.GetBytes().GetHexString();
            }

            ushort remoteMsgID = 0;
            string remoteMsgDump = "[None]";

            if (session.LastMsgFromRemote != null)
            {
                remoteMsgID = session.LastMsgFromRemote.ID.Value;
                remoteMsgDump = session.LastMsgFromRemote.GetBytes().GetHexString();
            }

            //Haha, static local functions :P
            //Msg ids are stored as ints in db, coz of conversation bs.
            static SqlParameter[] GetInputParameters(int charID, ushort clientMsgID, string clientMsgDump, ushort remoteMsgID, string remoteMsgDump)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var clientMsgIdParam = new SqlParameter("@ClientMsgID", SqlDbType.Int);
                clientMsgIdParam.Value = clientMsgID;

                var clientMsgDumpParam = new SqlParameter("@ClientMsgDump", SqlDbType.VarChar, -1);
                clientMsgDumpParam.Value = clientMsgDump;

                var remoteMsgIdParam = new SqlParameter("@RemoteMsgID", SqlDbType.Int);
                remoteMsgIdParam.Value = remoteMsgID;

                var remoteMsgDumpParam = new SqlParameter("@RemoteMsgDump", SqlDbType.VarChar, -1);
                remoteMsgDumpParam.Value = remoteMsgDump;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                    clientMsgIdParam,
                    clientMsgDumpParam,
                    remoteMsgIdParam,
                    remoteMsgDumpParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_DebugAddLastMsgDump", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charDBID, clientMsgID, clientMsgDump, remoteMsgID, remoteMsgDump);

                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to add last msg dump before dc.");
            }
        }


        public List<short> GetHideClothRegionIDs()
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<short>();
            string query = $"SELECT * FROM _HideClothRegionIDs";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    int id = (int)(reader[0]);
                    short regionID = (short)(reader[1]);
                    result.Add(regionID);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while getting hide cloth region ids.");
            }

            return result;
        }

        public List<TopMsgPinDbRecord> GetTopMsgPinDbRecords()
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<TopMsgPinDbRecord>();
            string query = $"SELECT ID, Text, StartTime, EndTime, IngameNotified FROM _TopMsgPin WHERE GETDATE() < Endtime ORDER BY StartTime DESC";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while(reader.Read())
                {
                    var record = new TopMsgPinDbRecord();
                    record.TryRead(reader);
                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while getting top msg pin db records.");
            }

            return result;
        }

        public void UpdateTopMsgPinIngameNotified(int id)
        {
            var watch = new Stopwatch();
            watch.Start();

            string query = $"UPDATE _TopMsgPin SET IngameNotified = 1 WHERE ID = {id}";
            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while updating top msg pin ingame notified state.");
            }
        }


        public void EvLuckyPartyGiveReward(int charID)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_EvLuckyPartyGiveReward", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID);

                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to give lucky party event reward.");
            }
        }


        public BasicItemInfoDbRecord GetBasicItemInfo(int charID, byte slotIndex, bool isAvatar)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new BasicItemInfoDbRecord();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID, byte slotIndex, bool isAvatar)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var slotIndexParam = new SqlParameter("@SlotIndex", SqlDbType.TinyInt);
                slotIndexParam.Value = slotIndex;

                var isAvatarParam = new SqlParameter("@IsAvatar", SqlDbType.Bit);
                isAvatarParam.Value = isAvatar;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                    slotIndexParam,
                    isAvatarParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@ID64", SqlDbType.BigInt),
                    new SqlParameter("@RefItemID", SqlDbType.Int),
                    new SqlParameter("@OptLevel", SqlDbType.TinyInt),
                    new SqlParameter("@Variance", SqlDbType.BigInt),
                    new SqlParameter("@Data", SqlDbType.Int),
                    new SqlParameter("@MagParamNum", SqlDbType.TinyInt),
                    new SqlParameter("@MagParam1", SqlDbType.BigInt),
                    new SqlParameter("@MagParam2", SqlDbType.BigInt),
                    new SqlParameter("@MagParam3", SqlDbType.BigInt),
                    new SqlParameter("@MagParam4", SqlDbType.BigInt),
                    new SqlParameter("@MagParam5", SqlDbType.BigInt),
                    new SqlParameter("@MagParam6", SqlDbType.BigInt),
                    new SqlParameter("@MagParam7", SqlDbType.BigInt),
                    new SqlParameter("@MagParam8", SqlDbType.BigInt),
                    new SqlParameter("@MagParam9", SqlDbType.BigInt),
                    new SqlParameter("@MagParam10", SqlDbType.BigInt),
                    new SqlParameter("@MagParam11", SqlDbType.BigInt),
                    new SqlParameter("@MagParam12", SqlDbType.BigInt),
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_GetBasicItemInfo", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID, slotIndex, isAvatar);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                int idx = 0;

                result.ID64 = (long)(outputParams[idx++]).Value;
                result.RefItemID = (int)(outputParams[idx++]).Value;

                //This is somewhat a success, yet failure.. 
                //Means that the item that player tried to link does not exist
                //in the slot anymore (was used or moved to other slot so slot became empty).
                if (result.RefItemID == 0)
                {
                    result = null;
                    return result;
                }

                result.OptLevel = (byte)(outputParams[idx++]).Value;
                long variance = 0;
                long.TryParse(outputParams[idx++].Value.ToString(), out variance);
                result.Variance = variance;

                result.Data = (int)(outputParams[idx++]).Value;

                result.MagParamNum = (byte)(outputParams[idx++]).Value;
                for (int i = 0; i < result.MagParamNum; i++)
                    result.MagParams.Add((long)(outputParams[idx++]).Value);


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get basic item info db record.");
                result = null;
                return result;
            }

            return result;
        }

        public List<RefObjCommonDbRecord> GetRefObjCommonDataDbRecords()
        {
            var result = new List<RefObjCommonDbRecord>();

            const string query = "SELECT * FROM _GetRefObjectCommonData()";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new RefObjCommonDbRecord();
                    if (!record.TryRead(reader))
                    {
                        Logger.Error("Failed to read ref object common db records.");
                        break;
                    }

                    result.Add(record);
                }
            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while ref obj common db records.");
            }

            return result;
        }


        public PetRentTimeInfoDbRecord GetPetRentInfo(int id)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new PetRentTimeInfoDbRecord();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int id)
            {
                var idParam = new SqlParameter("@PetID", SqlDbType.Int);
                idParam.Value = id;

                var sqlParams = new SqlParameter[]
                {
                    idParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@State", SqlDbType.Int),
                    new SqlParameter("@RefCharID", SqlDbType.Int),
                    new SqlParameter("@RentEndTime", SqlDbType.Int),
                    new SqlParameter("@PetName", SqlDbType.VarChar, 32)
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_GetPetRentInfo", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(id);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                //Console.WriteLine("before wait");
                command.ExecuteNonQuery();
                //Console.WriteLine("After wait");

                int idx = 0;

                result.State = (int)(outputParams[idx++]).Value;
                result.RefCharID = (int)(outputParams[idx++]).Value;
                result.RentEndTime = (int)(outputParams[idx++]).Value;
                object petNameObj = outputParams[idx++].Value;

                if (petNameObj == null)
                    result.PetName = "";
                else result.PetName = (string)petNameObj;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get pet rent info db record.");
                return result;
            }

            return result;
        }

        public bool UpdateDailyEventJoinCount(string hwid, CustomIngameEventType eventType, bool isChina, bool isEuro)
        {
            var watch = new Stopwatch();
            watch.Start();

            bool result = false;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string hwid, CustomIngameEventType eventType, bool isChina, bool isEuro)
            {
                var hwidParam = new SqlParameter("@Hwid", SqlDbType.VarChar, 128);
                hwidParam.Value = hwid;

                var eventTypeParam = new SqlParameter("@EventType", SqlDbType.Int);
                eventTypeParam.Value = eventType;

                var isChinaParam = new SqlParameter("@IsChina", SqlDbType.Bit);
                isChinaParam.Value = isChina;

                var isEuroParam = new SqlParameter("@IsEuro", SqlDbType.Bit);
                isEuroParam.Value = isEuro;

                var sqlParams = new SqlParameter[]
                {
                    hwidParam,
                    eventTypeParam,
                    isChinaParam,
                    isEuroParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_UpdateDailyEventJoinCount", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(hwid, eventType, isChina, isEuro);

                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();

                result = true;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Failed to execute daily event join count update proc.");
                return result;
            }

            return result;
        }

        public bool ResetDailyEventJoinCount()
        {
            var watch = new Stopwatch();
            watch.Start();

            bool result = false;

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_ResetDailyEventJoinCount", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                command.ExecuteNonQuery();

                result = true;

                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Failed to execute daily event join count reset proc.");
                return result;
            }

            return result;
        }

        public List<BindingOptionWithInfoDbRecord> GetBindingOptionWithItemDbRecord(long id)
        {
            var watch = new Stopwatch();

            var result = new List<BindingOptionWithInfoDbRecord>();


            string query = $"SELECT * FROM _GetItemBindingOptionInfo({id})";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new BindingOptionWithInfoDbRecord();
                    if (!record.TryRead(reader))
                    {
                        Logger.Error("Failed to read item opting binding record.");
                        break;
                    }

                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while reading item option binding db records.");
            }

            return result;
        }

        public List<CharIconRefMappingDbRecord> GetCharIconRefMappingDbRecords()
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<CharIconRefMappingDbRecord>();

            string query = "SELECT * FROM _CharIconRefMappings";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new CharIconRefMappingDbRecord();
                    if (!record.TryRead(reader))
                    {
                        Logger.Error("Failed to read char icon ref mapping record.");
                        break;
                    }

                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while reading char icon ref mapping db records.");
            }

            return result;
        }

        public List<CharIconCharMappingRecord> GetCharIconCharMappingDbRecords()
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<CharIconCharMappingRecord>();

            string query = "SELECT * FROM _CharIconCharMappings";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new CharIconCharMappingRecord();
                    if (!record.TryRead(reader))
                    {
                        Logger.Error("Failed to read char icon char mapping record.");
                        break;
                    }

                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while reading char icon char mapping db records.");
            }

            return result;
        }

        public List<ItemChestItemDbRecord> GetItemChestDbRecords(int nCharID)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<ItemChestItemDbRecord>();

            string query = $"SELECT * FROM _GetItemChestItemList({nCharID})";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new ItemChestItemDbRecord();
                    if (!record.TryRead(reader))
                    {
                        Logger.Error("Failed to read item chest item db record.");
                        break;
                    }

                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while reading item chest item db records.");
            }

            return result;
        }

        public bool ItemChestTakeItem(int nCharID, int nRecordDBID)
        {
            var watch = new Stopwatch();
            watch.Start();

            static SqlParameter[] GetInputParameters(int nCharID, int nRecordDBID)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = nCharID;

                var recordDbidParam = new SqlParameter("@ChestRecordID", SqlDbType.Int);
                recordDbidParam.Value = nRecordDBID;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                    recordDbidParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var isSuccessParam = new SqlParameter("@IsSuccess", SqlDbType.Bit);
                isSuccessParam.Direction = ParameterDirection.Output;

                var sqlParams = new SqlParameter[]
                {
                    isSuccessParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }


            bool isSuccess = false;

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_ItemChestTakeItem", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(nCharID, nRecordDBID);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                isSuccess = (bool)(outputParams[0].Value);


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Failed to take item from item chest for char id [{nCharID}] record dbid [{nRecordDBID}].");
                return false;
            }

            return isSuccess;

        }

        public bool RefreshDynamicRankings(DynamicRankingType type)
        {
            var watch = new Stopwatch();
            watch.Start();

            static SqlParameter[] GetInputParameters(DynamicRankingType type)
            {
                var typeParam = new SqlParameter("@RankingType", SqlDbType.TinyInt);
                typeParam.Value = type;

                var sqlParams = new SqlParameter[]
                {
                    typeParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_RefreshDynamicRankings", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(type);

                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Failed to refresh dynamic rankings info for ranking type [{type}].");
                return false;
            }

            return true;
        }

        public bool ResetDynamicRankings()
        {
            var watch = new Stopwatch();
            watch.Start();

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_ResetDynamicRankings", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Failed to reset dynamic rankings.");
                return false;
            }

            return true;
        }

        public List<DynamicRankDbRecord> GetDynamicRankDbRecords(DynamicRankingType type)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<DynamicRankDbRecord>();

            string query = $"SELECT * FROM _GetDynamicRankings({(byte)type})";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new DynamicRankDbRecord();

                    if (!record.TryRead(reader))
                    {
                        Logger.Error("Failed to read dynamic rank db record.");
                        break;
                    }

                    result.Add(record);
                }

                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while getting dynamic rank records type [{type}].");
            }
            return result;
        }


        public int GetCharInvEmptySlotCount(int nCharID)
        {
            var watch = new Stopwatch();
            watch.Start();

            static SqlParameter[] GetInputParameters(int nCharID)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = nCharID;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var slotCountParam = new SqlParameter("@SlotCount", SqlDbType.Int);
                slotCountParam.Direction = ParameterDirection.Output;

                var sqlParams = new SqlParameter[]
                {
                    slotCountParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }


            int nEmptySlotCount = 0;

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_GetCharInvEmptySlotCount", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(nCharID);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                nEmptySlotCount = (int)(outputParams[0].Value);


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Failed to get empty inv slot count for char id [{nCharID}].");
                return nEmptySlotCount;
            }

            return nEmptySlotCount;
        }


        public CharMiscInfoDbRecord GetCharMiscInfo(int nCharID)
        {
            var watch = new Stopwatch();
            watch.Start();

            CharMiscInfoDbRecord result = null;

            static SqlParameter[] GetInputParameters(int nCharID)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = nCharID;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var hasPremiumParam = new SqlParameter("@HasPremium", SqlDbType.Bit);
                var telRegionParam = new SqlParameter("@TelRegion", SqlDbType.SmallInt);
                var diedRegionParam = new SqlParameter("@DiedRegion", SqlDbType.SmallInt);

                var sqlParams = new SqlParameter[]
                {
                    hasPremiumParam,
                    telRegionParam,
                    diedRegionParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }



            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_GetCharMiscInfo", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(nCharID);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                result = new CharMiscInfoDbRecord();
                result.HasPremium = (bool)(outputParams[0].Value);
                result.TelRegion = (short)(outputParams[1].Value);
                result.DiedRegion = (short)(outputParams[2].Value);


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Failed to get misc info for char id [{nCharID}].");
                return result;
            }

            return result;
        }


        public bool DynamicRankingsGiveRewards()
        {
            var watch = new Stopwatch();
            watch.Start();

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_RankingReward", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Failed to give dynamic ranking rewaords.");
                return false;
            }

            return true;
        }

        public KeyValuePair<int, int> GetDailyEventJoinCounts(string hwid, CustomIngameEventType eventType)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new KeyValuePair<int, int>(0, 0);

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string hwid, CustomIngameEventType eventType)
            {
                var hwidParam = new SqlParameter("@Hwid", SqlDbType.VarChar, 128);
                hwidParam.Value = hwid;

                var eventTypeParam = new SqlParameter("@EventType", SqlDbType.Int);
                eventTypeParam.Value = eventType;

                var sqlParams = new SqlParameter[]
                {
                    hwidParam,
                    eventTypeParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@ChJoinCount", SqlDbType.Int),
                    new SqlParameter("@EuJoinCount", SqlDbType.Int)
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_GetDailyEventJoinCount", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(hwid, eventType);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                result = new KeyValuePair<int, int>(
                    (int)outputParams[0].Value, (int)outputParams[1].Value
                    );


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Failed to get daily event join count infos.");
                return result;
            }

            return result;
        }


        public (bool, int) FindItemInInventory(int charDBID, string codename)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID, string codename)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var codeNameParam = new SqlParameter("@CodeName128", SqlDbType.VarChar, 128);
                codeNameParam.Value = codename;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                    codeNameParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@HasItem", SqlDbType.Bit),
                    new SqlParameter("@Count", SqlDbType.Int)
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_FindItemInInventory", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charDBID, codename);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                bool hasItem = (bool)outputParams[0].Value;
                int itemCount = (int)outputParams[1].Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }


                return (hasItem, itemCount);
            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Failed to execute find item in inventory query.");
                return (false, 0);
            }
        }

        public bool ChatCmdBanmExecute(int executorCharID, int targetCharID, string targetHwid, int durationMinutes, string consumedItemCodename)
        {
            var watch = new Stopwatch();
            watch.Start();

            bool result = false;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int executorCharID, int targetCharID, string targetHwid, int durationMinutes, string consumedItemCodename)
            {
                var executorParam = new SqlParameter("@ExecutorCharID", SqlDbType.Int);
                executorParam.Value = executorCharID;

                var targetParam = new SqlParameter("@TargetCharID", SqlDbType.Int);
                targetParam.Value = targetCharID;

                var targetHwidParam = new SqlParameter("@TargetHwid", SqlDbType.VarChar, 128);
                targetHwidParam.Value = targetHwid;


                var durationParam = new SqlParameter("@DurationMinutes", SqlDbType.Int);
                durationParam.Value = durationMinutes;

                var consumedItemParam = new SqlParameter("@ConsumedItemCodeName128", SqlDbType.VarChar, 128);
                consumedItemParam.Value = consumedItemCodename;

                var sqlParams = new SqlParameter[]
                {
                    executorParam,
                    targetParam,
                    targetHwidParam,
                    durationParam,
                    consumedItemParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_ChatCmdBanmExecute", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(executorCharID, targetCharID, targetHwid, durationMinutes, consumedItemCodename);

                command.Parameters.AddRange(inputParams);
                command.ExecuteNonQuery();

                result = true;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Failed to execute banm apply command (BanmExecute).");
            }

            return result;
        }



        public string GetHwidDynInfoHash(int charID)
        {
            var watch = new Stopwatch();
            watch.Start();

            string result = string.Empty;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@Hash", SqlDbType.VarChar, 32),
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_HwidGetCharInfoHash", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();
                result = (string)outputParams[0].Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get item.");
                return null;
            }

            return result;
        }


        public string UpdateCurPosToLastRecallPoint(int charID)
        {
            var watch = new Stopwatch();
            watch.Start();

            string result = string.Empty;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }


            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_UpdateCurPosToLastRecallPoint", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID);

                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to update cur player pos to last recall point.");
                return null;
            }

            return result;
        }

        public List<ScheduleResetPlayTimeDbRecord> GetScheduleResetPlayTimeDbRecords()
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<ScheduleResetPlayTimeDbRecord>();

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(
                    $"SELECT Hwid, EventType FROM _ScheduleResetEventPlayTime",
                    conn
                    );
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new ScheduleResetPlayTimeDbRecord();
                    if (!record.TryRead(reader))
                    {
                        Logger.Error("Failed to read reset event play time record(s).");
                        break;
                    }

                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while reading schedule reset event play time db record(s).");
            }

            return result;
        }

        public bool ClearScheduleResetEventPlayTimeRecords()
        {
            var watch = new Stopwatch();
            watch.Start();

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(
                    $"TRUNCATE TABLE _ScheduleResetEventPlayTime",
                    conn
                    );
                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }


            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while clearing schedule reset event play time db record(s).");
                return false;
            }

            return true;
        }

        public bool DevModeLoginCertify(string username)
        {
            var watch = new Stopwatch();
            watch.Start();

            bool result = false;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(string username)
            {
                var usernameParam = new SqlParameter("@Username", SqlDbType.VarChar, 32);
                usernameParam.Value = username;

                var sqlParams = new SqlParameter[]
                {
                    usernameParam,
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@Allowed", SqlDbType.Bit),
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_CertifyForDevMode", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(username);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                int idx = 0;

                result = (bool)(outputParams[idx++]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to execute certify for dev mode SP.");
                return result;
            }

            return result;
        }


        public List<CharNameColorDbRecord> GetCharNameColors(bool onlyNonUpdated)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<CharNameColorDbRecord>();
            string query = string.Empty;

            if (onlyNonUpdated)
                query = $"SELECT * FROM _CharNameColors WHERE IsUpdated = 0";
            else query = "SELECT * FROM _CharNameColors";


            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new CharNameColorDbRecord();

                    if (!record.TryRead(in reader))
                    {
                        Logger.Error("Failed to read one or multiple char name color records.");
                        break;
                    }

                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while getting char name color records.");
            }

            return result;
        }

        public void SetCharNameColorsUpdated()
        {
            var watch = new Stopwatch();
            watch.Start();

            string query = $"UPDATE _CharNameColors SET IsUpdated = 1";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while changing char name color states to updated.");
            }
        }

        public void OnChatCommandExec(int charID, string msg)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID, string msg)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;
                var msgParam = new SqlParameter("@Message", SqlDbType.VarChar, 128);
                msgParam.Value = msg;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                    msgParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_OnChatCommand", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID, msg);

                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to exec on chat cmd proc.");
                return;
            }
        }

        public (bool canEnter, string restrictionMsg) OnTeleportReqCheckCanEnterGate(int charID, int gateID)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charID, int gateID)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charID;
                var gateIdParam = new SqlParameter("@GateID", SqlDbType.Int);
                gateIdParam.Value = gateID;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                    gateIdParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var canEnterParam = new SqlParameter("@CanEnter", SqlDbType.Bit);
                var restrictedMsg = new SqlParameter("@RestrictedMsg", SqlDbType.VarChar, 128);

                var sqlParams = new SqlParameter[]
                {
                    canEnterParam,
                    restrictedMsg
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_OnTeleportCheckCanEnterGate", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(charID, gateID);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                int outParamIdx = 0;
                bool canEnter = (bool)outputParams[outParamIdx++].Value;
                string restrictedMsg = (string)outputParams[outParamIdx].Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }


                return (canEnter, restrictedMsg);
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to exec teleport req gate check db proc.");
                return (false, string.Empty);
            }
        }

        public List<ShowEventTimerDbRecord> GetShowEventTimerRecords()
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<ShowEventTimerDbRecord>();

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(
                     $"SELECT ID, RegionID, DisplayTimeSec FROM _ShowEventTimer",
                     conn
                     );

                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new ShowEventTimerDbRecord();
                    if (!record.TryRead(reader))
                    {
                        Logger.Error("Failed to read show event timer DB record(s).");
                        break;
                    }

                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while reading show event timer record(s).");
            }

            return result;
        }
        public bool ClearShowEventTimerRecords()
        {
            var watch = new Stopwatch();
            watch.Start();

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(
                    $"TRUNCATE TABLE _ShowEventTimer",
                    conn
                    );
                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while clearing show event timer db record(s).");
                return false;
            }

            return true;
        }

        public List<AutoBottomMsgDbRecord> GetAutoBottomMsgRecords()
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<AutoBottomMsgDbRecord>();
            string query = $"SELECT * FROM _AutoBottomMsg";

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(query, conn);
                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new AutoBottomMsgDbRecord();

                    if (!record.TryRead(in reader))
                    {
                        Logger.Error("Failed to read one or multiple auto bottom msg records.");
                        break;
                    }

                    result.Add(record);
                }

                DeleteExpiredBottomAutoMsgs();
                watch.Stop();
            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Exception occoured while getting auto bottom msg records.");
            }

            return result;
        }

        public bool UpdateBottomMsgIsBroadcasted(int nID)
        {
            var watch = new Stopwatch();
            watch.Start();

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(
                    $"UPDATE _AutoBottomMsg SET IsBroadcasted = 1 WHERE ID = {nID}",
                    conn
                    );
                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }


            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while updating auto bottom msg broadcasted state.");
                return false;
            }

            return true;
        }

        public bool DeleteExpiredBottomAutoMsgs()
        {
            var watch = new Stopwatch();
            watch.Start();

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(
                    $"DELETE FROM _AutoBottomMsg WHERE DATEADD(ss, DurationSec, StartTime) > GETDATE()",
                    conn
                    );
                command.ExecuteNonQuery();

                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while deleting expired bottom msgs.");
                return false;
            }

            return true;
        }

        public bool AddBottomMsgDbRecord(string text, DateTime startTime, int durationSecs)
        {
            var watch = new Stopwatch();
            watch.Start();

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(
                    $"INSERT INTO _AutoBottomMsg(Text, DurationSec, StartTime, IsBroadcasted) VALUES({text}, {durationSecs}, '{startTime.ToString("s")}', 0)",
                    conn
                    );
                command.ExecuteNonQuery();

                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while adding bottom msg db record.");
                return false;
            }

            return true;
        }

        public List<short> GetHideMapRegionIDs()
        {
            var result = new List<short>();

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(
                     $"SELECT RegionID FROM _HideMapRegionIDs",
                     conn
                     );

                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var regionID = (short)reader[0];
                    result.Add(regionID);
                }
            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while reading hide map region(s).");
            }

            return result;

        }


        public List<GuiEventScheduleDbRecord> GetGuiEventScheduleDbRecords()
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<GuiEventScheduleDbRecord>();


            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(
                     $"SELECT ID, Name, Type, DayOfWeek, StartTime, DurationSec FROM _GuiEventSchedule",
                     conn
                     );

                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new GuiEventScheduleDbRecord();
                    if (!record.TryRead(reader))
                    {
                        Logger.Error("Failed to read gui event schedule DB record(s).");
                        break;
                    }

                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while reading gui event schedule DB record(s).");
            }

            return result;
        }

        public List<PartyRegionRestrictionDbRecord> GetPartyRegionRestrictionDbRecords()
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new List<PartyRegionRestrictionDbRecord>();


            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(
                     $"SELECT ID, RegionID, OnlySameRace, MaxChPartyMembers, MaxEuPartyMembers, MinLevel, MaxLevel FROM _PartyRegionRestrictions",
                     conn
                     );

                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    var record = new PartyRegionRestrictionDbRecord();
                    if (!record.TryRead(reader))
                    {
                        Logger.Error("Failed to read party region restriction DB record(s).");
                        break;
                    }

                    result.Add(record);
                }


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while reading party region restriction DB record(s).");
            }

            return result;
        }


        public void UpdatePlayerOnlineState(int dbid, string charName, bool isOnline)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int charDBID, string charName, bool isOnline)
            {
                var charIdParam = new SqlParameter("@CharID", SqlDbType.Int);
                charIdParam.Value = charDBID;

                var charNameParam = new SqlParameter("@CharName", SqlDbType.VarChar, 64);
                charNameParam.Value = charName;

                var isOnlineParam = new SqlParameter("@IsOnline", SqlDbType.Bit);
                isOnlineParam.Value = isOnline;

                var sqlParams = new SqlParameter[]
                {
                    charIdParam,
                    charNameParam,
                    isOnlineParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_UpdatePlayerOnlineState", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(dbid, charName, isOnline);

                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();

                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to update player online state.");
            }
        }



        public List<short> GetHidePlayerInfoRegions()
        {
            var result = new List<short>();

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(
                     $"SELECT RegionID FROM _HidePlayerInfoRegions",
                     conn
                     );

                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    result.Add((short)reader[0]);
                }
            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while reading hide player info DB record(s).");
            }

            return result;
        }

        public AccountLockVerifyResult AccountLockVerify(int accountJID, string password)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = new AccountLockVerifyResult();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int accountJID, string password)
            {
                var jidParam = new SqlParameter("@AccountJID", SqlDbType.Int);
                jidParam.Value = accountJID;

                var passwordParam = new SqlParameter("@Password", SqlDbType.VarChar, 32);
                passwordParam.Value = password;

                var sqlParams = new SqlParameter[]
                {
                    jidParam,
                    passwordParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@IsSet", SqlDbType.Bit),
                    new SqlParameter("@IsValid", SqlDbType.Bit),
                    new SqlParameter("@TrustLastHwid", SqlDbType.Bit),
                    new SqlParameter("@IsLocked", SqlDbType.Bit)
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_AccountLockVerify", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(accountJID, password);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                //Now we have the results in output params.
                int outParamIndex = 0;

                result.IsSet = (bool)(outputParams[outParamIndex++]).Value;
                result.IsValid = (bool)(outputParams[outParamIndex++]).Value;
                result.TrustLastHwid = (bool)(outputParams[outParamIndex++]).Value;
                result.IsLocked = (bool)(outputParams[outParamIndex++]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to execute verify account lock procedure.");
                return null;
            }

            return result;
        }


        public bool AccountLockSetPass(int accountJID, string password)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int accountJID, string password)
            {
                var jidParam = new SqlParameter("@AccountJID", SqlDbType.Int);
                jidParam.Value = accountJID;

                var passwordParam = new SqlParameter("@Password", SqlDbType.VarChar, 32);
                passwordParam.Value = password;

                var sqlParams = new SqlParameter[]
                {
                    jidParam,
                    passwordParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_AccountLockSetPass", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(accountJID, password);
                command.Parameters.AddRange(inputParams);
       
                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to execute verify account lock procedure.");
                return false;
            }

            return true;
        }

        public string AccountLockGetLastHwid(int accountJID)
        {
            var watch = new Stopwatch();
            watch.Start();

            var result = string.Empty;

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int accountJID)
            {
                var jidParam = new SqlParameter("@AccountJID", SqlDbType.Int);
                jidParam.Value = accountJID;

                var sqlParams = new SqlParameter[]
                {
                    jidParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            static SqlParameter[] GetOutputParameters()
            {
                var sqlParams = new SqlParameter[]
                {
                    new SqlParameter("@LastHwid", SqlDbType.VarChar, 128)
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Output;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_AccountLockGetLastHwid", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(accountJID);
                SqlParameter[] outputParams = GetOutputParameters();

                command.Parameters.AddRange(inputParams);
                command.Parameters.AddRange(outputParams);

                command.ExecuteNonQuery();

                result = (string)(outputParams[0]).Value;


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to get last secondary pass hwid.");
                return null;
            }

            return result;
        }

        public bool AccountLockUpdateLastHwid(int accountJID, string hwid, bool trust)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int accountJID, string hwid, bool trust)
            {
                var jidParam = new SqlParameter("@AccountJID", SqlDbType.Int);
                jidParam.Value = accountJID;

                var hwidParam = new SqlParameter("@Hwid", SqlDbType.VarChar, 128);
                hwidParam.Value = hwid;

                var trustParam = new SqlParameter("@Trusted", SqlDbType.Bit);
                trustParam.Value = trust;

                var sqlParams = new SqlParameter[]
                {
                    jidParam,
                    hwidParam,
                    trustParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_AccountLockUpdateLastHwid", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(accountJID, hwid, trust);
                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to execute update last hwid procedure.");
                return false;
            }

            return true;
        }


        public bool AccountLockSetIsLocked(int accountJID, bool locked)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int accountJID, bool locked)
            {
                var jidParam = new SqlParameter("@AccountJID", SqlDbType.Int);
                jidParam.Value = accountJID;

                var isLockedParam = new SqlParameter("@IsLocked", SqlDbType.Bit);
                isLockedParam.Value = locked;

                var sqlParams = new SqlParameter[]
                {
                    jidParam,
                    isLockedParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_AccountLockSetIsLocked", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(accountJID, locked);
                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to execute update account lock state.");
                return false;
            }

            return true;
        }


        public bool AccountLockDelete(int accountJID)
        {
            var watch = new Stopwatch();
            watch.Start();

            //Haha, static local functions :P
            static SqlParameter[] GetInputParameters(int accountJID)
            {
                var jidParam = new SqlParameter("@AccountJID", SqlDbType.Int);
                jidParam.Value = accountJID;

                var sqlParams = new SqlParameter[]
                {
                    jidParam
                };

                foreach (var param in sqlParams)
                    param.Direction = ParameterDirection.Input;

                return sqlParams;
            }

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand("_AccountLockDelete", conn)
                {
                    CommandType = CommandType.StoredProcedure
                };

                SqlParameter[] inputParams = GetInputParameters(accountJID);
                command.Parameters.AddRange(inputParams);

                command.ExecuteNonQuery();


                watch.Stop();
                if (watch.ElapsedMilliseconds >= ReportLongRunningQueryAfterMs)
                {
                    Logger.Warn("Report long-running query on {0}, took {1}ms",
                        System.Reflection.MethodBase.GetCurrentMethod().Name, watch.ElapsedMilliseconds);
                }

            }
            catch (Exception ex)
            {
                Logger.Error(ex, "Failed to execute delete account lock proc.");
                return false;
            }

            return true;
        }

        public List<int> GetItemAskBeforeUseIDs()
        {
            var result = new List<int>();

            try
            {
                using var conn = new SqlConnection(_connString);
                conn.Open();

                using var command = new SqlCommand(
                     $"SELECT RefItemID FROM _ItemAskBeforeUse",
                     conn
                     );

                using SqlDataReader reader = command.ExecuteReader();

                while (reader.Read())
                {
                    result.Add((int)reader[0]);
                }
            }
            catch (Exception ex)
            {
                Logger.Error(ex, $"Exception occoured while reading item ask before use records.");
            }

            return result;
        }
    }
}