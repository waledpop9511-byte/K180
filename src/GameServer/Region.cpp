#include "pch.h"
#include "Region.h"
#include "ConfigMgr.h"
#include "../SilkCommonLib/RemodelUtility.h"

CRegion::FN_UPDATE_WEATHER CRegion::s_pfnUpdateWeather;
SRegionWeatherInfo CRegion::s_stStaticWeatherInfo;

#define REGION_UPDATE_WEATHER_FN_OFFSET		0x00538020

void CRegion::Initialize()
{
	s_pfnUpdateWeather = reinterpret_cast<FN_UPDATE_WEATHER>(REGION_UPDATE_WEATHER_FN_OFFSET);

	SMiscConfig* pstMiscCfg = CConfigMgr::GetMiscConfig();

	if (pstMiscCfg->bEnableStaticWeatherCond)
	{
		s_stStaticWeatherInfo.btWeatherType = (E_WEATHER_TYPE::Enum)pstMiscCfg->btStaticWeatherCondType;
		s_stStaticWeatherInfo.btIntensity = pstMiscCfg->btStaticWeatherCondIntensity;

		CRegion::EnableStaticWeather();
	}
}

//0x3027 
// Moonphase 0 - 30 USHORT
// Hour 0 - 23 BYTE
// Minute 0 - 59 BYTE

void* __fastcall CRegion::MyUpdateWeather(CRegion* pSelf, void* /* dummy edx*/, SRegionWeatherInfo* pstWeatherInfo)
{
	pstWeatherInfo->btWeatherType = s_stStaticWeatherInfo.btWeatherType;
	pstWeatherInfo->btIntensity = s_stStaticWeatherInfo.btIntensity;

	void* res = s_pfnUpdateWeather(pSelf, pstWeatherInfo);

	return res;
}

void CRegion::EnableStaticWeather()
{
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnUpdateWeather, CRegion::MyUpdateWeather);
	DetourTransactionCommit();
}