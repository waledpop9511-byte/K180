#pragma once
#include "pch.h"

class CRTGeometry;
class CMsgStreamBuffer;
class CObjCharacter; // CCObjCharacter : CCObjAnimation, CICPlayer + 0x9C (RT dynamic cast but dont care)
class CICPlayer;
class CIGIDObject;

#define __INDEV_HIDE_CLOTHES_REGION_IDS_LST		std::list<__int16>
#define __INDEV_HIDE_CLOTHES_REGION_ID_LST_IT	__INDEV_HIDE_CLOTHES_REGION_IDS_LST::iterator

class CInDev
{
private:
	typedef void* (__thiscall* FN_CRTGEOMETRY_FN1_UNK)(CRTGeometry* pSelf, int a2);
	typedef double(__thiscall* FN_CCOMPOUNDOBJ_FUNC_14)(void* pSelf, int a2, int a3, float a4);
	typedef size_t(__thiscall* FN_CMSGSTREAMBUFFER_READ)(CMsgStreamBuffer*, void* dest, size_t count);
	typedef BOOL(__thiscall* FN_SETOPTIMIZECLOTH)(CObjCharacter*, int nClothID);
	typedef void(__thiscall* FN_SETOPTIMIZECLOTH_APPLY)(CObjCharacter*);
	typedef void*(__stdcall* FN_ON_SPAWN_REFRESH)(void* pSelf);
	typedef CICPlayer* (__cdecl* FN_GET_CICPLAYER_BY_GID)(DWORD dwGameID);
	typedef void* (__stdcall* FN_PROCESS_ITEM_EQUIP_UNEQUIP_EFFECT)(CMsgStreamBuffer* pMsg);
	//10.08.2021 update
	typedef int(__cdecl* FN_UI_DISPATCH_COMMAND_RELATED)(int a1, int a2, int a3, void* pfn, int a5, int a6, int a7, DWORD* a8, int a9);
	typedef void(__thiscall* FN_UI_DISPATCH_ACTION_BUTTON_PRESS)(void* _ecx, int a2, unsigned int a3);


	static FN_CRTGEOMETRY_FN1_UNK s_pfnCRTGeometry_Fn1_Unk;
	static FN_CCOMPOUNDOBJ_FUNC_14 s_pfnCCompoundObj_Fn14_Unk;
	static FN_CMSGSTREAMBUFFER_READ s_pfnCMsgStreamBuffer_Read;
	static FN_SETOPTIMIZECLOTH s_pfnSetOptimizeCloth;
	static FN_SETOPTIMIZECLOTH_APPLY s_pfnSetOptimizeClothApply;
	static FN_GET_CICPLAYER_BY_GID s_pfnGetCICPlayerByGameID;
	static FN_ON_SPAWN_REFRESH s_pfnOnSpawnRefresh;
	static FN_PROCESS_ITEM_EQUIP_UNEQUIP_EFFECT s_pfnProcessItemEquipEffect;
	static FN_PROCESS_ITEM_EQUIP_UNEQUIP_EFFECT s_pfnProcessItemUnquipEffect;
	static __INDEV_HIDE_CLOTHES_REGION_IDS_LST s_lstHideClothesRegionIDs;
	static FN_UI_DISPATCH_COMMAND_RELATED s_pfnUiDispatchCommand;
	static FN_UI_DISPATCH_ACTION_BUTTON_PRESS s_pfnUiDispatchActionCommand;

	//IDirect3DTexture9? compound object related.
	static void* __fastcall MyCRTGeometry_Fn1_Unk(CRTGeometry* pSelf, void* /* dummy edx*/, int a2);
	static double __fastcall MyCCompoundObj_Fn14_Unk(void* pSelf, void* /* dummy edx */, int a2, int a3, float a4);
	static size_t _fastcall MyCMsgStreamBuffer_Read(CMsgStreamBuffer* pMsg, void* /* dummy edx */, void* dest, size_t count);
	static void* __stdcall MyOnSpawnRefresh(void* pSelf);
	static void* __stdcall MyOnProcessItemEquipEffect(CMsgStreamBuffer* pMsg);
	static void* __stdcall MyOnProcessItemUnequipEffect(CMsgStreamBuffer* pMsg);
	static int __cdecl MyUiDispatchCommand(int a1, int a2, int a3, void* pfn, int a5, int a6, int a7, DWORD* a8, int a9);
	static void __fastcall MyUiDispatchActionCommand(void* _ecx, void* /* dummy edx */, int a2, unsigned int a3);
	static bool IsHideClothesRegion(__int16 id);

	
public:

	static void Setup();
	static void SetOptimizeCloth(int nClothID);
	static void SetOptimizeCloth(CICPlayer* pPlayer, int nClothID);
	static CICPlayer* GetPlayerByGameID(DWORD dwGameID);
	static __int16 GetCurRegionID();
	static void ClearHideClothesRegions();
	static void AddHideClothesRegion(__int16 id);
	static void ApplyHideNameClothes(CICPlayer* pObj);
};