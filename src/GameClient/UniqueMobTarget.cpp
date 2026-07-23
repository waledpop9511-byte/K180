#include "pch.h"
#include "UniqueMobTarget.h"
#include "ICPlayer.h"
#include "GlobalDataManager.h"
__MAP_GID_PAIR CUniqueMobTarget::s_mapLastTargetAttacker;

void CUniqueMobTarget::Initialize()
{

}

void CUniqueMobTarget::SetLastAttackedPlayerGID(int nAttackerGID, int nTargetGID)
{
	s_mapLastTargetAttacker[nAttackerGID] = nTargetGID;
}

int CUniqueMobTarget::GetLastAttackedPlayerGID(int nTargetGID)
{
	if (s_mapLastTargetAttacker.find(nTargetGID) == s_mapLastTargetAttacker.end())
		return 0;

	return s_mapLastTargetAttacker[nTargetGID];
}

void CUniqueMobTarget::OnDespawnTargetObject(int nGameID)
{
	try
	{
		__MAP_GID_PAIR_IT it = s_mapLastTargetAttacker.begin();
		__MAP_GID_PAIR_IT itEraseAt = s_mapLastTargetAttacker.end();

		for (; it != s_mapLastTargetAttacker.end();)
		{
			int nTargetGID = it->first;
			int nAttackerGID = it->second;

			//Unique mob despawned...
			if (nTargetGID == nGameID)
			{
				CICPlayer* pTargetPlayer = CICPlayer::GetPlayerByGameID(nAttackerGID);

				if (pTargetPlayer != NULL)
				{
					if (!IS_MONSTER(pTargetPlayer))
					{
						int nEffectID = g_CGlobalDataManager->GetEffectIdByName(WSTR_UNIQUE_MOB_TARGET_EFFECT_NAME);
						pTargetPlayer->RemoveEffect(nEffectID);
					}
				}

				s_mapLastTargetAttacker.erase(it++);
				break;
			}
			else
			{
				it++;
			}
		}
	}
	catch (...)
	{
		printf("exception on %s\n", __FUNCTION__);
	}
}