using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Linq;
using System.Net;
using NLog;

namespace Phoenix.FilterApp.Managers
{
    public enum AbuserBlockReason
    {
        Exploit,
    }

    public enum CharRestrictionType
    {
        ForbidChat,
    }

    class AbuserEndpointBlockDef
    {
        public AbuserBlockReason Reason
        { get; init; }

        public DateTime StartTime
        { get; init; }

        public DateTime EndTime
        { get; init; }

        public AbuserEndpointBlockDef(AbuserBlockReason reason, DateTime startTime, DateTime endTime)
        {
            Reason = reason;
            StartTime = startTime;
            EndTime = endTime;
        }
    }

    class CharRestrictionDef
    {
        public CharRestrictionType Type
        { get; init; }

        public DateTime StartTime
        { get; init; }

        public DateTime EndTime
        { get; init; }

        public CharRestrictionDef(CharRestrictionType type, DateTime startTime, DateTime endTime)
        {
            Type = type;
            StartTime = startTime;
            EndTime = endTime;
        }
    }

    class UserRestrictionManager
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        //NOTE: Remember, the 
        private static readonly ConcurrentDictionary<IPEndPoint, AbuserEndpointBlockDef> BlockedEndpointDefs;
        private static readonly ConcurrentDictionary<int, List<CharRestrictionDef>> CharRestrictionDefs;

        //Pff, first time I use static lock-obj, lol.
        private static readonly object Lock;

        static UserRestrictionManager()
        {
            BlockedEndpointDefs = new();
            CharRestrictionDefs = new();
            Lock = new object();
        }

        public static bool IsEndpointBlocked(IPEndPoint endpoint) =>
            BlockedEndpointDefs.ContainsKey(endpoint);

        public static void BlockByEndpoint(IPEndPoint endpoint, AbuserEndpointBlockDef def)
        {
            if (!IsEndpointBlocked(endpoint))
                Logger.Warn($"Abuser will be blocked (by endpoint). Reason = [{def.Reason}] Address = [{endpoint}] End time = [{def.EndTime}].");

            BlockedEndpointDefs[endpoint] = def;
        }

        public static void SetRestrictionByCharID(int charID, CharRestrictionDef def)
        {
            List<CharRestrictionDef> restrictions = null;

            //There is no restriction record for this char id / restriction type.
            if (!CharRestrictionDefs.ContainsKey(charID))
            {
                restrictions = new List<CharRestrictionDef>();
                restrictions.Add(def);

                CharRestrictionDefs[charID] = restrictions;
                return;
            }

            //There is *some* restriction for this char id already.
            //We need to check if restriction is of the same type as the new one 
            //(the one supplied in argument is already present). If so, it needs to be updated.
            restrictions = CharRestrictionDefs[charID];

            //Need to lock, because we are accessing the list, which is not thread safe.
            lock (Lock)
            {
                CharRestrictionDef oldDef = restrictions.FirstOrDefault(item => item.Type == def.Type);

                //No restriction of such type exists, need to add new.
                if (oldDef == null)
                {
                    restrictions.Add(def);
                    return;
                }

                //Need to update old restriction definition with new one.
                int oldDefIdx = restrictions.IndexOf(oldDef);
                restrictions[oldDefIdx] = def;
            }
        }

        public static bool TryGetRestrictionByCharID(out CharRestrictionDef result, int charID, CharRestrictionType type)
        {
            result = null;
            ICollection<CharRestrictionDef> restrictions = GetRestrictionsByCharID(charID);

            if (restrictions == null)
                return false;

            //Need to lock, because we are accessing the list, which is not thread safe.
            lock (Lock)
            {
                result = restrictions.FirstOrDefault(def => def.Type == type);
            }

            return (result != null);
        }

        public static void RemoveRestrictionByCharID(int charID, CharRestrictionType type)
        {
            if (!TryGetRestrictionByCharID(out CharRestrictionDef def, charID, type))
                return;

            //Need to lock, because we are accessing the list, which is not thread safe.
            lock (Lock)
            {
                CharRestrictionDefs[charID].Remove(def);
            }
        }

        public static ICollection<CharRestrictionDef> GetRestrictionsByCharID(int charID)
        {
            var result = new List<CharRestrictionDef>();

            if (!CharRestrictionDefs.ContainsKey(charID))
                return result;

            result = CharRestrictionDefs[charID];
            return result;
        }
    }
}
