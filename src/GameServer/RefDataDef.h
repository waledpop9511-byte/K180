#pragma once
#include "pch.h"

#pragma pack(push, 1)
struct __SLevelData
{
	//Don't ask me why level is 8 bytes..
	DWORD64 qwLevel;
	DWORD64 qwExp_C;
	int nExp_M;
	int nCost_M;
	int nCost_ST;
	int nJobExp_Trader;
	int nJobExp_Robber;
	int nJobExp_Hunter;
};
#pragma pack(pop)
