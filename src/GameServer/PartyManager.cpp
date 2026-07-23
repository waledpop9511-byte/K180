#include "pch.h"
#include "PartyManager.h"
#include "NetHelper.h"
#include "MsgStreamBuffer.h"
#include "ObjMgr.h"
#include "Party.h"
#include "DbMgr.h"
#include "MiscDBSet.h"

CPartyManager::FN_CParty_BroadcastToLocalMember CPartyManager::s_pfnCParty_BroadcastToLocalMember;

#define FN_CPARTY_BROADCAST_TO_LOCAL_MEMBER_OFFSET	0x005BB770
#define MSGID_PARTY_UPDATE		0x3864

struct E_PARTY_UPDATE_TYPE
{
	enum Enum : BYTE
	{
		DISMISSED = 1,
		JOINED = 2,
		LEAVE = 3,
		MEMBER = 6,
		LEADER = 9
	};
};

void CPartyManager::Setup()
{
	s_pfnCParty_BroadcastToLocalMember = reinterpret_cast<FN_CParty_BroadcastToLocalMember>(
		FN_CPARTY_BROADCAST_TO_LOCAL_MEMBER_OFFSET
		);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCParty_BroadcastToLocalMember, CPartyManager::MyCParty_BroadcastToLocalMember);
	DetourTransactionCommit();
}

void CPartyManager::ChangePartyLeader(CParty* pParty, const int nMemberIndex)
{

}

int __fastcall CPartyManager::MyCParty_BroadcastToLocalMember(CParty* pParty, void* /* dummy edx */, CMsgStreamBuffer* pMsg, int nSenderGameID)
{
	int nReadPos = pMsg->GetReadPos();

	if (pMsg->GetID() == MSGID_PARTY_UPDATE)
	{
		E_PARTY_UPDATE_TYPE::Enum eUpdateType = pMsg->Read<E_PARTY_UPDATE_TYPE::Enum>();
		int nPartyID = pParty->GetID();

		if (eUpdateType == E_PARTY_UPDATE_TYPE::LEAVE || eUpdateType == E_PARTY_UPDATE_TYPE::JOINED || eUpdateType == E_PARTY_UPDATE_TYPE::LEADER)
		{
			__OBJ_MGR_PLAYER_LST lstMembers = CObjMgr::GetPartyMembers(nPartyID);
			if (!lstMembers.empty())
			{
				CGObjPC* pLeader = lstMembers.front();
				CMiscDBSet* pDbSet = CDbMgr::GetMiscDbSet();
				pDbSet->UpdatePartyLeader(nPartyID, pLeader->GetDBID());
			}
		}
	}

	pMsg->SetReadPos(nReadPos);
	return s_pfnCParty_BroadcastToLocalMember(pParty, pMsg, nSenderGameID);
}