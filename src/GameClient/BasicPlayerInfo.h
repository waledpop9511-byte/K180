#pragma once
#include "pch.h"
#include "o_wstring.h"


class CBasicPlayerInfo
{
public:
	static std::wstring strName;
	static std::wstring strGuildName;
	static std::wstring strJobType;
	static uint32_t nGameID;
	static BYTE btJobType; //0 = thief 1 = trader 3  =hunter 4 = none
	static BYTE btLevel;
	static USHORT shRegionID;

	static void Update();
};