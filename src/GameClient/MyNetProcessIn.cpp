#include "pch.h"
#include "MyNetProcessIn.h"
#include "ICPlayer.h"
#include "GlobalDataManager.h"
#include "UniqueMobTarget.h"

E_MSG_HANDLER_RESULT CMyNetProcessIn::On_SERVER_SKILL_CASTING_DATA(CMsgStreamBuffer* pMsg)
{
	auto bSuccessFlag = pMsg->Read<uint8_t>();

	if (g_pCICPlayer == NULL || bSuccessFlag != 0x01 || pMsg->GetLength() < 20)
		return E_MSG_HANDLER_RESULT::PASS_THROUGH;

	//printf("%s - handling msg\n", __FUNCTION__);

	try
	{
		auto btType = pMsg->Read<uint8_t>();
		auto btReason = pMsg->Read<uint8_t>();
		auto nSkillID = pMsg->Read<int>();
		auto nAttackerGID = pMsg->Read<int>();
		auto nSkillInstID = pMsg->Read<int>();
		auto nTargetGID = pMsg->Read<int>(); 

		CICPlayer* pAttacker = CICPlayer::GetPlayerByGameID(nAttackerGID);
		if (pAttacker == NULL)
			return E_MSG_HANDLER_RESULT::PASS_THROUGH;

		if (!IS_MONSTER(pAttacker))
			return E_MSG_HANDLER_RESULT::PASS_THROUGH;

		SGenericObjectData* pAttackerData = g_CGlobalDataManager->GetGenericObjectDataByID(
			pAttacker->GetRefObjID()
		);

		if (pAttackerData == NULL)
			return E_MSG_HANDLER_RESULT::PASS_THROUGH;

		if (pAttackerData->rarity != 3 && pAttackerData->rarity != 8)
			return E_MSG_HANDLER_RESULT::PASS_THROUGH;

		int nEffectID = g_CGlobalDataManager->GetEffectIdByName(WSTR_UNIQUE_MOB_TARGET_EFFECT_NAME);

		CICPlayer* pCurTargetPlayer = CICPlayer::GetPlayerByGameID(nTargetGID);


		if (pCurTargetPlayer != NULL)
		{
			//Attacker = unique mob, Target = Player
			//Get last player GID that was attacked by this unique mob
			int nLastAttackedGID = CUniqueMobTarget::GetLastAttackedPlayerGID(nAttackerGID);
			CICPlayer* pLastAttackedPlayer = CICPlayer::GetPlayerByGameID(nLastAttackedGID);

			//Remove effect from player which was uniques target before
			if (pLastAttackedPlayer != NULL)
				pLastAttackedPlayer->RemoveEffect(nEffectID);


			//Add this condition when real effect applied... - if (pCurTargetPlayer->GetObjEffect() != nEffectID)
			pCurTargetPlayer->MakeEffect(nEffectID);

			//Attacker = (unique), nTargetGID = player
			CUniqueMobTarget::SetLastAttackedPlayerGID(nAttackerGID, nTargetGID);
		}
	}
	catch (...)
	{
		printf("exception on %s\n", __FUNCTION__);
	}

	return E_MSG_HANDLER_RESULT::PASS_THROUGH;
}