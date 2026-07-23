using System;
using System.Collections.Generic;
using System.Linq;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Agent;
using Phoenix.Data.Config.Protection;
using Phoenix.Data.Config.Schedule;
using Phoenix.FilterApp.Agent.Handlers;
using Phoenix.FilterApp.Agent.Managers.IngameEvents;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Managers
{
    class MovementManager
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public static TeleportRestrictionType CheckTeleportUseRestriction(
            AgentSession session, int refTeleportID
            )
        {
            TeleportRestrictionsConfig teleportRestrictionCfg = ConfigManager.TeleportRestrictions;

            HwidLimitsConfig hwidCfg = ConfigManager.Hwid;
            MessageStringsConfig msgCfg = ConfigManager.MessageStrings;

            //Special case for fortresses.
            if (RefDataManager.GetTeleportTargetRegionTypes(refTeleportID).Contains(RegionType.Fortress))
            {
                List<RegionType> teleportTargetRegionTypes = RefDataManager.GetTeleportTargetRegionTypes(
                    refTeleportID
                    );

                if (teleportTargetRegionTypes.Count > 0)
                {
                    var teleportTargetRegions = new List<short>();

                    foreach (RegionType regionType in teleportTargetRegionTypes)
                        teleportTargetRegions.AddRange(RefDataManager.GetRegionIDs(regionType));

                    int countOnTargetRegion = SecurityManager.GetTotalPlayersOnRegionsByHwid(
                        session.State.Hwid, teleportTargetRegions
                        );

                    if (countOnTargetRegion >= hwidCfg.MaxPlayersOnFortPerPC)
                        return TeleportRestrictionType.HwidLimit;
                }
            }

            //Special case for roc.
            if (RefDataManager.GetTeleportTargetRegionTypes(refTeleportID).Contains(RegionType.RocNest))
            {
                List<RegionType> teleportTargetRegionTypes = RefDataManager.GetTeleportTargetRegionTypes(
                    refTeleportID
                    );

                if (teleportTargetRegionTypes.Count > 0)
                {
                    var teleportTargetRegions = new List<short>();

                    foreach (RegionType regionType in teleportTargetRegionTypes)
                        teleportTargetRegions.AddRange(RefDataManager.GetRegionIDs(regionType));

                    int countOnTargetRegion = SecurityManager.GetTotalPlayersOnRegionsByHwid(
                        session.State.Hwid, teleportTargetRegions
                        );

                    if (countOnTargetRegion >= hwidCfg.MaxPlayersOnRocPerPC)
                        return TeleportRestrictionType.HwidLimit;
                }
            }

            IEnumerable<TeleportRestrictionDef> restrictions =
                teleportRestrictionCfg.TeleportUsageConditions.Where(restriction => restriction.RefTeleportID == refTeleportID);

            if (restrictions.Count() == 0)
                return TeleportRestrictionType.None;

            session.State.TryRefreshCharDataRecord(useDbRegion: false);

            foreach (var restriction in restrictions)
            {
                if (restriction.RestrictByTime)
                {
                    //Bit hacky, but its easier to store time as strings in this case... for configs.
                    //Find out if player can use this teleport at this time.
                    var now = TimeSpan.Parse($"{DateTime.Now.Hour}:{DateTime.Now.Minute}");

                    bool isOpen = false;

                    foreach(var def in restriction.AllowedEntryTimes)
                    {
                        //defaults to DayOfWeek.Sunday so never null.
                        DayOfWeek dayRecord = def.DaysOfWeek.FirstOrDefault(cur => cur == DateTime.Now.DayOfWeek);

                        if (dayRecord != DateTime.Now.DayOfWeek)
                            continue;
                        
                        //Check start & end time for teleport being open at this time
                        foreach (var hourlydef in def.TimeDefs)
                        {
                            var start = new TimeSpan(hourlydef.StartHour, hourlydef.StartMinute, seconds: 0);
                            var end = new TimeSpan(hourlydef.EndHour, hourlydef.EndMinute, seconds: 0);
                            if (now.Ticks >= start.Ticks && now.Ticks < end.Ticks)
                            {
                                isOpen = true;
                                //wow, finally some use for 'goto' keyword ! :)
                                goto ENTRY_TIME_LOOP_END;
                            }
                        }
                    }

                    ENTRY_TIME_LOOP_END:

                    if (!isOpen)
                        return TeleportRestrictionType.AllowDueTime;
                }

                if (restriction.EnableHwidLimit)
                {
                    List<RegionType> teleportTargetRegionTypes = RefDataManager.GetTeleportTargetRegionTypes(
                        refTeleportID
                        );

                    if (teleportTargetRegionTypes.Count > 0)
                    {
                        var teleportTargetRegions = new List<short>();

                        foreach (RegionType regionType in teleportTargetRegionTypes)
                            teleportTargetRegions.AddRange(RefDataManager.GetRegionIDs(regionType));

                        int countOnTargetRegion = SecurityManager.GetTotalPlayersOnRegionsByHwid(
                            session.State.Hwid, teleportTargetRegions
                            );

                        if (countOnTargetRegion >= restriction.HwidLimit)
                            return TeleportRestrictionType.HwidLimit;
                    }
                }

                if (restriction.EnableCooldown)
                {
                    bool firstUse = session.State.LastRestrictedTeleportUseTime == DateTime.MinValue;

                    if (!firstUse)
                    {
                        TimeSpan elapsed = DateTime.Now - session.State.LastRestrictedTeleportUseTime;

                        //Delay still in effect.
                        if (elapsed.TotalMilliseconds <= restriction.CooldownTimeAfterUseMs)
                            return TeleportRestrictionType.Cooldown;
                    }

                    //This is the first time the player is using the teleport, don't apply any delay..
                    session.State.LastRestrictedTeleportUseTime = DateTime.Now;
                }

                if (restriction.RequireJobSuit)
                {
                    if (!session.State.CharDataRecord.IsOnJob)
                        return TeleportRestrictionType.AllowOnlyOnJob;
                }



                //Check event world playtime
                foreach (var evType in IngameEventManager.ManagedEventTypes)
                {
                    ProxyMsgResult res = IngameEventManager.PerformEventZoneJoinCheck(
                        evType, session, isUsingReverse: false, reverseOption: ReverseScrollOption.None,
                        refTeleportID
                    );

                    if (res != ProxyMsgResult.PassThrough)
                        return TeleportRestrictionType.EventWorldPlayTime;
                }

            }

            return TeleportRestrictionType.None;
        }
    }
}
