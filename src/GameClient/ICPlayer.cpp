#include "pch.h"
#include "ICPlayer.h"
#include "MemoryUtility.h"
#include "n_string.h"
#include "RefDataManager.h"
#include "IFStall.h"

#define FN_GET_PLAYER_BY_GAME_ID_OFFSET		0x009C3220
#define FN_MAKE_EFFECT_OFFSET				0x009CF960
#define FN_REMOVE_EFFECT_OFFSET				0x009CD2B0
#define FN_CICPLAYER_SET_STALL_NAME_OFFSET	0x009C89A0

CICPlayer::FN_CICPLAYER_SET_STALL_NAME CICPlayer::s_pfnCICPlayer_SetStallName;

void CICPlayer::Initialize()
{
	s_pfnCICPlayer_SetStallName = reinterpret_cast<FN_CICPLAYER_SET_STALL_NAME>(
		FN_CICPLAYER_SET_STALL_NAME_OFFSET
		);

#ifdef __ENABLE_STALL_UNICODE_TEXT_UPDATE__

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCICPlayer_SetStallName, MyCICPlayer_SetStallName);
	DetourTransactionCommit();
#endif
}

DWORD CICPlayer::GetGameID() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0xF8, DWORD);
}

DWORD CICPlayer::GetRefObjID() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x21C, DWORD);
}

BYTE CICPlayer::GetJobType() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x50D, BYTE);
}

BYTE CICPlayer::GetLevel() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x868, BYTE);
}

WORD CICPlayer::GetRegionID() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x7C, WORD);
}

std::wstring CICPlayer::GetCharName() const
{
	o_wstring strTmpName = MEMUTIL_READ_BY_PTR_OFFSET(this, 0x110, o_wstring);
	return std::wstring(strTmpName.c_str());
}

std::wstring CICPlayer::GetGuildName() const
{
	o_wstring strTmpGuildName = MEMUTIL_READ_BY_PTR_OFFSET(this, 0x7E4, o_wstring);
	return std::wstring(strTmpGuildName.c_str());
}

DWORD64 CICPlayer::GetOffsetExpPoint() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x870, DWORD64);
}

int CICPlayer::GetSkillPointCount() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x880, int);
}

void CICPlayer::MakeEffect(int nEffectID)
{
	reinterpret_cast<void* (__thiscall*)(CICPlayer*, int)>(FN_MAKE_EFFECT_OFFSET)(
		this, nEffectID
		);
}

void CICPlayer::RemoveEffect(int nEffectID)
{
	reinterpret_cast<void* (__thiscall*)(CICPlayer*, int)>(FN_REMOVE_EFFECT_OFFSET)(
		this, nEffectID
		);
}

int CICPlayer::GetObjEffect() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x754, int);
}

CICPlayer* CICPlayer::GetPlayerByGameID(int nGameID)
{
	return reinterpret_cast<CICPlayer * (__cdecl*)(int)>(FN_GET_PLAYER_BY_GAME_ID_OFFSET)(nGameID);
}



BYTE CICPlayer::GetClothID() const
{
	class CObjCharacter;
	CObjCharacter* pChar = MEMUTIL_READ_BY_PTR_OFFSET(this, 0x9C, CObjCharacter*);
	return MEMUTIL_READ_BY_PTR_OFFSET(pChar, 0x134, BYTE);
}

BYTE CICPlayer::GetInventorySize() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x2048, BYTE);
}

void CICPlayer::ShowChatBubble(o_wstring& str, DWORD dwColor)
{
	reinterpret_cast<void(__thiscall*)(CICPlayer*, o_wstring&, DWORD)>(0x009C77C0)(this, str, dwColor);
}

void* CICPlayer::GetSelectedObject()
{
	return reinterpret_cast<void* (__thiscall*)(CICPlayer*)>(0x00778B70)(this);
}


void CICPlayer::SetStallName(const wchar_t* pwszText)
{
	try
	{
		w_string_last str(pwszText);
		//s_pfnCICPlayer_SetStallName(this, str, 0xFFFEB5FF);

		CICPlayer::MyCICPlayer_SetStallName(this, NULL, str, 0xFFFEB5FF);
	}
	catch (...)
	{
		printf("ex on %s\n", __FUNCTION__);
	}
	/*
	reinterpret_cast<void(__thiscall*)(CICPlayer*, w_string_last&, DWORD)>(0x009C89A0)(
		this, str, 0xFFFEB5FF
		);
	*/
}

int __fastcall CICPlayer::MyCICPlayer_SetStallName(CICPlayer* pSelf, void* /* dummy edx */, w_string_last& name, DWORD unk1)
{
	int nGameID = pSelf->GetGameID();
	SStallInfoRecord stRecord;
	ZeroMemory(&stRecord, sizeof(SStallInfoRecord));

	if (CRefDataManager::TryGetStallInfoRecord(stRecord, nGameID) && name.length() > 0)
	{
		wchar_t wszFormat[1024] = { 0 };
		wsprintf(wszFormat, L"[%s]", stRecord.strName.c_str());

		w_string_last tmp(wszFormat);
		return s_pfnCICPlayer_SetStallName(pSelf, tmp, unk1);
	}

	return s_pfnCICPlayer_SetStallName(pSelf, name, unk1);
}


int CICPlayer::GetRideCosGameID() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x2A4, int);
}