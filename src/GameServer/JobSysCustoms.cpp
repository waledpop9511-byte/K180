#include "pch.h"
#include "JobSysCustoms.h"
#include "GObjPC.h"

typedef int(__fastcall* FN_GIVE_JOB_REWARD_TO_PARTY)(DWORD64& qwValue, CGObjPC* pPC, CParty* pParty, DWORD64 unk4);
FN_GIVE_JOB_REWARD_TO_PARTY pfnGiveJobRewardToParty = reinterpret_cast<FN_GIVE_JOB_REWARD_TO_PARTY>(0x005BD180);


typedef void(__stdcall* FN_GET_JOB_PARTY_MEMBERS_NEARBY)(CParty* pParty, int eJobType, CGObjPC* pPC, std::vector<CGObjPC*>& vResult);
FN_GET_JOB_PARTY_MEMBERS_NEARBY pfnJobGetPartyMembersNearby = reinterpret_cast<FN_GET_JOB_PARTY_MEMBERS_NEARBY>(0x005BCFF0);

int __fastcall MyGiveJobRewardToParty(DWORD64& qwValue, CGObjPC* pPC, CParty* pParty, DWORD64 unk4)
{
	//For test..

	std::vector<CGObjPC*> vNearbyTraders, vNearbyHunters, vNearbyThieves;

	pfnJobGetPartyMembersNearby(pParty, 1, pPC, vNearbyTraders);
	pfnJobGetPartyMembersNearby(pParty, 2, pPC, vNearbyHunters);
	pfnJobGetPartyMembersNearby(pParty, 3, pPC, vNearbyThieves);

	LOG_WRITE(LOG_NORMAL, "Nearby %d traders, %d hunters,  %d thieves", vNearbyTraders.size(), vNearbyHunters.size(), vNearbyThieves.size());

	return pfnGiveJobRewardToParty(qwValue, pPC, pParty, unk4);
}

void CJobSysCustoms::Initialize()
{
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)pfnGiveJobRewardToParty, MyGiveJobRewardToParty);
	DetourTransactionCommit();
}