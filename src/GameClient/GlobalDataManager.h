#pragma once
#include "pch.h"
#include "n_string.h"
#include "TextStringManager.h"

#pragma pack(push, 1)
struct SGenericObjectData
{
	//Maybe, TID... didn't look into this
	DWORD dwUnknown1;
	DWORD dwRefObjID;
	char pad_to_rarity[152];
	uint8_t rarity;
};
#pragma pack(pop)

class CLevelData;

//todo: move somes stuff to .cpp
class CGlobalDataManager
{
private:
	typedef SGenericObjectData* (__thiscall* FN_GET_GENERIC_OBJECT_DATA_BY_ID)(CGlobalDataManager*, DWORD dwObjectID);
	typedef CLevelData* (__thiscall* FN_GET_LEVELDATA)(CGlobalDataManager*, int nLevel);

	static FN_GET_GENERIC_OBJECT_DATA_BY_ID s_pfnGetGenericObjectDataByID;
	static FN_GET_LEVELDATA s_pfnGetLevelData;

	static SGenericObjectData* __fastcall MyGetGenericObjectData(CGlobalDataManager* pSelf, void* /* dummy edx */, DWORD dwObjectID);
public:
	static void Setup();

	SGenericObjectData* GetGenericObjectDataByID(DWORD dwObjectID);
	std::wstring GetObjectName(SGenericObjectData* pObject);
	CLevelData* GetLevelData(int nLevel);
	int GetEffectIdByName(const wchar_t* pwszName);

};

#define g_CGlobalDataManager ((CGlobalDataManager*)0x00EEDF08)