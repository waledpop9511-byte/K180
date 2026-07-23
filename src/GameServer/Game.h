#pragma once
#include "pch.h"

class IGObj;
class CGObjPC;

#define CGAME_REF_PTR		0x00D6A8E8
#define g_pCGame			(*((CGame**)CGAME_REF_PTR))

class CGame
{
private:
	typedef IGObj* (__cdecl* FN_GET_OBJ_BY_GAME_ID)(DWORD dwObjID);
	typedef CGObjPC* (__cdecl* FN_GET_PLAYER_BY_CHARNAME)(const char* szCharName);

	static FN_GET_OBJ_BY_GAME_ID s_pfnGetObjByGameID;
	static FN_GET_PLAYER_BY_CHARNAME s_pfnGetPlayerByCharname;

	static void EnableStaticWeather();
public:
	static void Initialize();
	static IGObj* GetObjByGameID(DWORD dwObjID);
	static IGObj* GetObjByJID(DWORD dwJID);
	static CGObjPC* GetPlayerByCharName(const char* szCharName);
};

