#include "pch.h"
#include "UniqueTarget.h"
#include "IGObj.h"
#include "ObjMgr.h"
#include "MsgStreamBuffer.h"

#include "../SilkCommonLib/MemoryUtility.h"

CUniqueTarget::FN_CGOBJ_HANDLE_DMG CUniqueTarget::s_pfnCGObjNPC_HandleDmg;

//CGObjNPC::Func_317 (VFT) -> 0x0052A940
#define CGOBJNPC_HANDLE_DMG_FN_OFFSET		0x0052A940


void CUniqueTarget::Setup()
{
	s_pfnCGObjNPC_HandleDmg = reinterpret_cast<FN_CGOBJ_HANDLE_DMG>(CGOBJNPC_HANDLE_DMG_FN_OFFSET);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCGObjNPC_HandleDmg, CUniqueTarget::MyCGObjNPC_HandleDmg);
	DetourTransactionCommit();
}

void __fastcall CUniqueTarget::MyCGObjNPC_HandleDmg(CGObjPC* pTarget, void* /* dummy edx*/, IGObj* pAttacker, int nHpConsumption, int nMpConsumption, int unk1, int unk2)
{
	//First, perform the original action so the aggro map is in updated state.
	s_pfnCGObjNPC_HandleDmg(pTarget, pAttacker, nHpConsumption, nMpConsumption, unk1, unk2);

	LOG_WRITE(LOG_WARNING, "%s entered, codename %s", __FUNCTION__, pTarget->GetCodeName());

	//If the cos is attacking, then the actual attacker is the owner player.
	if (pAttacker != NULL && pAttacker->IsCOS())
		pAttacker = MEMUTIL_READ_BY_PTR_OFFSET(pAttacker, 0x1CD8, IGObj*);

	bool bIsFatalHit = (pTarget->GetHealth() - nHpConsumption) <= 0;

	//TODO: Check if tis a unique monster..

	__CGOBJ_AGGRO_LIST_MAP* aggro_map = &MEMUTIL_READ_BY_PTR_OFFSET(pTarget, 0x1CA0, __CGOBJ_AGGRO_LIST_MAP);

	std::map<std::string, int> mapDmgResults;
	CGObjPC* pPacketSenderPC = NULL;

	CMsgStreamBuffer* pMsg = NULL;

	if (aggro_map != NULL)
	{
		__CGOBJ_AGGRO_LIST_MAP_IT itCur = aggro_map->begin();
		const __CGOBJ_AGGRO_LIST_MAP_IT itEnd = aggro_map->end();

		/*
		//Soimething like damage meter bs...
		while (itCur != itEnd)
		{
			__CGOBJ_AGGRO_LIST_MAP_SECOND_ELEM_PAIR aggro_info = *itCur;
			SAggroMapSecondPairItem gid_dmg_pair = aggro_info.second;

			CGObjPC* pTmpPC = CObjMgr::GetPlayerByGameID(gid_dmg_pair.dwPlayerGID);
			if (pTmpPC != NULL)
			{
				if (pMsg == NULL)
				{
					pMsg = pTmpPC->AllocMsgForPeer(0x1234);
					pPacketSenderPC = pTmpPC;
				}

				mapDmgResults.insert(
					std::make_pair<std::string, int>(pTmpPC->GetCharName(), gid_dmg_pair.dwDamage)
				);
			}

			++itCur;
		}

		if (bIsFatalHit)
		{
			//Now write stuff to packet .. 
			pMsg->Write<int>(mapDmgResults.size());

			for (std::map<std::string, int>::iterator it = mapDmgResults.begin(); it != mapDmgResults.end(); ++it)
			{
				std::pair<std::string, int> charnameDmgPair = *it;
				pMsg->WriteStringA(charnameDmgPair.first);
				pMsg->Write<int>(charnameDmgPair.second);

				printf("Writing to packet: charname %s dmg %d", charnameDmgPair.first.c_str(), charnameDmgPair.second);
			}
			//pPacketSenderPC->SendMsgToPeer(pMsg);
		}*/

		//Now prepare everything to update the unique target..
		itCur = aggro_map->begin();

		IGObj* pMaxDmgAttacker = NULL;
		int nMaxDmg = 0;

		while (itCur != itEnd)
		{
			__CGOBJ_AGGRO_LIST_MAP_SECOND_ELEM_PAIR aggro_info = *itCur;
			SAggroMapSecondPairItem gid_dmg_pair = aggro_info.second;

			if (gid_dmg_pair.dwDamage > nMaxDmg)
			{
				CGObjPC* pTmpPC = CObjMgr::GetPlayerByGameID(gid_dmg_pair.dwPlayerGID);

				if (pTmpPC != NULL)
				{
					//Mob can only target player if he's in same region as the mob.
					SPosInfo mobPos;
					SPosInfo playerPos;

					pTarget->GetPosInfo(mobPos);
					pTmpPC->GetPosInfo(playerPos);

					if (mobPos.wRegionID == playerPos.wRegionID && gid_dmg_pair.dwDamage > nMaxDmg)
					{
						pMaxDmgAttacker = pTmpPC;
						nMaxDmg = gid_dmg_pair.dwDamage;
					}
				}
			}

			++itCur;
		}

		if (pMaxDmgAttacker != NULL)
		{
			LOG_WRITE(LOG_WARNING, "%s - Currently max dmg is done by player %s, dmg = %d", __FUNCTION__, pMaxDmgAttacker->GetCharName(), nMaxDmg);

			if (pMaxDmgAttacker->IsPC())
			{
				CGObjPC* pPC = reinterpret_cast<CGObjPC*>(pMaxDmgAttacker);

				//FIXME
				/*
				std::string guildName;
				std::string* res = pPC->GetGuildName(guildName);
				printf("Guild = %s", res->c_str());
				*/
			}
		}
	}
}
