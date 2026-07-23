#include "pch.h"
#include "AutoPotManager.h"
#include "GObjPC.h"
#include "MsgStreamBuffer.h"

#include "NetHelper.h"
CAutoPotManager::FN_CGOBJPC_HANDLE_MSG CAutoPotManager::s_pfnCGObjPC_HandleItemUseReq;

#define FN_CGOBJPC_HANDLE_ITEM_USE_REQ_OFFSET		0x00510980

void CAutoPotManager::Setup()
{
	s_pfnCGObjPC_HandleItemUseReq = reinterpret_cast<FN_CGOBJPC_HANDLE_MSG>(
		FN_CGOBJPC_HANDLE_ITEM_USE_REQ_OFFSET
		);
}

CAutoPotManager::CAutoPotManager(CGObjPC* pPC)
{
	m_pPC = pPC;

	//Initialize the map..
	for (int i = 0; i < E_AUTOPOT_PILL_TYPE::COUNT; i++)
		m_mapUseDefs[(E_AUTOPOT_PILL_TYPE::Enum)i] = SAutoPotItemUseDef(false, -1, -1, -1);
}

CAutoPotManager::~CAutoPotManager()
{

}

void CAutoPotManager::SetUseDef(E_AUTOPOT_PILL_TYPE::Enum eType, SAutoPotItemUseDef stDef)
{
	m_mapUseDefs[eType] = stDef;
}

void CAutoPotManager::SetUseDef(E_AUTOPOT_PILL_TYPE::Enum eType, bool bEnabled, int nRefItemID, int nDelay, int nUseAtPercentage)
{
	m_mapUseDefs[eType].bEnabled = bEnabled;
	m_mapUseDefs[eType].nRefItemID = nRefItemID;
	m_mapUseDefs[eType].nDelay = nDelay;
	m_mapUseDefs[eType].nUseAtPercentage = nUseAtPercentage;
}

void CAutoPotManager::Execute()
{
#define ADHOC_START_SLOT_IDX 13
#define ADHOC_END_SLOT_IDX 109

	bool
		bUsedHealthPill = false,
		bUsedManaPill = false,
		bUsedStatusPill = false;

	//grab by ref to update last usage time (GetTickCount() is OK)
	SAutoPotItemUseDef& stDefUseHp = m_mapUseDefs[E_AUTOPOT_PILL_TYPE::HEALTH];
	SAutoPotItemUseDef& stDefUseMp = m_mapUseDefs[E_AUTOPOT_PILL_TYPE::MANA];
	SAutoPotItemUseDef& stDefUseStatus = m_mapUseDefs[E_AUTOPOT_PILL_TYPE::ABNORMAL_STATUS];

	//todo: add delays
	for (int nSlotIdx = ADHOC_START_SLOT_IDX; nSlotIdx < ADHOC_END_SLOT_IDX; nSlotIdx++)
	{
		IGObj* pItem = m_pPC->GetItemAtStorageSlot(nSlotIdx);

		if (pItem == NULL)
			continue;

		//Find health item.. 
		if (stDefUseHp.bEnabled && !bUsedHealthPill)
		{
			DWORD dwElapsedSinceLastUse = GetTickCount() - stDefUseHp.dwLastUseTime;

			//dwElapsedSinceLastUse will be some high value with this math, coz 
			//until first usage its 0.. so diff huge
			if (dwElapsedSinceLastUse >= stDefUseHp.nDelay && pItem->GetRefObjID() == stDefUseHp.nRefItemID)
			{
				int nCurHealth = m_pPC->GetHealth();
				int nMaxHealth = m_pPC->GetMaxHealth();

				if (nCurHealth == nMaxHealth)
					continue;

				int nCurHpPercentage = ((float)nCurHealth / (float)nMaxHealth) * 100;

				//printf("cur hp percentage = %d, use at %d", nCurHpPercentage, stDefUseHp.nUseAtPercentage);

				LIFESTATE eLifeState = m_pPC->GetLifeState();

				if (eLifeState == LIFESTATE_ALIVE && nCurHpPercentage <= stDefUseHp.nUseAtPercentage)
				{
					LOG_WRITE(LOG_WARNING, "cur hp percentage = %d, use at %d", nCurHpPercentage, stDefUseHp.nUseAtPercentage);

					//We use a dummy message allocated on shard net engine. 
					//This is not really a 100% proper way, but its perfectly fine for now..

					CMsgStreamBuffer* pMsg = NEWMSG(0x704C, true);

					pMsg->Write<BYTE>((BYTE)nSlotIdx);
					pMsg->Write<WORD>(pItem->GetTypeID());
					//s_pfnCGObjPC_HandleItemUseReq(m_pPC, pMsg);

					CNetHelper::SendMsgToPC(m_pPC, pMsg);

					stDefUseHp.dwLastUseTime = GetTickCount();
					bUsedHealthPill = true;
				}
			}
		}

		//Find mana item
		if (m_mapUseDefs[E_AUTOPOT_PILL_TYPE::MANA].bEnabled && !bUsedManaPill)
		{
			DWORD dwElapsedSinceLastUse = GetTickCount() - stDefUseMp.dwLastUseTime;

			//dwElapsedSinceLastUse will be some high value with this math, coz 
			//until first usage its 0.. so diff huge
			if (dwElapsedSinceLastUse >= stDefUseMp.nDelay && pItem->GetRefObjID() == stDefUseMp.nRefItemID)
			{
				int nCurMana = m_pPC->GetMana();
				int nMaxMana = m_pPC->GetMaxMana();

				if (nCurMana == nMaxMana)
					continue;

				int nCurHpPercentage = ((float)nCurMana / (float)nMaxMana) * 100;

				//printf("cur hp percentage = %d, use at %d", nCurHpPercentage, stDefUseMp.nUseAtPercentage);

				LIFESTATE eLifeState = m_pPC->GetLifeState();

				if (eLifeState == LIFESTATE_ALIVE && nCurHpPercentage <= stDefUseMp.nUseAtPercentage)
				{
					LOG_WRITE(LOG_WARNING, "cur mp percentage = %d, use at %d", nCurHpPercentage, stDefUseMp.nUseAtPercentage);

					//We use a dummy message allocated on shard net engine. 
					//This is not really a 100% proper way, but its perfectly fine for now..

					CMsgStreamBuffer* pMsg = NEWMSG(0x704C, true);

					pMsg->Write<BYTE>((BYTE)nSlotIdx);
					pMsg->Write<WORD>(pItem->GetTypeID());

					CNetHelper::SendMsgToPC(m_pPC, pMsg);

					stDefUseMp.dwLastUseTime = GetTickCount();
					bUsedManaPill = true;
				}
			}
		}

		//TODO: Check bodymode?
		if (m_mapUseDefs[E_AUTOPOT_PILL_TYPE::ABNORMAL_STATUS].bEnabled && !bUsedStatusPill)
		{
			DWORD dwElapsedSinceLastUse = GetTickCount() - stDefUseStatus.dwLastUseTime;

			//dwElapsedSinceLastUse will be some high value with this math, coz 
			//until first usage its 0.. so diff huge
			if (dwElapsedSinceLastUse >= stDefUseStatus.nDelay && pItem->GetRefObjID() == stDefUseStatus.nRefItemID)
			{
				MOTIONSTATE eMotionState = m_pPC->GetMotionState();

				bool bNeedsHeal = false;

				CAbnormalStatusStorage& strg = m_pPC->GetAbnormalStatuses();

				if (
					eMotionState == MOTIONSTATE_STUN ||
					eMotionState == MOTIONSTATE_FROZEN ||
					eMotionState == MOTIONSTATE_SLEEP ||
					eMotionState == MOTIONSTATE_STONE || 
					strg.HasActiveStatus()
					)
				{
					bNeedsHeal = true;
				}

				if (!bNeedsHeal)
					continue;

				LIFESTATE eLifeState = m_pPC->GetLifeState();

				if (eLifeState == LIFESTATE_ALIVE)
				{
					LOG_WRITE(LOG_WARNING, "player needs to use abnormal status pill !");

					//We use a dummy message allocated on shard net engine. 
					//This is not really a 100% proper way, but its perfectly fine for now..

					CMsgStreamBuffer* pMsg = NEWMSG(0x704C, true);

					pMsg->Write<BYTE>((BYTE)nSlotIdx);
					pMsg->Write<WORD>(pItem->GetTypeID());
	
					CNetHelper::SendMsgToPC(m_pPC, pMsg);

					stDefUseStatus.dwLastUseTime = GetTickCount();
					bUsedStatusPill = true;
				}
			}
		}
	}
}