#pragma once
#include "pch.h"

struct E_WEATHER_TYPE
{
public:
	enum Enum : __int8
	{
		NONE = 1,
		RAIN = 2,
		SNOW = 3,
	};
};

#pragma pack(push, 1)
struct SRegionWeatherInfo 
{
public:
	E_WEATHER_TYPE::Enum btWeatherType;
	BYTE btIntensity;
};
#pragma pack(pop)

//CRegion : CBase
class CRegion
{
private:
	typedef void* (__thiscall* FN_UPDATE_WEATHER)(CRegion*, SRegionWeatherInfo* pstWeatherInfo);

	static FN_UPDATE_WEATHER s_pfnUpdateWeather;
	static SRegionWeatherInfo s_stStaticWeatherInfo;
	
	static void* __fastcall MyUpdateWeather(CRegion* pSelf, void* /* dummy edx*/, SRegionWeatherInfo* pstWeatherInfo);

	static void EnableStaticWeather();

public:
	static void Initialize();

};