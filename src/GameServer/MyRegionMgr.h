#pragma once
#include "pch.h"

class CMyRegionMgr
{
public:
	void RessurectAllInRegion(WORD wRegionID);
};

extern CMyRegionMgr g_MyRegionMgr;