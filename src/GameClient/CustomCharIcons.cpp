#include "pch.h"
#include "CustomCharIcons.h"
#include "RefDataManager.h"
#include "MemoryUtility.h"
#include "RemodelUtility.h"
#include "o_wstring.h"

__CHAR_ICON_CHARNAME_ICON_PATH_MAP CCustomCharIcons::s_mapCharIconCharnameIconPathLeft;
__CHAR_ICON_CHARNAME_ICON_PATH_MAP CCustomCharIcons::s_mapCharIconCharnameIconPathRight;
__CHAR_ICON_ID_PATH_MAP CCustomCharIcons::s_mapCharIconIdPathLeft;
__CHAR_ICON_ID_PATH_MAP CCustomCharIcons::s_mapCharIconIdPathRight;

CCustomCharIcons::FN_CICPLAYER_SET_ICON CCustomCharIcons::s_pfnCICPlayer_SetIcon;
CCustomCharIcons::FN_CICPLAYER_GET_JOB_STATE CCustomCharIcons::s_pfnCICPlayer_GetJobState;
#define FN_CICPLAYER_GET_ICON_STATE_OFFSET				0x009DAD40		//0x00ACC5E0
#define FN_CICPLAYER_GET_ICON_STATE_FORCE_RET_ADDR		0x009DED3B		//0x00AD0B13
#define FN_CICPLAYER_SET_ICON_OFFSET					0x004702D0		//0x004B50C0
#define FN_CICPLAYER_SET_ICON_RET_ADDR					0x009DED59		// 
#define FN_CICPLAYER_GET_JOB_STATE_OFFSET				0x009C7A60		//0x00AB8AF0
#define FN_CICPLAYER_GET_JOB_STATE_RET_ADDR				0x009DEC7F
#define FN_CICPLAYER_GET_JOB_STATE_RET_ADDR_2			0x009DEC35
//#define FN_CICPLAYER_GET_JOB_STATE_RET_ADDR_3			0x009D0246
#define FN_CICPLAYER_SET_JOB_ICON_RET_ADDR				0x009DEC73

#define g_pCICPlayer (*((CICPlayer**)0x00EEF5EC))


CICPlayer* pLastPlayer = NULL;
bool bTmpHasIcon = false;

void CCustomCharIcons::Setup()
{
	s_pfnCICPlayer_SetIcon = reinterpret_cast<FN_CICPLAYER_SET_ICON>(FN_CICPLAYER_SET_ICON_OFFSET);
	s_pfnCICPlayer_GetJobState = reinterpret_cast<FN_CICPLAYER_GET_JOB_STATE>(FN_CICPLAYER_GET_JOB_STATE_OFFSET);

	MEMUTIL_NOP(FN_CICPLAYER_GET_ICON_STATE_OFFSET, 6);
	MEMUTIL_SETUP_HOOK(E_MEMUTIL_HOOK_TYPE::LONG_CALL, 
		(uintptr_t)FN_CICPLAYER_GET_ICON_STATE_OFFSET, 
		(uintptr_t)IL_MyCICPlayer_GetIconState);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCICPlayer_SetIcon, CCustomCharIcons::MyCICPlayer_SetIcon);
	DetourAttach(&(PVOID&)s_pfnCICPlayer_GetJobState, CCustomCharIcons::MyCICPlayer_GetJobState);
	DetourTransactionCommit();
}


BYTE __fastcall CCustomCharIcons::MyCICPlayer_GetJobState(CICPlayer* pPlayer)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	if (dwRetAddr == FN_CICPLAYER_GET_JOB_STATE_RET_ADDR ||
		dwRetAddr == FN_CICPLAYER_GET_JOB_STATE_RET_ADDR_2)// ||
		//dwRetAddr == FN_CICPLAYER_GET_JOB_STATE_RET_ADDR_3)
	{
		pLastPlayer = pPlayer;

		//NOTE: You may add a check if the player was on job.. for example
		//but actually, this is not needed, since we put icons for charnames only. 
		//You should not be recognizable @ job mode I think.
		if (s_pfnCICPlayer_GetJobState(pPlayer) != 4)
		{
			//printf("on job\n");
			return s_pfnCICPlayer_GetJobState(pPlayer);
		}

		if (CCustomCharIcons::HasPlayerCustomIcon(pPlayer, E_CHAR_ICON_TYPE::RIGHT))
			return 2;
	}

	return s_pfnCICPlayer_GetJobState(pPlayer);
}

bool __stdcall CCustomCharIcons::HasPlayerCustomIcon(CICPlayer* pPlayer, E_CHAR_ICON_TYPE type)
{
	if (pLastPlayer == NULL)
		return false;

	o_wstring strTmpName = MEMUTIL_READ_BY_PTR_OFFSET(pLastPlayer, 0x110, o_wstring);
	std::wstring strName = std::wstring(strTmpName.c_str());

	std::string charname(strName.begin(), strName.end());

	void* pIcon = CCustomCharIcons::GetCharIcon(charname, type);
	return pIcon != nullptr;
}

__declspec(naked) void CCustomCharIcons::IL_MyCICPlayer_GetIconState()
{
	__asm mov pLastPlayer, ecx;

	//The original code - gets the 'icon' state (not sure what's the proper name for this).
	//*(BYTE*)(pSelf + 0x7B5)
	__asm mov al, byte ptr ds : [ecx + 0x7B5]; //mov al, byte ptr ds:[ecx+0x819];

	//If the player already has icon, nothing to do.. just exit. We are fine with the original result,
	//since client with try to set one anyway.
	__asm cmp al, 0;
	__asm jne EXIT_FN;

	//===================================================================================
	//Don't let ECX to be messed up by fn call.
	__asm pushad;
	__asm pushfd;

	__asm push 0;				//E_CHAR_ICON_TYPE::LEFT
	__asm push pLastPlayer;
	__asm call HasPlayerCustomIcon;
	__asm mov bTmpHasIcon, al;

	__asm popfd;
	__asm popad;

	__asm mov al, bTmpHasIcon;
	//===================================================================================

	//HasPlayerCustomIcon will set al to proper value (by checking if there is a 'custom'
	//icon set, which we need to 'inject')

EXIT_FN:
	__asm ret;
}

BOOL __fastcall CCustomCharIcons::MyCICPlayer_SetIcon(void* pSelf, void* /* dummy edx*/, int a2, void* pTextureData)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	E_CHAR_ICON_TYPE iconType;

	switch (dwRetAddr)
	{
	case FN_CICPLAYER_SET_ICON_RET_ADDR:
		iconType = E_CHAR_ICON_TYPE::LEFT;
		break;
	case FN_CICPLAYER_SET_JOB_ICON_RET_ADDR:
		iconType = E_CHAR_ICON_TYPE::RIGHT;
		break;
	}

	if (dwRetAddr != FN_CICPLAYER_SET_ICON_RET_ADDR && dwRetAddr != FN_CICPLAYER_SET_JOB_ICON_RET_ADDR)
		return s_pfnCICPlayer_SetIcon(pSelf, a2, pTextureData);

	if (pLastPlayer != NULL)
	{
		o_wstring strTmpName = MEMUTIL_READ_BY_PTR_OFFSET(pLastPlayer, 0x110, o_wstring);
		std::wstring strName = std::wstring(strTmpName.c_str());

		std::string charname(strName.begin(), strName.end());

		void* pIcon = CCustomCharIcons::GetCharIcon(charname, iconType);
		if (pIcon != nullptr)
			pTextureData = pIcon;
	}
	
	return s_pfnCICPlayer_SetIcon(pSelf, a2, pTextureData);
}

void CCustomCharIcons::SetCharIconByCharName(std::string charname, E_CHAR_ICON_TYPE type, std::string path)
{
	__CHAR_ICON_CHARNAME_ICON_PATH_MAP& map = CCustomCharIcons::GetCharnameIconPathMap(type);

	//Register new record, or update if charname registered in the map.
	__CHAR_ICON_CHARNAME_ICON_PATH_MAP_IT it = std::find_if(map.begin(), map.end(),
		[&charname](const auto& pair)
		{
			return strcmp(pair.first.c_str(), charname.c_str()) == 0;
		});

	if (it == map.end())
		map.insert(std::make_pair(charname, path));
	else
		it->second = path;
}

void* CCustomCharIcons::GetCharIcon(std::string charname, E_CHAR_ICON_TYPE type)
{
	__CHAR_ICON_CHARNAME_ICON_PATH_MAP_IT it;
	__CHAR_ICON_CHARNAME_ICON_PATH_MAP& map = CCustomCharIcons::GetCharnameIconPathMap(type);

	it = std::find_if(map.begin(), map.end(),
		[&charname](const auto& pair)
		{
			return strcmp(pair.first.c_str(), charname.c_str()) == 0;
		});

	//No char icon registered for this charname.
	if (it == map.end())
		return nullptr;

	std::string path = it->second;

	//printf("%s - path = %s\n", __FUNCTION__, path.c_str());
	return CRefDataManager::GetCharIconByPath(path);
}

void CCustomCharIcons::ClearCharnameAssignedIcons()
{
	s_mapCharIconCharnameIconPathLeft.clear();
	s_mapCharIconCharnameIconPathRight.clear();
}

void CCustomCharIcons::ClearIconIdPathMappings()
{
	s_mapCharIconIdPathLeft.clear();
	s_mapCharIconIdPathRight.clear();
}

__CHAR_ICON_CHARNAME_ICON_PATH_MAP& CCustomCharIcons::GetCharnameIconPathMap(E_CHAR_ICON_TYPE type)
{
	switch (type)
	{
	case E_CHAR_ICON_TYPE::LEFT:
		return s_mapCharIconCharnameIconPathLeft;
	case E_CHAR_ICON_TYPE::RIGHT:
		return s_mapCharIconCharnameIconPathRight;
	}

	return s_mapCharIconCharnameIconPathLeft;
}

void CCustomCharIcons::MapIconIdWithPath(E_CHAR_ICON_TYPE eType, int nIconID, std::string path)
{
	if (eType == E_CHAR_ICON_TYPE::LEFT)
	{
		s_mapCharIconIdPathLeft.insert(
			std::make_pair(nIconID, path)
		);

		return;
	}
	
	if (eType == E_CHAR_ICON_TYPE::RIGHT)
	{
		s_mapCharIconIdPathRight.insert(
			std::make_pair(nIconID, path)
		);

		return;
	}
}
//sec brb
std::string CCustomCharIcons::GetIconPathByIconID(E_CHAR_ICON_TYPE eType, int nIconID)
{
	std::string res("");

	if (eType == E_CHAR_ICON_TYPE::LEFT)
	{
		__CHAR_ICON_ID_PATH_MAP_IT it = std::find_if(s_mapCharIconIdPathLeft.begin(), s_mapCharIconIdPathLeft.end(),
			[&nIconID](const auto& pair)
			{
				return nIconID == pair.first;
			});

		if(it != s_mapCharIconIdPathLeft.end())
			res = it->second;

		return res;
	}

	if (eType == E_CHAR_ICON_TYPE::RIGHT)
	{
		__CHAR_ICON_ID_PATH_MAP_IT it = std::find_if(s_mapCharIconIdPathRight.begin(), s_mapCharIconIdPathRight.end(),
			[&nIconID](const auto& pair)
			{
				return nIconID == pair.first;
			});

		if(it != s_mapCharIconIdPathRight.end())
			res = it->second;

		return res;
	}

	//default:empty string.
	return res;
}