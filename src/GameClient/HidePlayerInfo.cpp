#include "pch.h"
#include "HidePlayerInfo.h"
#include "MemoryUtility.h"
#include "ICPlayer.h"
#include "RemodelUtility.h"

class CGFontTexture;

#define GET_CHARACTOR_NAME_TEXTURE(ptr) \
	(CGFontTexture*)(MEMUTIL_ADD_PTR(ptr, 0x12C))

#define GET_CHARACTOR_TITLE_TEXTURE(ptr) \
	(CGFontTexture*)(MEMUTIL_ADD_PTR(ptr, 0x1B0))

#define GET_CHARACTOR_TITLE_STR(ptr) \
	(w_string_last*)(MEMUTIL_ADD_PTR(ptr, 0x194))

__HIDE_PLAYER_INFO_REGION_VEC CHidePlayerInfo::s_vecHideInfoRegions;

CHidePlayerInfo::FN_GET_JOB_STATE CHidePlayerInfo::s_pfnGetJobState;
CHidePlayerInfo::FN_SET_TARGET_WND CHidePlayerInfo::s_pfnSetTargetWnd;
CHidePlayerInfo::FN_SET_TARGET_WND CHidePlayerInfo::s_pfnSetTargetWndForJob;
CHidePlayerInfo::FN_SETUP_TITLE CHidePlayerInfo::s_pfnSetupTitle;
CHidePlayerInfo::FN_ON_SELECT_OBJ CHidePlayerInfo::s_pfnOnSelectObj;

#define FN_GET_JOB_STATE_OFFSET			0x009C7A60
#define FN_SET_TARGET_WND_OFFSET		0x0069B0D0
#define FN_SET_TARGET_WND_JOB_OFFSET	0x0069AC90
#define FN_SETUP_TITLE_OFFSET			0x009C28A0
#define FN_ON_SELECT_OBJ_OFFSET			0x00777D10


BYTE __fastcall CHidePlayerInfo::MyCICUser_GetJobState(CICUser* pUser, void*)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	if (dwRetAddr == 0x009DF09B || dwRetAddr == 0x009DEC35)
	{
		if (CHidePlayerInfo::OnApplyHideName(pUser))
			return 3;
	}

	return s_pfnGetJobState(pUser);
}

void CHidePlayerInfo::Initialize()
{
	s_pfnGetJobState = reinterpret_cast<FN_GET_JOB_STATE>(FN_GET_JOB_STATE_OFFSET);
	//s_pfnSetTargetWnd = reinterpret_cast<FN_SET_TARGET_WND>(FN_SET_TARGET_WND_OFFSET);
	//s_pfnSetTargetWndForJob = reinterpret_cast<FN_SET_TARGET_WND>(FN_SET_TARGET_WND_JOB_OFFSET);
	//s_pfnSetupTitle = reinterpret_cast<FN_SETUP_TITLE>(FN_SETUP_TITLE_OFFSET);
	//s_pfnOnSelectObj = reinterpret_cast<FN_ON_SELECT_OBJ>(FN_ON_SELECT_OBJ_OFFSET);

	//MEMUTIL_NOP(FN_GET_JOB_STATE_OFFSET, 6);
	//MEMUTIL_SETUP_HOOK(E_MEMUTIL_HOOK_TYPE::LONG_JUMP, (uintptr_t)FN_GET_JOB_STATE_OFFSET, (uintptr_t)IL_OnGetJobState);


	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnGetJobState, MyCICUser_GetJobState);
	DetourTransactionCommit();

	//DetourTransactionBegin();
	//DetourAttach(&(PVOID&)s_pfnSetTargetWnd, CHidePlayerInfo::MySetTargetWnd);
	//DetourAttach(&(PVOID&)s_pfnSetTargetWndForJob, CHidePlayerInfo::MySetTargetWndJob);
	//DetourAttach(&(PVOID&)s_pfnSetupTitle, CHidePlayerInfo::MySetupTitle);
	//DetourAttach(&(PVOID&)s_pfnOnSelectObj, CHidePlayerInfo::MyOnSelectObj);
	//DetourTransactionCommit();

	/*
	DWORD oldProtect = 0;
	VirtualProtect((LPVOID)FN_SET_TARGET_WND_OFFSET, 100, PAGE_EXECUTE_READWRITE, &oldProtect);
	VirtualProtect((LPVOID)FN_SET_TARGET_WND_JOB_OFFSET, 100, PAGE_EXECUTE_READWRITE, &oldProtect);
	VirtualProtect((LPVOID)FN_SETUP_TITLE_OFFSET, 100, PAGE_EXECUTE_READWRITE, &oldProtect);
	VirtualProtect((LPVOID)FN_ON_SELECT_OBJ_OFFSET, 100, PAGE_EXECUTE_READWRITE, &oldProtect);
	*/
}

int __fastcall CHidePlayerInfo::MySetTargetWnd(void* pSelf, void* /* dummy edx */, int nGID)
{
	CICPlayer* pTarget = CICPlayer::GetPlayerByGameID(nGID);

	if (pTarget == NULL)
		return s_pfnSetTargetWnd(pSelf, nGID);

	if (!IS_USER(pTarget))
		return s_pfnSetTargetWnd(pSelf, nGID);

	//Not sure if can select itself, but why not to check?
	if (pTarget == pSelf)
		return s_pfnSetTargetWnd(pSelf, nGID);

	//Hide
	if (CHidePlayerInfo::IsInHideInfoRegion())
		return NULL;

	return s_pfnSetTargetWnd(pSelf, nGID);
}

int __fastcall CHidePlayerInfo::MySetTargetWndJob(void* pSelf, void* /* dummy edx */, int nGID)
{
	CICPlayer* pTarget = CICPlayer::GetPlayerByGameID(nGID);

	if (pTarget == NULL)
		return s_pfnSetTargetWndForJob(pSelf, nGID);

	if (!IS_USER(pTarget))
		return s_pfnSetTargetWndForJob(pSelf, nGID);

	//Not sure if can select itself, but why not to check?
	if (pTarget == pSelf)
		return s_pfnSetTargetWndForJob(pSelf, nGID);

	//Hide
	if (CHidePlayerInfo::IsInHideInfoRegion())
		return NULL;

	return s_pfnSetTargetWndForJob(pSelf, nGID);
}

void* __fastcall CHidePlayerInfo::MySetupTitle(CICharactor* pSelf, void* /* dummy edx */, DWORD a2, DWORD a3)
{
	if (!IS_USER(pSelf))
		return s_pfnSetupTitle(pSelf, a2, a3);

	if (pSelf == (CICharactor*)g_pCICPlayer)
		return s_pfnSetupTitle(pSelf, a2, a3);

	if (CHidePlayerInfo::IsInHideInfoRegion())
		return NULL;

	return s_pfnSetupTitle(pSelf, a2, a3);
}

void __fastcall CHidePlayerInfo::MyOnSelectObj(void* pSelf, void* /* dummy edx */, void* pUnk)
{
	void* pSelected = g_pCICPlayer->GetSelectedObject();
	
	if (pSelected == NULL)
		return s_pfnOnSelectObj(pSelf, pUnk);

	if (!IS_USER(pSelected))
		return s_pfnOnSelectObj(pSelf, pUnk);

	if (pSelf == g_pCICPlayer)
		return s_pfnOnSelectObj(pSelf, pUnk);

	if (CHidePlayerInfo::IsInHideInfoRegion())
		return;

	return s_pfnOnSelectObj(pSelf, pUnk);
}

bool CHidePlayerInfo::IsInHideInfoRegion()
{
	__HIDE_PLAYER_INFO_REGION_VEC_IT it = std::find(
		s_vecHideInfoRegions.begin(), s_vecHideInfoRegions.end(),
		g_pCICPlayer->GetRegionID()
	);

	return it != s_vecHideInfoRegions.end();
}

w_string_last strEmpty(L"");

bool __stdcall CHidePlayerInfo::OnApplyHideName(CICUser* pUser)
{
	if (!IS_USER(pUser))
		return false;

	//printf("Ret addr = 0x%x\n", dwRetAddr);

	//if (pUser == (CICUser*)g_pCICPlayer)
	//	return false;

	try
	{
		CICPlayer* pPlayer = (CICPlayer*)pUser;

		bool bIsHideOnPet =
			pPlayer->GetRideCosGameID() != 0 &&
			pPlayer->GetJobType() == 4 &&
			pPlayer->GetCharName().length() > 0;

		bool bIsHideOnRegion = CHidePlayerInfo::IsInHideInfoRegion();

		if (bIsHideOnPet || bIsHideOnRegion)
		{
			CGFontTexture* pNameTexture = GET_CHARACTOR_NAME_TEXTURE(pUser);
			CGFontTexture* pTitleTexture = GET_CHARACTOR_TITLE_TEXTURE(pUser);

			reinterpret_cast<void(__thiscall*)(CGFontTexture*, w_string_last * str)>(0x008B3B60)(pNameTexture, &strEmpty);
			reinterpret_cast<void(__thiscall*)(CGFontTexture*, w_string_last * str)>(0x008B3B60)(pTitleTexture, &strEmpty);

			return true;
		}
		else
		{
			CGFontTexture* pNameTexture = GET_CHARACTOR_NAME_TEXTURE(pUser);
			CGFontTexture* pTitleTexture = GET_CHARACTOR_TITLE_TEXTURE(pUser);

			w_string_last* strOldName = (w_string_last*)MEMUTIL_ADD_PTR(pUser, 0x110);
			//w_string_last strOldName(((CICPlayer*)pUser)->GetCharName().c_str());
			w_string_last* strOldTitle = GET_CHARACTOR_TITLE_STR(pUser);

			reinterpret_cast<void(__thiscall*)(CGFontTexture*, w_string_last * str)>(0x008B3B60)(pNameTexture, strOldName);
			reinterpret_cast<void(__thiscall*)(CGFontTexture*, w_string_last * str)>(0x008B3B60)(pTitleTexture, strOldTitle);

			return false;
		}
	}
	catch (...)
	{
		printf("exception on %s\n", __FUNCTION__);
	}

	return false;
}

void CHidePlayerInfo::AddRegion(WORD wRegionID)
{
	s_vecHideInfoRegions.push_back(wRegionID);
}

void CHidePlayerInfo::Clear()
{
	s_vecHideInfoRegions.clear();
}



//=============================================================================
#if 1 == 0

#include "MemoryUtility.h"
#include "RefDataManager.h"
#include "PartyCustoms.h"
#include "o_wstring.h"
#include "ICPlayer.h"

#define APPLY_EVENT_WORLD_VISUALS_FIRST_FN_OFFSET		0x009DB840
#define COBJCHARACTER_SETCLOTH_ID_FN_OFFSET				0x00A60F90
#define COBJCHARACTER_APPLY_CLOTH_FN_OFFSET				0x00A61C60
#define FIND_CICPLAYER_BY_GAME_ID_FN_OFFSET				0x009C3220

CHidePlayerInfo::FN_APPLY_EVENT_WORLD_VISUALS_FIRST CHidePlayerInfo::s_pfnApplyEventworldVisualsFirst;
CHidePlayerInfo::FN_COBJCHARACTER_SETCLOTHID CHidePlayerInfo::s_pfnCObjCharacter_SetClothID;
CHidePlayerInfo::FN_COBJCHARACTER_APPLY_CLOTH CHidePlayerInfo::s_pfnCObjCharacter_Apply;
CHidePlayerInfo::FN_FIND_CICPLAYER_BY_GID CHidePlayerInfo::s_pfnFindCICPlayerByGameID;
CHidePlayerInfo::FN_CICUSER_UNK CHidePlayerInfo::s_pfnCICUser_Unk;

__HIDE_PLAYER_INFO_CHARNAME_CLOTH_ID_MAP CHidePlayerInfo::s_mapCharnameClothId;
__HIDE_PLAYER_INFO_GID_CLOTH_ID_MAP CHidePlayerInfo::s_mapGidClothId;

int __fastcall CHidePlayerInfo::MyApplyEventWorldVisualsFirst(CICPlayer* pPlayer, int a2)
{
	int nRes = s_pfnApplyEventworldVisualsFirst(pPlayer, a2);
	CHidePlayerInfo::ApplyClothForPlayer(pPlayer);
	return nRes;
}

void CHidePlayerInfo::ApplyClothForPlayer(CICPlayer* pPlayer)
{
	if (pPlayer == NULL)
		return;

	std::wstring strTmpName = pPlayer->GetCharName();
	std::string strCharName(strTmpName.begin(), strTmpName.end());

	//By charname
	int nClothID = CHidePlayerInfo::GetCharClothID(strCharName);
	BYTE nCurClothID = pPlayer->GetClothID();

	//printf("Cur cloth %d\n", nCurClothID);
	//By GameID

	if (nClothID == -1 || nClothID == 255 || nClothID > 4 || nClothID == 0)
	{
		CHidePlayerInfo::SetClothID(pPlayer, -1);
		return;
	}

	if (nClothID != nCurClothID)
	{
		printf("setting cloth %d -> %d\n", nCurClothID, nClothID);
		CHidePlayerInfo::SetClothID(pPlayer, nClothID);
	}
}

int __fastcall CHidePlayerInfo::MyCObjCharacter_SetClothID(CObjCharacter* pChar, int nClothID)
{
	return s_pfnCObjCharacter_SetClothID(pChar, nClothID);
}

int __fastcall CHidePlayerInfo::MyCObjCharacter_ApplyCloth(CObjCharacter* pChar)
{
	CICPlayer* pPlayer = MEMUTIL_READ_BY_PTR_OFFSET(pChar, 0x34, CICPlayer*);
	CHidePlayerInfo::ApplyClothForPlayer(pPlayer);
	return s_pfnCObjCharacter_Apply(pChar);
}

void CHidePlayerInfo::SetClothID(CICPlayer* pPlayer, int nID)
{
	CObjCharacter* pChar = MEMUTIL_READ_BY_PTR_OFFSET(pPlayer, 0x9C, CObjCharacter*);
	s_pfnCObjCharacter_SetClothID(pChar, nID);
	s_pfnCObjCharacter_Apply(pChar);
}

void CHidePlayerInfo::SetTeamNumber(CICPlayer* pPlayer, int nTeamNumber)
{
	MEMUTIL_WRITE_BY_PTR_OFFSET(pPlayer, 0x81D, int, nTeamNumber);
}

void CHidePlayerInfo::Setup()
{
	s_pfnApplyEventworldVisualsFirst = reinterpret_cast<FN_APPLY_EVENT_WORLD_VISUALS_FIRST>(APPLY_EVENT_WORLD_VISUALS_FIRST_FN_OFFSET);
	s_pfnCObjCharacter_SetClothID = reinterpret_cast<FN_COBJCHARACTER_SETCLOTHID>(COBJCHARACTER_SETCLOTH_ID_FN_OFFSET);
	s_pfnCObjCharacter_Apply = reinterpret_cast<FN_COBJCHARACTER_APPLY_CLOTH>(COBJCHARACTER_APPLY_CLOTH_FN_OFFSET);
	s_pfnFindCICPlayerByGameID = reinterpret_cast<FN_FIND_CICPLAYER_BY_GID>(FIND_CICPLAYER_BY_GAME_ID_FN_OFFSET);
	s_pfnCICUser_Unk = reinterpret_cast<FN_CICUSER_UNK>(0x009DD350);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnApplyEventworldVisualsFirst, CHidePlayerInfo::MyApplyEventWorldVisualsFirst);
	DetourAttach(&(PVOID&)s_pfnCObjCharacter_Apply, CHidePlayerInfo::MyCObjCharacter_ApplyCloth);
	DetourAttach(&(PVOID&)s_pfnCICUser_Unk, CHidePlayerInfo::MyCICUser_Unk);
	DetourTransactionCommit();
}

int __fastcall CHidePlayerInfo::MyCICUser_Unk(CICPlayer* pPlayer, void* /* dummy edx */)
{
	int res = s_pfnCICUser_Unk(pPlayer);
	CHidePlayerInfo::ApplyClothForPlayer(pPlayer);
	return res;
}

void CHidePlayerInfo::SetCharClothByCharname(std::string strCharName, int nClothID)
{
	bool bUpdatedOld = false;

	__HIDE_PLAYER_INFO_CHARNAME_CLOTH_ID_MAP_IT it = s_mapCharnameClothId.begin();

	while (it != s_mapCharnameClothId.end())
	{
		if (strcmp(it->first.c_str(), strCharName.c_str()) == 0)
		{
			it->second = nClothID;
			bUpdatedOld = true;
			break;
		}

		++it;
	}

	if(!bUpdatedOld)
		s_mapCharnameClothId.emplace(strCharName, nClothID);
}

//This one is instant, since the SetClothID called right away.. if ptr found.
void CHidePlayerInfo::SetCharClothByGameID(int nGameID, int nClothID)
{
	__HIDE_PLAYER_INFO_GID_CLOTH_ID_MAP_IT it = s_mapGidClothId.find(nGameID);

	if (it != s_mapGidClothId.end())
		it->second = nClothID;
	else s_mapGidClothId.emplace(nGameID, nClothID);

	//Try finding this GObj.
	CICPlayer* pPlayer = s_pfnFindCICPlayerByGameID(nGameID);
	if (pPlayer != NULL)
		CHidePlayerInfo::SetClothID(pPlayer, nClothID);
}

int CHidePlayerInfo::GetCharClothID(std::string strCharName)
{
	int nClothID = -1;

	__HIDE_PLAYER_INFO_CHARNAME_CLOTH_ID_MAP_IT it = s_mapCharnameClothId.begin();

	while (it != s_mapCharnameClothId.end())
	{
		std::pair<std::string, int> cur_pair = *it;

		if (strcmp(cur_pair.first.c_str(), strCharName.c_str()) == 0)
		{
			nClothID = cur_pair.second;
			break;
		}
		++it;
	}

	return nClothID;
}

int CHidePlayerInfo::GetCharClothID(int nGameID)
{
	int nClothID = -1;

	__HIDE_PLAYER_INFO_GID_CLOTH_ID_MAP_IT it = s_mapGidClothId.find(nGameID);
	if (it != s_mapGidClothId.end())
		nClothID = it->second;

	return nClothID;
}

void CHidePlayerInfo::ResetClothData()
{
	s_mapCharnameClothId.clear();
	s_mapGidClothId.clear();
}

int CHidePlayerInfo::GetPlayerGameID(CICPlayer* pPlayer)
{
	return MEMUTIL_READ_BY_PTR_OFFSET(pPlayer, 0xF8, int);
}

#endif