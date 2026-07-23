#pragma once
#include "pch.h"


class CICUser;
class CICharactor;
#define __HIDE_PLAYER_INFO_REGION_VEC		std::vector<WORD>
#define __HIDE_PLAYER_INFO_REGION_VEC_IT	__HIDE_PLAYER_INFO_REGION_VEC::iterator

class CHidePlayerInfo
{
private:
	typedef BYTE(__thiscall* FN_GET_JOB_STATE)(CICUser* pUser);
	typedef int(__thiscall* FN_SET_TARGET_WND)(void* pSelf, int nGID);
	typedef void* (__thiscall* FN_SETUP_TITLE)(CICharactor* pSelf, DWORD, DWORD);
	typedef void(__thiscall* FN_ON_SELECT_OBJ)(void* pSelf, void* pUnk);


	static FN_GET_JOB_STATE s_pfnGetJobState;
	static FN_SET_TARGET_WND s_pfnSetTargetWnd;
	static FN_SET_TARGET_WND s_pfnSetTargetWndForJob;

	static FN_SETUP_TITLE s_pfnSetupTitle;
	static FN_ON_SELECT_OBJ s_pfnOnSelectObj;

	static __HIDE_PLAYER_INFO_REGION_VEC s_vecHideInfoRegions;

	static int __fastcall MySetTargetWnd(void* pSelf, void* /* dummy edx */, int nGID);
	static int __fastcall MySetTargetWndJob(void* pSelf, void* /* dummy edx */, int nGID);
	static void* __fastcall MySetupTitle(CICharactor* pSelf, void* /* dummy edx */, DWORD a2, DWORD a3);
	static void __fastcall MyOnSelectObj(void* pSelf, void* /* dummy edx */, void* pUnk);

	static BYTE __fastcall MyCICUser_GetJobState(CICUser* pUser, void* /* dummy edx */);

	static bool IsInHideInfoRegion();
public:
	static bool __stdcall OnApplyHideName(CICUser* pUser);
	static void Initialize();

	static void AddRegion(WORD wRegionID);
	static void Clear();
};

#ifdef __DUMMY_HIDE_PLAYER_INFO_OLD__
class CICPlayer;
class CObjCharacter;

#define __HIDE_PLAYER_INFO_CHARNAME_CLOTH_ID_MAP		std::unordered_map<std::string, int>
#define __HIDE_PLAYER_INFO_CHARNAME_CLOTH_ID_MAP_IT		__HIDE_PLAYER_INFO_CHARNAME_CLOTH_ID_MAP::iterator

#define __HIDE_PLAYER_INFO_GID_CLOTH_ID_MAP				std::unordered_map<int, int>
#define __HIDE_PLAYER_INFO_GID_CLOTH_ID_MAP_IT			__HIDE_PLAYER_INFO_GID_CLOTH_ID_MAP::iterator

class CHidePlayerInfo
{
private:
	static __HIDE_PLAYER_INFO_CHARNAME_CLOTH_ID_MAP s_mapCharnameClothId;
	static __HIDE_PLAYER_INFO_GID_CLOTH_ID_MAP s_mapGidClothId;

	typedef int(__thiscall* FN_COBJCHARACTER_SETCLOTHID)(CObjCharacter* pCharacter, int nClothID);
	typedef int(__thiscall* FN_COBJCHARACTER_APPLY_CLOTH)(CObjCharacter*);

	typedef int(__fastcall* FN_APPLY_EVENT_WORLD_VISUALS_FIRST)(CICPlayer* pPlayer, int a2);

	typedef CICPlayer* (__cdecl* FN_FIND_CICPLAYER_BY_GID)(int nGameID);

	typedef int(__thiscall* FN_CICUSER_UNK)(CICPlayer* pPlayer);


	static FN_APPLY_EVENT_WORLD_VISUALS_FIRST s_pfnApplyEventworldVisualsFirst;
	static FN_COBJCHARACTER_SETCLOTHID s_pfnCObjCharacter_SetClothID;
	static FN_COBJCHARACTER_APPLY_CLOTH s_pfnCObjCharacter_Apply;
	static FN_FIND_CICPLAYER_BY_GID s_pfnFindCICPlayerByGameID;
	static FN_CICUSER_UNK s_pfnCICUser_Unk;

	static int __fastcall MyApplyEventWorldVisualsFirst(CICPlayer* pPlayer, int a2);
	static int __fastcall MyCObjCharacter_SetClothID(CObjCharacter* pChar, int nClothID);
	static int __fastcall MyCObjCharacter_ApplyCloth(CObjCharacter*);
	static int __fastcall MyCICUser_Unk(CICPlayer* pPlayer, void* /* dummy edx */);
	static BYTE __fastcall MyCICUser_GetJobState(CICUser* pUser, void* /* dummy edx */);

public:
	static void Setup();
	static void SetClothID(CICPlayer* pPlayer, int nID);
	static void SetTeamNumber(CICPlayer* pPlayer, int nTeamNumber);

	static void ApplyClothForPlayer(CICPlayer* pPlayer);

	static void SetCharClothByCharname(std::string strCharName, int nClothID);
	static void SetCharClothByGameID(int nGameID, int nClothID);

	//-1 if none
	static int GetCharClothID(std::string strCharName);
	static int GetCharClothID(int nGameID);

	static int GetPlayerGameID(CICPlayer* pPlayer);

	static void ResetClothData();

};
#endif