#include "pch.h"
#include "GlobalDataManager.h"

#define FN_GET_GENERIC_OBJECT_DATA_BY_ID_FN_OFFSET	0x0093F710
#define FN_GET_LEVEL_DATA_FN_OFFSET					0x00937F20
#define FN_GET_EFFECT_BY_NAME_OFFSET				0x00A950A0


CGlobalDataManager::FN_GET_GENERIC_OBJECT_DATA_BY_ID CGlobalDataManager::s_pfnGetGenericObjectDataByID;
CGlobalDataManager::FN_GET_LEVELDATA CGlobalDataManager::s_pfnGetLevelData;

void CGlobalDataManager::Setup()
{
	s_pfnGetGenericObjectDataByID = reinterpret_cast<FN_GET_GENERIC_OBJECT_DATA_BY_ID>(
		FN_GET_GENERIC_OBJECT_DATA_BY_ID_FN_OFFSET
		);

	s_pfnGetLevelData = reinterpret_cast<FN_GET_LEVELDATA>(
		FN_GET_LEVEL_DATA_FN_OFFSET
		);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnGetGenericObjectDataByID, CGlobalDataManager::MyGetGenericObjectData);
	DetourTransactionCommit();
}

SGenericObjectData* CGlobalDataManager::GetGenericObjectDataByID(DWORD dwObjectID)
{
	SGenericObjectData* pData = NULL;
	try
	{
		pData = s_pfnGetGenericObjectDataByID(this, dwObjectID);
	}
	catch (...)
	{
		printf("exception on %s, object id %d\n", __FUNCTION__, dwObjectID);
	}
	return pData;
}

std::wstring CGlobalDataManager::GetObjectName(SGenericObjectData* pObject)
{
	w_string_last* sn_str = reinterpret_cast<w_string_last*>(((DWORD)pObject) + 0x60);
	w_string_last str = w_string_last(sn_str->c_str());
	auto objName = g_pTextStrMgr->GetString(str);
	return std::wstring(objName.c_str());
}

CLevelData* CGlobalDataManager::GetLevelData(int nLevel)
{
	return s_pfnGetLevelData(this, nLevel);
}

int CGlobalDataManager::GetEffectIdByName(const wchar_t* pwszName)
{
	return reinterpret_cast<int(__cdecl*)(const wchar_t*, DWORD)>(0x00A950A0)(pwszName, 0);
}

SGenericObjectData* __fastcall CGlobalDataManager::MyGetGenericObjectData(CGlobalDataManager* pSelf, void* /* dummy edx */, DWORD dwObjectID)
{
	SGenericObjectData* pData = NULL;

	try
	{
		pData = s_pfnGetGenericObjectDataByID(pSelf, dwObjectID);
	}
	catch (...)
	{
		printf("%s - exception (object id %d)\n", __FUNCTION__, dwObjectID);
	}

	return pData;
}