#pragma once
#include "pch.h"

#define __VEC_PARTY_MEMBER_JID		std::vector<DWORD>
#define __VEC_PARTY_MEMBER_JID_IT	__VEC_PARTY_MEMBER_JID::iterator

//sizeof(SPartyInfo) = 33 bytes
#pragma pack(push, 1)
struct SPartyInfo
{
	DWORD dwMaxMemberLevel;
	DWORD dwAvgMemberLevel;
	DWORD dwMemberCount;
	BYTE btSettingsFlag;
	DWORD dwOwnerCharID;
	__VEC_PARTY_MEMBER_JID vMemberJIDs;

	SPartyInfo()
	{

	}

	~SPartyInfo()
	{
		ZeroMemory(this, sizeof(SPartyInfo));
	}
};
#pragma pack(pop)


class CParty;
class CMsgStreamBuffer;

class CPartyManager
{
private:
	typedef int(__thiscall* FN_CParty_BroadcastToLocalMember)(CParty* pParty, CMsgStreamBuffer* pMsg, int nSenderGID);
	static FN_CParty_BroadcastToLocalMember s_pfnCParty_BroadcastToLocalMember;

	static int __fastcall MyCParty_BroadcastToLocalMember(CParty* pParty, void* /* dummy edx */, CMsgStreamBuffer* pMsg, int nSenderGameID);

public:
	static void Setup();

	static void ChangePartyLeader(CParty* pParty, const int nMemberIndex);
};