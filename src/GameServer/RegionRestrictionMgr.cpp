#include "pch.h"
#include "RegionRestrictionMgr.h"
#include "GObjPC.h"
#include "ConfigMgr.h"
#include "DbMgr.h"
#include "../SilkCommonLib/MemoryUtility.h"

__REGION_RESTRICTION_MGR_HIDE_NAME_REGION_LST CRegionRestrictionMgr::s_lstHideNameRegions;
CRegionRestrictionMgr::FN_IGOBJ_GETCHARNAME CRegionRestrictionMgr::s_pfnCGObjChar_GetCharName;
CRegionRestrictionMgr::FN_IGOBJ_GETCHARNAME CRegionRestrictionMgr::s_pfnCGObjCOS_Pet_GetCharName;
CRegionRestrictionMgr::FN_CGOBJPC_GETGUILDNAME CRegionRestrictionMgr::s_pfnCGObjPC_GetGuildName;
LPCSTR lpszFakeCharName = "Player";

#define CGOBJCHAR_GETCHARNAME_FN_OFFSET		0x004A66D0
#define CGOBJCOS_PET_GETCHARNAME_FN_OFFSET	0x004D4820
#define CGOBJPC_GETGUILDNAME_FN_OFFSET		0x004EA640

bool CRegionRestrictionMgr::Initialize()
{
	if (!CConfigMgr::GetRegionRestrictionConfig()->bEnableHideNameRegions)
		return true;

	s_pfnCGObjChar_GetCharName = reinterpret_cast<FN_IGOBJ_GETCHARNAME>(CGOBJCHAR_GETCHARNAME_FN_OFFSET);
	s_pfnCGObjCOS_Pet_GetCharName = reinterpret_cast<FN_IGOBJ_GETCHARNAME>(CGOBJCOS_PET_GETCHARNAME_FN_OFFSET);
	s_pfnCGObjPC_GetGuildName = reinterpret_cast<FN_CGOBJPC_GETGUILDNAME>(CGOBJPC_GETGUILDNAME_FN_OFFSET);

	/*
	DetourTransactionBegin();

	DetourAttach(&(PVOID&)s_pfnCGObjChar_GetCharName, CRegionRestrictionMgr::MyIGObj_GetCharName);
	DetourAttach(&(PVOID&)s_pfnCGObjCOS_Pet_GetCharName, CRegionRestrictionMgr::MyIGObj_GetCharName);
	DetourAttach(&(PVOID&)s_pfnCGObjPC_GetGuildName, CRegionRestrictionMgr::MyCGObjPC_GetGuildName);

	DetourTransactionCommit();
	*/
	return LoadHideNameRegions();
}


bool CRegionRestrictionMgr::LoadHideNameRegions()
{
	CRegionRestrictionDBSet* pDbSet = CDbMgr::GetRegionRestrictionDbSet();

	__DBSET_HIDE_NAME_REGION_DB_RECORD_LST lstRecords;

	if (!pDbSet->GetHideNameRegionRecords(lstRecords))
		return false;

	__DBSET_HIDE_NAME_REGION_DB_RECORD_LST_IT itCur = lstRecords.begin();
	__DBSET_HIDE_NAME_REGION_DB_RECORD_LST_IT itEnd = lstRecords.end();

	for (; itCur != itEnd; itCur++)
	{
		SHideNameRegionDbRecord record = (SHideNameRegionDbRecord)(*itCur);
		AddHideNameRegion(record.wRegionID);

		LOG_WRITE(LOG_NORMAL, "%s - Load hide name region id %d", __FUNCTION__, record.wRegionID);
	}

	return true;
}

void CRegionRestrictionMgr::AddHideNameRegion(WORD wRegionID)
{
	s_lstHideNameRegions.push_back(wRegionID);
}

bool CRegionRestrictionMgr::IsHideNameRegion(WORD wRegionID)
{
	__REGION_RESTRICTION_MGR_HIDE_NAME_REGION_LST_IT begin = s_lstHideNameRegions.begin();
	__REGION_RESTRICTION_MGR_HIDE_NAME_REGION_LST_IT end = s_lstHideNameRegions.end();

	return std::find(begin, end, wRegionID) != end;
}

bool CRegionRestrictionMgr::IsInHideNameRegion(IGObj* pObj)
{
	if (pObj == NULL)
		return false;

	if (pObj->GetInstance() == NULL)
		return false;

	SPosInfo posInfo;
	pObj->GetPosInfo(posInfo);

	return CRegionRestrictionMgr::IsHideNameRegion(posInfo.wRegionID);
}


LPCSTR __fastcall CRegionRestrictionMgr::MyIGObj_GetCharName(IGObj* pObj, void* /* dummy edx */)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	LOG_WRITE(LOG_WARNING, "%s entered, pObj = 0x%x, ret addr = 0x%x, IsPC = %s, IsPet = %s",
		__FUNCTION__, pObj, dwRetAddr, pObj->IsPC() ? "yes" : "no", pObj->IsPet() ? "yes" : "no"
	);
	if (pObj->IsPC())
	{
		//...
		return s_pfnCGObjChar_GetCharName(pObj);
	}

	if (pObj->IsPet())
	{
		//...
		return s_pfnCGObjCOS_Pet_GetCharName(pObj);
	}
}

std::string* __fastcall CRegionRestrictionMgr::MyCGObjPC_GetGuildName(CGObjPC* pPC, void* /* dummy edx */, std::string& result)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	std::string* pStrRes = s_pfnCGObjPC_GetGuildName(pPC, result);

	if (pStrRes != NULL)
	{
		LOG_WRITE(LOG_WARNING, "%s entered, pStrRes = 0x%x, name (ptr) = %s, name (res) = %s", __FUNCTION__, pStrRes, pStrRes->c_str(), result.c_str());
		return pStrRes;
	}

	LOG_WRITE(LOG_WARNING, "%s entered, but pRes (guild) == NULL", __FUNCTION__);

	return pStrRes;
}