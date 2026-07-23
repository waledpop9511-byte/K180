#pragma once
#include "pch.h"

#define __CHAR_ICON_CHARNAME_ICON_PATH_MAP		std::unordered_map<std::string, std::string>
#define __CHAR_ICON_CHARNAME_ICON_PATH_MAP_IT	__CHAR_ICON_CHARNAME_ICON_PATH_MAP::iterator
#define __CHAR_ICON_ID_PATH_MAP					std::unordered_map<int, std::string>
#define __CHAR_ICON_ID_PATH_MAP_IT				__CHAR_ICON_ID_PATH_MAP::iterator

class CICPlayer;

enum class E_CHAR_ICON_TYPE
{
	LEFT = 0, //beginner mark for ex
	RIGHT = 1 //job mode for ex
};

class CCustomCharIcons
{
private:
	typedef BOOL(__thiscall* FN_CICPLAYER_SET_ICON)(void* pSelf, int a2, void* pTextureData);
	typedef BYTE(__thiscall* FN_CICPLAYER_GET_JOB_STATE)(CICPlayer*);

	static FN_CICPLAYER_SET_ICON s_pfnCICPlayer_SetIcon;
	static FN_CICPLAYER_GET_JOB_STATE s_pfnCICPlayer_GetJobState;

	static __CHAR_ICON_CHARNAME_ICON_PATH_MAP s_mapCharIconCharnameIconPathLeft;
	static __CHAR_ICON_CHARNAME_ICON_PATH_MAP s_mapCharIconCharnameIconPathRight;
	static __CHAR_ICON_ID_PATH_MAP s_mapCharIconIdPathLeft;
	static __CHAR_ICON_ID_PATH_MAP s_mapCharIconIdPathRight;

	//__declspec(naked) void
	static void IL_MyCICPlayer_GetIconState();
	static bool __stdcall HasPlayerCustomIcon(CICPlayer* pPlayer, E_CHAR_ICON_TYPE type);

	static BOOL __fastcall MyCICPlayer_SetIcon(void* pSelf, void* /* dummy edx*/, int a2, void* pTextureData);
	static BYTE __fastcall MyCICPlayer_GetJobState(CICPlayer* pPlayer);

	static __CHAR_ICON_CHARNAME_ICON_PATH_MAP& GetCharnameIconPathMap(E_CHAR_ICON_TYPE type);

public:
	static void Setup();

	static void* GetCharIcon(std::string charname, E_CHAR_ICON_TYPE type);
	
	static void ClearCharnameAssignedIcons();
	static void ClearIconIdPathMappings();

	static void SetCharIconByCharName(std::string charname, E_CHAR_ICON_TYPE type, std::string path);
	//So that we don't have to store path of icon for each charname.. pff 
	static void MapIconIdWithPath(E_CHAR_ICON_TYPE eType, int nIconID, std::string path);
	static std::string GetIconPathByIconID(E_CHAR_ICON_TYPE eType, int nIconID);
};