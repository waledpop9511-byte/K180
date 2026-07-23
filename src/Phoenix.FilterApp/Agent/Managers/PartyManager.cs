using System.Collections.Generic;
using System.Linq;
using System.Numerics;
using Phoenix.Data.Config.Agent;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Agent.Session.Party;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Managers;
using Phoenix.FilterApp.Master.Session;

namespace Phoenix.FilterApp.Agent.Managers
{
    public class PartyManager
    {
        public static int LastFormedPartyID { get; set; }

        static PartyManager()
        {
            PartyManager.LastFormedPartyID = 0;
        }

        public static bool IsPartyDisabledInCurRegion(int regionID)
        {
            RegionRestrictionConfig regionRestrictionCfg = ConfigManager.RegionRestrictions;

            bool hasRestriction = regionRestrictionCfg.RegionRestrictions.Any(
                 def =>
                 def.RegionID == regionID &&
                 def.DisableParty
                 );

            return hasRestriction;
        }

        public static bool CanBeInPartyAtThisTime(AgentSession partyMember, AgentSession candidate, bool isJoinRequest = false)
        {
            if (!ConfigManager.Misc.EnableCheckCanBeInThisParty)
                return true;

            if(partyMember == null || candidate == null)
                return true;

            lock (partyMember.State.PartyInfo.Lock)
            {
                //Check if i am master (candidate)
                if (partyMember.State.PartyInfo.Members.Any(
                    member => member.Name == candidate.State.CharName && member.Index == partyMember.State.PartyInfo.MasterIndex)
                    )
                {
                    return true;
                }


                PartyInfo partyInfo = partyMember.State.PartyInfo;
                List<PartyMemberInfo> partyMembers = partyInfo.Members;

                int chMemberCount = 0;
                int euMemberCount = 0;


                foreach (var member in partyMembers)
                {
                    if (member.RefObjID < 5000)
                        ++chMemberCount;
                    else ++euMemberCount;
                }

                if (partyMembers.Count == 0)
                {
                    if (partyMember.State.IsChinese)
                        ++chMemberCount;
                    else ++euMemberCount;
                }


                bool isCandidateChina = candidate.State.IsChinese;
                bool isCandidateEuro = candidate.State.IsEuropean;

                //======================================================================

                PartyRegionRestrictionDbRecord candidateRestriction = RefDataManager.GetPartyRegionRestrictionsDbRecords().FirstOrDefault(
                    restriction => restriction.RegionID == candidate.State.CurRegionID);


                PartyMemberInfo masterInfo = partyMember.State.PartyInfo.Members.FirstOrDefault(
                    member => member.Index == partyMember.State.PartyInfo.MasterIndex);


                PartyRegionRestrictionDbRecord masterRestriction = null;


                bool isMasterEuro = false;

                if (masterInfo != null)
                {
                    bool gotMasterSession = ServiceManager.TryGetAgentSessionByCharname(out AgentSession masterSession, masterInfo.Name);
                    if (gotMasterSession)
                    {
                        masterRestriction = RefDataManager.GetPartyRegionRestrictionsDbRecords().FirstOrDefault(
                            restriction => restriction.RegionID == masterSession.State.CurRegionID);

                        isMasterEuro = masterSession.State.IsEuropean;
                    }
                }
                else
                {
                    masterRestriction = RefDataManager.GetPartyRegionRestrictionsDbRecords().FirstOrDefault(
                        restriction => restriction.RegionID == partyMember.State.CurRegionID);
                }

                //======================================================================

                if (candidateRestriction != null)
                {
                    if (chMemberCount >= candidateRestriction.MaxChPartyMembers)
                        return false;

                    if (euMemberCount >= candidateRestriction.MaxEuPartyMembers)
                        return false;

                    if (candidateRestriction.OnlySameRace)
                    {
                        if (isCandidateEuro && chMemberCount > 0 && !isMasterEuro)
                            return false;

                        if (isCandidateChina && euMemberCount > 0 && isMasterEuro)
                            return false;
                    }


                    if (candidate.State.CharDataRecord != null)
                    {
                        if (candidate.State.CharDataRecord.CurLevel < candidateRestriction.MinLevel || candidate.State.CharDataRecord.CurLevel > candidateRestriction.MaxLevel)
                            return false;
                    }
                }

                //======================================================================


                if (masterRestriction != null && isJoinRequest)
                {
                    if (chMemberCount >= masterRestriction.MaxChPartyMembers)
                        return false;

                    if (euMemberCount >= masterRestriction.MaxEuPartyMembers)
                        return false;

                    if (masterRestriction.OnlySameRace)
                    {
                        if (isCandidateEuro && chMemberCount > 0 && !isMasterEuro)
                            return false;

                        if (isCandidateChina && euMemberCount > 0 && isMasterEuro)
                            return false;
                    }


                    if (candidate.State.CharDataRecord != null)
                    {
                        if (candidate.State.CharDataRecord.CurLevel < masterRestriction.MinLevel || candidate.State.CharDataRecord.CurLevel > masterRestriction.MaxLevel)
                            return false;
                    }
                }
            }

            return true;
        }


        public static void ResetPartyMatchingIDs(int matchingID)
        {
            List<AgentSession> sessions = ServiceManager.GetAllAgentSessions();
            foreach(var session in sessions)
            {
                if(session.State.PartyMatchingID == matchingID)
                    session.State.PartyMatchingID = -1;
            }
        }
    }
}
