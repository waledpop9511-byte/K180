#pragma once
#include "pch.h"

class CICPlayer;
class CGlobalDataManager;

class CFortressCustoms
{
private:
	typedef BOOL(__fastcall* FN_CICPLAYER_IS_IN_FORTRESS)(CICPlayer* pPlayer, int a2);
	typedef void*(__thiscall* FN_CICPLAYER_MAYBE_GET_GUILD_INFO)(CICPlayer* pPlayer);
	typedef bool(__thiscall* FN_GDM_IS_FORTRESS_PERIOD)(CGlobalDataManager* pGDM, int a2);

	static FN_CICPLAYER_IS_IN_FORTRESS s_pfnCICPlayer_IsInFortress;
	static FN_CICPLAYER_MAYBE_GET_GUILD_INFO s_pfnCICPlayer_MaybeGetGuildInfo;
	static FN_GDM_IS_FORTRESS_PERIOD s_pfnGDM_IsFortressPeriod;

	static BOOL __fastcall MyCICPlayer_IsInFortress(CICPlayer* pPlayer, int a2);
	static void* __fastcall MyCICPlayer_MaybeGetGuildInfo(CICPlayer* pPlayer, void* /* dummy edx */);
	static bool __fastcall MyGDM_IsFortressPeriod(CGlobalDataManager* pGDM, void* /* dummy edx */, int a2);

public:
	static void Setup();
};