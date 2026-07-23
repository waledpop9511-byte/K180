using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Diagnostics;
using System.Linq;
using System.Threading.Tasks;
using NLog;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;

namespace Phoenix.FilterApp.Agent.Managers
{
    public class StallCustomInfo
    {
        public string Name;
        public string Message;

        public StallCustomInfo(string name, string msg)
        {
            this.Name = name;
            this.Message = msg;
        }
    }

    public class PartyMatchCustomInfo
    {
        public string Title;
        public PartyMatchCustomInfo(string title)
        {
            this.Title = title;
        }
    }


    class RefDataManager
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

 
        //RegionType : List of region IDs.
        private static readonly Dictionary<RegionType, List<short>> RegionTypeRegionIDsMap;
        private static readonly Dictionary<int, List<RegionType>> TeleportIdTargetMap;
        private static List<RefObjDbRecord> RefObjects;
        private static List<int> NonCancellableBuffRefSkillIDs;
        private static List<SkillChainCooldownDbRecord> SkillChainCooldownSkills;
        private static List<short> HideClothRegionIDs;
        private static List<RefObjCommonDbRecord> RefObjCommonDbRecords;
        private static List<CharIconRefMappingDbRecord> RefCharIconMappingRecords;
        private static List<short> HideMapRegionIDs;
        private static List<GuiEventScheduleDbRecord> GuiEventSchedules;
        private static List<PartyRegionRestrictionDbRecord> PartyRegionRestrictions;
        private static List<short> HidePlayerInfoRegionIDs;
        private static List<int> ItemAskBeforeUseIDs;

        public static ConcurrentDictionary<int, StallCustomInfo> StallCustomInfoMap;
        public static ConcurrentDictionary<int, PartyMatchCustomInfo> PartyMatchInfoMap;

        static RefDataManager()
        {
            RegionTypeRegionIDsMap = new();
            TeleportIdTargetMap = new();
            RefObjects = new();
            NonCancellableBuffRefSkillIDs = new();
            SkillChainCooldownSkills = new();
            HideClothRegionIDs = new();
            RefObjCommonDbRecords = new();
            RefCharIconMappingRecords = new();
            HideMapRegionIDs = new();
            GuiEventSchedules = new();
            PartyRegionRestrictions = new();
            HidePlayerInfoRegionIDs = new();

            StallCustomInfoMap = new();
            PartyMatchInfoMap = new();
            ItemAskBeforeUseIDs = new();

        }


        public static bool TryLoad()
        {
            if (!RefDataManager.TryLoadRegionIDs())
                return false;

            if (!RefDataManager.TryLoadTeleportTargets())
                return false;

            if (!RefDataManager.TryLoadRefObjects())
                return false;

            if (!RefDataManager.TryLoadNonCancellableBuffs())
                return false;

            if (!RefDataManager.TryLoadSkillChainCooldownSkills())
                return false;

            if (!RefDataManager.TryLoadRefObjectCommonData())
                return false;

            if (!RefDataManager.TryLoadHideClothRegionIDs())
                return false;

            if (!RefDataManager.TryLoadCharIconRefMappings())
                return false;

            if (!RefDataManager.TryLoadHideMapRegionIDs())
                return false;

            if (!RefDataManager.TryLoadGuiEventSchedules())
                return false;

            if (!RefDataManager.TryLoadPartyRegionRestrictions())
                return false;

            if (!RefDataManager.TryLoadHidePlayerRegions())
                return false;

            if(! RefDataManager.TryLoadItemAskBeforeUseIDs())
                return false;

            return true;
        }

    

        public static RegionType GetRegionTypeByRegionID(short regionID)
        {
            var res = RegionType.None;

            foreach (RegionType regType in RegionTypeRegionIDsMap.Keys)
            {
                bool found = RegionTypeRegionIDsMap[regType].Any(
                    curRegionID => curRegionID == regionID
                    );

                if (found)
                {
                    res = regType;
                    break;
                }
            }

            return res;
        }

        public static List<short> GetRegionIDs(RegionType type)
        {
            if (RefDataManager.RegionTypeRegionIDsMap.TryGetValue(type, out List<short> regionIDs))
                return regionIDs;
            return new List<short>();
        }

        public static List<int> GetNonCancellableBuffRefSkillIDs() =>
            RefDataManager.NonCancellableBuffRefSkillIDs;

        public static bool IsSkillChainCooldownInitSkill(int refSkillID) =>
            RefDataManager.SkillChainCooldownSkills.Any(item => item.InitRefSkillID == refSkillID);

        public static RefObjCommonDbRecord GetRefObjCommonDataByRefObjID(int refItemID) =>
            RefObjCommonDbRecords.FirstOrDefault(obj => obj.ID == refItemID);

        //refSkillID = Skill id that player is currently trying to use.
        public static bool TryGetSkillChainRecordsByRefSkillID(int refSkillID, out IEnumerable<SkillChainCooldownDbRecord> res)
        {
            res = RefDataManager.SkillChainCooldownSkills.Where(record => record.BlockRefSkillID == refSkillID);

            //TODO: Useless, remove.
            return res != null;
        }

        //itemType = Type of item that player is currently trying to use.
        public static bool TryGetSkillChainRecordsByItemType(TypeID itemType, out IEnumerable<SkillChainCooldownDbRecord> res)
        {
            res = RefDataManager.SkillChainCooldownSkills.Where(
                record => record.BlockRefItemTypeID == itemType
                );
            //TODO: Useless, remove.
            return res != null;
        }

        public static bool IsBuffCancellationBlocked(int refSkillID) =>
            RefDataManager.NonCancellableBuffRefSkillIDs.Contains(refSkillID);

        public static bool IsRegionOfType(RegionType type, short regionID)
        {
            if (!RefDataManager.RegionTypeRegionIDsMap.ContainsKey(type))
                return false;

            return RefDataManager.RegionTypeRegionIDsMap[type].Contains(regionID);
        }

        public static List<RegionType> GetTeleportTargetRegionTypes(int refTeleportID)
        {
            var result = new List<RegionType>();

            if (TeleportIdTargetMap.Any(kvp => kvp.Key == refTeleportID))
                result = TeleportIdTargetMap[refTeleportID];

            return result;
        }


        public static RegionType GetFortressRegionType(short regionID)
        {
            RegionType result = RegionType.None;

            if (RefDataManager.IsRegionOfType(RegionType.HotanFortress, regionID))
                result = RegionType.HotanFortress;
            else if (RefDataManager.IsRegionOfType(RegionType.JanganFortress, regionID))
                result = RegionType.JanganFortress;
            else if (RefDataManager.IsRegionOfType(RegionType.BanditFortress, regionID))
                result = RegionType.BanditFortress;

            return result;
        }

        public static List<short> GetHideClothRegionIDs() => HideClothRegionIDs;

        public static bool IsHideClothRegion(short regionID) => HideClothRegionIDs.Contains(regionID);

        public static RefObjDbRecord GetRefObjByID(uint refObjID) =>
            RefObjects.FirstOrDefault(item => item.RefObjID == refObjID);

        //TODO: Replace with db stuff later maybe, for now ok.
        public static bool IsChinaRaceRefObjID(int refObjID) => (refObjID >= 1907 && refObjID <= 1932);
        public static bool IsEuroRaceRefObjID(int refObjID) => (refObjID >= 14875 && refObjID <= 14900);

        public static List<CharIconRefMappingDbRecord> GetCharIconRefMappings() => RefCharIconMappingRecords;

        public static List<short> GetHideMapRegionIDs() => HideMapRegionIDs;

        private static bool TryLoadRegionIDs()
        {
            var watch = new Stopwatch();
            watch.Start();

            LoadRegionsByType(RegionType.HotanFortress);
            LoadRegionsByType(RegionType.JanganFortress);
            LoadRegionsByType(RegionType.BanditFortress);
            LoadRegionsByType(RegionType.Fortress);

            LoadRegionsByType(RegionType.BattleArena);
            LoadRegionsByType(RegionType.SafeZone);
            LoadRegionsByType(RegionType.Jupiter);
            LoadRegionsByType(RegionType.Temple);

            LoadRegionsByType(RegionType.Survival);
            LoadRegionsByType(RegionType.CampRoom);
            LoadRegionsByType(RegionType.SurvivalEvent);
            LoadRegionsByType(RegionType.SurvivalUniques);

            LoadRegionsByType(RegionType.DeathBoneStr);
            LoadRegionsByType(RegionType.BoneRoc);
            LoadRegionsByType(RegionType.Medusa);
            LoadRegionsByType(RegionType.FlagWorld);

            LoadRegionsByType(RegionType.RocNest);

            watch.Stop();

            Logger.Info($"Ref regions loaded in [{watch.ElapsedMilliseconds}]ms.");
            Logger.Info(
                "Ref region count -> HotanFortress = {0} JanganFortress = {1} BanditFortress = {2} Fortress = {3}",
                RefDataManager.RegionTypeRegionIDsMap[RegionType.HotanFortress].Count,
                RefDataManager.RegionTypeRegionIDsMap[RegionType.JanganFortress].Count,
                RefDataManager.RegionTypeRegionIDsMap[RegionType.BanditFortress].Count,
                RefDataManager.RegionTypeRegionIDsMap[RegionType.Fortress].Count
                );

            Logger.Info(
                "Ref region count -> BattleArena = {0} SafeZone = {1} Jupiter = {2} Temple = {3}",
                RefDataManager.RegionTypeRegionIDsMap[RegionType.BattleArena].Count,
                RefDataManager.RegionTypeRegionIDsMap[RegionType.SafeZone].Count,
                RefDataManager.RegionTypeRegionIDsMap[RegionType.Jupiter].Count,
                RefDataManager.RegionTypeRegionIDsMap[RegionType.Temple].Count);

            Logger.Info(
                "Ref region count -> Survival = {0} CampRoom = {1} SurvivalEvent = {2} SurvivalUniques = {3}",
                RefDataManager.RegionTypeRegionIDsMap[RegionType.Survival].Count,
                RefDataManager.RegionTypeRegionIDsMap[RegionType.CampRoom].Count,
                RefDataManager.RegionTypeRegionIDsMap[RegionType.SurvivalEvent].Count,
                RefDataManager.RegionTypeRegionIDsMap[RegionType.SurvivalUniques].Count);

            Logger.Info(
                "Ref region count -> DeathBoneStr = {0} BoneRoc = {1} Medusa = {2} FlagWorld = {3}",
                RefDataManager.RegionTypeRegionIDsMap[RegionType.DeathBoneStr].Count,
                RefDataManager.RegionTypeRegionIDsMap[RegionType.BoneRoc].Count,
                RefDataManager.RegionTypeRegionIDsMap[RegionType.Medusa].Count,
                RefDataManager.RegionTypeRegionIDsMap[RegionType.FlagWorld].Count);

            Logger.Info(
                "Ref region count -> RocNest = {0}",
                RefDataManager.RegionTypeRegionIDsMap[RegionType.RocNest].Count);


            return true;
        }

        private static void LoadRegionsByType(RegionType type)
        {
            List<short> regionIDs = DbManager.FilterDB.GetRegionIDsByType(type);
            RefDataManager.RegionTypeRegionIDsMap[type] = regionIDs;
        }

        private static bool TryLoadTeleportTargets()
        {
            var watch = new Stopwatch();

            watch.Start();

            List<TeleportTargetRegionDbRecord> records = DbManager.FilterDB.
                GetTeleportTargetRegionTypes();

            records.ForEach(record =>
            {
                if (TeleportIdTargetMap.ContainsKey(record.RefTeleportID))
                {
                    TeleportIdTargetMap[record.RefTeleportID].Add(record.RegionType);
                }
                else
                {
                    TeleportIdTargetMap[record.RefTeleportID] = new List<RegionType>();
                    TeleportIdTargetMap[record.RefTeleportID].Add(record.RegionType);
                }

            });

            watch.Stop();

            Logger.Info($"Loaded {records.Count} teleport targets in {watch.ElapsedMilliseconds}ms.");

            return true;
        }

        private static bool TryLoadRefObjects()
        {
            var watch = new Stopwatch();

            watch.Start();

            List<RefObjDbRecord> records = DbManager.FilterDB.GetRefObjects();

            watch.Stop();

            RefObjects = records;
            Logger.Info($"Loaded {records.Count} ref object records in {watch.ElapsedMilliseconds}ms.");

            return true;
        }

        private static bool TryLoadNonCancellableBuffs()
        {
            var watch = new Stopwatch();

            watch.Start();

            List<int> records = DbManager.FilterDB.GetNonCancellableBuffRefSkillIDs();

            watch.Stop();

            NonCancellableBuffRefSkillIDs = records;
            Logger.Info($"Loaded {records.Count} non-cancellable buff ref obj id records in {watch.ElapsedMilliseconds}ms.");

            return true;
        }


        private static bool TryLoadSkillChainCooldownSkills()
        {
            var watch = new Stopwatch();

            watch.Start();

            List<SkillChainCooldownDbRecord> records = DbManager.FilterDB.GetSkillChainCooldowns();

            watch.Stop();

            SkillChainCooldownSkills = records;
            Logger.Info($"Loaded {records.Count} skill chain cooldown skill records in {watch.ElapsedMilliseconds}ms.");

            return true;
        }

        private static bool TryLoadHideClothRegionIDs()
        {
            var watch = new Stopwatch();

            watch.Start();

            List<short> records = DbManager.FilterDB.GetHideClothRegionIDs();

            watch.Stop();

            HideClothRegionIDs = records;
            Logger.Info($"Loaded {records.Count} hide cloth records in {watch.ElapsedMilliseconds}ms.");

            return true;
        }

        private static bool TryLoadRefObjectCommonData()
        {
            var watch = new Stopwatch();

            watch.Start();

            List<RefObjCommonDbRecord> records = DbManager.FilterDB.GetRefObjCommonDataDbRecords();

            watch.Stop();

            RefObjCommonDbRecords = records;
            Logger.Info($"Loaded {records.Count} RefObjCommon records in {watch.ElapsedMilliseconds}ms.");

            return true;
        }


        private static bool TryLoadCharIconRefMappings()
        {
            var watch = new Stopwatch();

            watch.Start();

            List<CharIconRefMappingDbRecord> records = DbManager.FilterDB.GetCharIconRefMappingDbRecords();

            watch.Stop();

            RefCharIconMappingRecords = records;
            Logger.Info($"Loaded {records.Count} char icon mapping records in {watch.ElapsedMilliseconds}ms.");

            return true;
        }

        private static bool TryLoadHideMapRegionIDs()
        {
            var watch = new Stopwatch();

            watch.Start();

            List<short> records = DbManager.FilterDB.GetHideMapRegionIDs();

            watch.Stop();

            HideMapRegionIDs = records;
            Logger.Info($"Loaded {records.Count} hide map region id records in {watch.ElapsedMilliseconds}ms.");

            return true;
        }

        private static bool TryLoadGuiEventSchedules()
        {
            var watch = new Stopwatch();

            watch.Start();

            List<GuiEventScheduleDbRecord> records = DbManager.FilterDB.GetGuiEventScheduleDbRecords();

            watch.Stop();

            GuiEventSchedules = records;
            Logger.Info($"Loaded {records.Count} gui event schedule records in {watch.ElapsedMilliseconds}ms.");

            return true;
        }

        private static bool TryLoadPartyRegionRestrictions()
        {
            var watch = new Stopwatch();

            watch.Start();

            List<PartyRegionRestrictionDbRecord> records = DbManager.FilterDB.GetPartyRegionRestrictionDbRecords();

            watch.Stop();

            PartyRegionRestrictions = records;
            Logger.Info($"Loaded {records.Count} party region restriction records in {watch.ElapsedMilliseconds}ms.");

            return true;
        }

        private static bool TryLoadHidePlayerRegions()
        {
            var watch = new Stopwatch();
            watch.Start();

            List<short> records = DbManager.FilterDB.GetHidePlayerInfoRegions();

            watch.Stop();

            HidePlayerInfoRegionIDs = records;
            Logger.Info($"Loaded {records.Count} hide player info region records loaded in {watch.ElapsedMilliseconds}ms");

            return true;
        }

        private static bool TryLoadItemAskBeforeUseIDs()
        {
            var watch = new Stopwatch();
            watch.Start();

            List<int> records = DbManager.FilterDB.GetItemAskBeforeUseIDs();

            watch.Stop();

            ItemAskBeforeUseIDs = records;
            Logger.Info($"Loaded {records.Count} item ask before use records loaded in {watch.ElapsedMilliseconds}ms");

            return true;
        }


        public static List<GuiEventScheduleDbRecord> GetGuiEventScheduleDbRecords() => GuiEventSchedules;
        public static List<PartyRegionRestrictionDbRecord> GetPartyRegionRestrictionsDbRecords() => PartyRegionRestrictions;
        public static List<short> GetHidePlayerInfoRegions() => HidePlayerInfoRegionIDs;

        public static List<int> GetItemAskBeforeUseRecords() => ItemAskBeforeUseIDs;
    }
}
