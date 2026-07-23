#pragma once
#include "pch.h"
#include "o_wstring.h"
#include "n_string.h"
#define g_pCICPlayer (*((CICPlayer**)0x00EEF5EC))

#define IS_MONSTER(ptr) \
	*(DWORD*)(ptr) == 0xDE26C4

#define IS_USER(ptr) \
	*(DWORD*)(ptr) == 0xDE2E7C

class CICPlayer
{
private:
	typedef int(__thiscall* FN_CICPLAYER_SET_STALL_NAME)(CICPlayer* pPlayer, w_string_last& name, DWORD);
	static FN_CICPLAYER_SET_STALL_NAME s_pfnCICPlayer_SetStallName;


	static int __fastcall MyCICPlayer_SetStallName(CICPlayer* pSelf, void* /* dummy edx */, w_string_last& name, DWORD unk1);
public:
	static void Initialize();

	DWORD GetGameID() const;
	DWORD GetRefObjID() const;
	BYTE GetJobType() const;
	BYTE GetLevel() const;

	WORD GetRegionID() const;
	std::wstring GetCharName() const;
	std::wstring GetGuildName() const;

	DWORD64 GetOffsetExpPoint() const;
	int GetSkillPointCount() const;

	void MakeEffect(int nEffectID);
	void RemoveEffect(int nEffectID);
	int GetObjEffect() const;

	static CICPlayer* GetPlayerByGameID(int nGameID);
	BYTE GetClothID() const;
	
	BYTE GetInventorySize() const;
	void ShowChatBubble(o_wstring& str, DWORD dwColor);
	void* GetSelectedObject();

	void SetStallName(const wchar_t* pwszText);

	int GetRideCosGameID() const;
};