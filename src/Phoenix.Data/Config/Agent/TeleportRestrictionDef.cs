using System;
using System.Collections.Generic;
using Newtonsoft.Json;
using Phoenix.Data.Config.Schedule;

namespace Phoenix.Data.Config.Agent
{
    [Flags]
    public enum TeleportRestrictionType : byte
    {
        None = 0,
        AllowOnlyOnJob = 1,
        AllowDueTime = 2,
        HwidLimit = 4,
        Cooldown = 5,
        EventWorldPlayTime = 6
    }

    [JsonObject(MemberSerialization.OptIn)]
    public class TeleportRestrictionDef
    {
        private const int DefaultRegionHwidLimit = 1000;

        [JsonProperty(PropertyName = "RefTeleportID")]
        public int RefTeleportID { get; private set; }

        [JsonProperty(PropertyName = "Require job suit")]
        public bool RequireJobSuit { get; private set; }

        [JsonProperty(PropertyName = "Restrict by time")]
        public bool RestrictByTime { get; private set; }

        [JsonProperty(PropertyName = "Enable hwid limit")]
        public bool EnableHwidLimit { get; private set; }

        [JsonProperty(PropertyName = "Enable cooldown")]
        public bool EnableCooldown { get; private set; }


        //Only applies when TeleportRestrictionType.HwidLimit flag is set.
        [JsonProperty(PropertyName = "HWID Limit")]
        public int HwidLimit { get; private set; }

        [JsonProperty(PropertyName = "Cooldown time after usage (ms)")]
        public int CooldownTimeAfterUseMs { get; private set; }

        //Only applies when TeleportRestrictionType.AllowDueTime flag is set.

        [JsonProperty(PropertyName = "Allowed entry times")]
        public List<DayOfWeekScheduleConfigDef> AllowedEntryTimes { get; private set; }

        public TeleportRestrictionDef()
        {
            RefTeleportID = 0;
            HwidLimit = DefaultRegionHwidLimit;
            AllowedEntryTimes = new List<DayOfWeekScheduleConfigDef>();
        }

        public TeleportRestrictionDef(int refTeleportID, bool onlyJob, bool dueTime, bool hwidLimit, bool cooldown)
        {
            RefTeleportID = refTeleportID;
            RequireJobSuit = onlyJob;
            RestrictByTime = dueTime;
            EnableHwidLimit = hwidLimit;
            EnableCooldown = cooldown;
            HwidLimit = DefaultRegionHwidLimit;
            CooldownTimeAfterUseMs = 0;
            AllowedEntryTimes = new List<DayOfWeekScheduleConfigDef>();
        }

        //hh:mm
        public TeleportRestrictionDef(int refTeleportID, bool onlyJob, bool hwidLimit, bool cooldown,
            Dictionary<string, string> allowedEntryTimes)
        {
            RefTeleportID = refTeleportID;
            RequireJobSuit = onlyJob;
            EnableHwidLimit = hwidLimit;
            EnableCooldown = cooldown;
            RestrictByTime = true;

            HwidLimit = DefaultRegionHwidLimit;
            CooldownTimeAfterUseMs = 0;
            AllowedEntryTimes = new List<DayOfWeekScheduleConfigDef>();
        }


        public TeleportRestrictionDef(int refTeleportID, int hwidLimit)
        {
            RefTeleportID = refTeleportID;
            RequireJobSuit = false;
            RestrictByTime = false;
            EnableHwidLimit = true;
            EnableCooldown = false;
            HwidLimit = hwidLimit;
            CooldownTimeAfterUseMs = 0;
            AllowedEntryTimes = new List<DayOfWeekScheduleConfigDef>();
        }
    }
}
