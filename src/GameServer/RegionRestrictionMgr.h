#pragma once
#include "pch.h"
#include "../SilkCommonLib/MemoryUtility.h"

#define __REGION_RESTRICTION_MGR_HIDE_NAME_REGION_LST		std::list<WORD>
#define __REGION_RESTRICTION_MGR_HIDE_NAME_REGION_LST_IT	__REGION_RESTRICTION_MGR_HIDE_NAME_REGION_LST::iterator

class IGObj;
class CGuild;
class CGObjPC;

class CRegionRestrictionMgr
{
private:
	typedef LPCSTR(__thiscall* FN_IGOBJ_GETCHARNAME)(IGObj* pObj);
	typedef std::string* (__thiscall* FN_CGOBJPC_GETGUILDNAME)(CGObjPC* pPC, std::string& result);

	static __REGION_RESTRICTION_MGR_HIDE_NAME_REGION_LST s_lstHideNameRegions;

	static FN_IGOBJ_GETCHARNAME s_pfnCGObjChar_GetCharName;
	static FN_IGOBJ_GETCHARNAME s_pfnCGObjCOS_Pet_GetCharName;
	static FN_CGOBJPC_GETGUILDNAME s_pfnCGObjPC_GetGuildName;

	static bool LoadHideNameRegions();

	//For both CGObjChar & CGObjCOS_Pet, just check ret addr.
	static LPCSTR __fastcall MyIGObj_GetCharName(IGObj* pObj, void* /* dummy edx */);
	static std::string* __fastcall MyCGObjPC_GetGuildName(CGObjPC* pPC, void* /* dummy edx */, std::string& result);

public:
	static bool Initialize();
	static void AddHideNameRegion(WORD wRegionID);
	static bool IsHideNameRegion(WORD wRegionID);
	static bool IsInHideNameRegion(IGObj* pPC);
};