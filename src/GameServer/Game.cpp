#include "pch.h"
#include "Game.h"
#include "ConfigMgr.h"

#define GET_OBJ_BY_ID_FN_OFFSET				0x00485D90
#define GET_PLAYER_BY_CHARNAME_FN_OFFSET	0x00485E20

#define STATIC_WEATHER_HOOK_INSTALL_OFFSET	0x00427812
//To GetTickCount on the bottom of fn.
#define STATIC_WEATHER_HOOK_JMPBACK_OFFSET	0x0042785F

#define GET_OBJ_BY_JID_FN_OFFSET			0x00403970

CGame::FN_GET_OBJ_BY_GAME_ID CGame::s_pfnGetObjByGameID;
CGame::FN_GET_PLAYER_BY_CHARNAME CGame::s_pfnGetPlayerByCharname;

#pragma pack(push, 1)
struct SStaticWeatherInfo
{
public:
	WORD wMoonPhase;
	BYTE btHour;
	BYTE btMinute;
} stMyStaticWeatherInfo;
#pragma pack(pop)

__declspec(naked) void MyOnUpdateGameCelestialWeatherInfo()
{
	//EAX used as temporal register to store values we will codecave.
	__asm push eax;

	__asm movzx eax, stMyStaticWeatherInfo.wMoonPhase;
	__asm mov word ptr[edi + 0x10], ax;
	__asm movzx eax, stMyStaticWeatherInfo.btHour;
	__asm mov byte ptr[edi + 0x12], al;
	__asm movzx eax, stMyStaticWeatherInfo.btMinute;
	__asm mov byte ptr[edi + 0x13], al;
	
	__asm pop eax;

	//It's ok to move the ret addr to eax, since it will be overwriten by GetTickCount anyways.
	__asm mov eax, STATIC_WEATHER_HOOK_JMPBACK_OFFSET;
	__asm jmp eax;
}

void CGame::Initialize()
{
	s_pfnGetObjByGameID = reinterpret_cast<FN_GET_OBJ_BY_GAME_ID>(
		GET_OBJ_BY_ID_FN_OFFSET
		);

	s_pfnGetPlayerByCharname = reinterpret_cast<FN_GET_PLAYER_BY_CHARNAME>(
		GET_PLAYER_BY_CHARNAME_FN_OFFSET
		);

	SMiscConfig* pstMiscCfg = CConfigMgr::GetMiscConfig();

	if (pstMiscCfg->bEnableStaticWeatherTime)
	{
		stMyStaticWeatherInfo.wMoonPhase = pstMiscCfg->wStaticWeatherTimeMoonPhase;
		stMyStaticWeatherInfo.btHour = pstMiscCfg->btStaticWeatherTimeHour;
		stMyStaticWeatherInfo.btMinute = pstMiscCfg->btStaticWeatherTimeMinute;

		CGame::EnableStaticWeather();
	}
}

IGObj* CGame::GetObjByGameID(DWORD dwObjID)
{
	return s_pfnGetObjByGameID(dwObjID);
}

CGObjPC* CGame::GetPlayerByCharName(const char* szCharName)
{
	return s_pfnGetPlayerByCharname(szCharName);
}

void CGame::EnableStaticWeather()
{
	//Nop for extra 1 instruction just so disasm doesent fail.
	CMemoryUtility::Nop(STATIC_WEATHER_HOOK_INSTALL_OFFSET, 6);

	CMemoryUtility::SetupHook(E_MEMUTUL_HOOK_TYPE::LONG_JUMP, 
		(uintptr_t)(STATIC_WEATHER_HOOK_INSTALL_OFFSET), (uintptr_t)MyOnUpdateGameCelestialWeatherInfo);
}

IGObj* CGame::GetObjByJID(DWORD dwJID)
{
	IGObj* pRes = NULL;

	//addr of collection instance
	//adding ptrs here (but used as simple addr for 'collection' instance in CGame
	void* addr = g_pCGame + 0x2290;
	DWORD dwCallAddr = GET_OBJ_BY_JID_FN_OFFSET;

	__asm pushad;
	__asm pushfd;

	__asm push dwJID;
	__asm mov eax, addr;
	__asm call dwCallAddr;
	__asm mov pRes, eax;

	__asm popfd;
	__asm popad;

	return pRes;
}