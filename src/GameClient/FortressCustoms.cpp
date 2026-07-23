#include "pch.h"
#include "FortressCustoms.h"
#include "RemodelUtility.h"

CFortressCustoms::FN_CICPLAYER_IS_IN_FORTRESS CFortressCustoms::s_pfnCICPlayer_IsInFortress;
CFortressCustoms::FN_CICPLAYER_MAYBE_GET_GUILD_INFO CFortressCustoms::s_pfnCICPlayer_MaybeGetGuildInfo;
CFortressCustoms::FN_GDM_IS_FORTRESS_PERIOD CFortressCustoms::s_pfnGDM_IsFortressPeriod;

#define FN_CICPLAYER_IS_IN_FORTRESS_OFFSET			0x009D68F0
#define FN_CICPLAYER_GET_GUILD_INFO_MAYBE_OFFSET	0x009D80F0
#define FN_GDM_IS_FORTRESS_PERIOD_OFFSET			0x00939A60

void CFortressCustoms::Setup()
{
	s_pfnCICPlayer_IsInFortress = reinterpret_cast<FN_CICPLAYER_IS_IN_FORTRESS>(
		FN_CICPLAYER_IS_IN_FORTRESS_OFFSET
		);

	s_pfnCICPlayer_MaybeGetGuildInfo = reinterpret_cast<FN_CICPLAYER_MAYBE_GET_GUILD_INFO>(
		FN_CICPLAYER_GET_GUILD_INFO_MAYBE_OFFSET
		);

	s_pfnGDM_IsFortressPeriod = reinterpret_cast<FN_GDM_IS_FORTRESS_PERIOD>(
		FN_GDM_IS_FORTRESS_PERIOD_OFFSET
		);


	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCICPlayer_IsInFortress, CFortressCustoms::MyCICPlayer_IsInFortress);
	DetourAttach(&(PVOID&)s_pfnGDM_IsFortressPeriod, CFortressCustoms::MyGDM_IsFortressPeriod);

	//DetourAttach(&(PVOID&)s_pfnCICPlayer_MaybeGetGuildInfo, CFortressCustoms::MyCICPlayer_MaybeGetGuildInfo);
	DetourTransactionCommit();
}

BOOL __fastcall CFortressCustoms::MyCICPlayer_IsInFortress(CICPlayer* pPlayer, int a2)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	if (dwRetAddr == 0x9dedec || dwRetAddr == 0x9d6cd8 || dwRetAddr == 0x9cfe31 || dwRetAddr == 0x8bbbfa)
		return s_pfnCICPlayer_IsInFortress(pPlayer, a2);

	printf("%s - ret addr 0x%x\n", __FUNCTION__, dwRetAddr);

	//Hover
	if (dwRetAddr == 0x680780)
	{
		printf("%s - override 0x%x click\n", __FUNCTION__, dwRetAddr);
		return TRUE;
	}

	//Press
	if (dwRetAddr == 0x00674C1F)
	{
		printf("%s - override 0x%x click\n", __FUNCTION__, dwRetAddr);
		return TRUE;
	}

	return s_pfnCICPlayer_IsInFortress(pPlayer, a2);
}

void* __fastcall CFortressCustoms::MyCICPlayer_MaybeGetGuildInfo(CICPlayer* pPlayer, void* /* dummy edx */)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
	printf("%s - ret addr 0x%x\n", __FUNCTION__, dwRetAddr);


	if (dwRetAddr == 0x00674C2E)
	{
		printf("%s - ret addr match, what to do?\n", __FUNCTION__);
	}
	return s_pfnCICPlayer_MaybeGetGuildInfo(pPlayer);
}

bool __fastcall CFortressCustoms::MyGDM_IsFortressPeriod(CGlobalDataManager* pGDM, void* /* dummy edx*/, int a2)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	if (dwRetAddr == 0x9df158 || dwRetAddr == 0x9dee12 || dwRetAddr == 0x9d6ce3 || dwRetAddr == 0x9cfe3c)
		return s_pfnGDM_IsFortressPeriod(pGDM, a2);

	//Hover
	if (dwRetAddr == 0x680882)
	{
		printf("%s override fortress period, on hover\n", __FUNCTION__);
		return true;
	}
	//Click
	if (dwRetAddr == 0x6756e1)
	{
		printf("%s override fortress period, on click\n", __FUNCTION__);
		return true;
	}

	printf("%s - ret addr 0x%x\n", __FUNCTION__, dwRetAddr);

	return s_pfnGDM_IsFortressPeriod(pGDM, a2);
}