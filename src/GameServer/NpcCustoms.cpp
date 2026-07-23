#include "pch.h"
#include "NpcCustoms.h"
#include "IGObj.h"
#include "RefDataManager.h"
#include "GObjPC.h"
#include "ConfigMgr.h"
#include "InstanceDataManager.h"
#include "PcInstanceState.h"
#include "ObjMgr.h"
#include "MsgStreamBuffer.h"
#include "Game.h"
#include "GObjPC_COSManager.h"
#include "GObjMisc.h"

CNpcCustoms::FN_CGOBJ_ADD_AVAILABLE_INTERACTION CNpcCustoms::s_pfnCGObj_AddAvailableInteraction;
CNpcCustoms::FN_CGOBJ_SELECT_REQUEST CNpcCustoms::s_pfnCGObj_SelectRequest;

#define FN_CGOBJ_ADD_AVAILABLE_INTERACTION_OFFSET	0x00484E40
#define FN_CGOBJ_SELECT_REQUEST_OFFSET				0x0052B040

void CNpcCustoms::Setup()
{
	s_pfnCGObj_AddAvailableInteraction = reinterpret_cast<FN_CGOBJ_ADD_AVAILABLE_INTERACTION>(
		FN_CGOBJ_ADD_AVAILABLE_INTERACTION_OFFSET);

	s_pfnCGObj_SelectRequest = reinterpret_cast<FN_CGOBJ_SELECT_REQUEST>(
		FN_CGOBJ_SELECT_REQUEST_OFFSET
		);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCGObj_AddAvailableInteraction, MyCGObj_AddAvailableInteraction);
	DetourAttach(&(PVOID&)s_pfnCGObj_SelectRequest, MyCGObj_SelectRequest);
	DetourTransactionCommit();
}

BOOL __fastcall CNpcCustoms::MyCGObj_AddAvailableInteraction(IGObj* pObj, void* /* dummy edx */, int nInteractionID)
{
	class CInstance;
	CInstance* pInst = MEMUTIL_READ_BY_PTR_OFFSET(pObj, 0x34, CInstance*);

	if (pObj != NULL && pInst != NULL)
	{
		bool bIsDisabled = CRefDataManager::IsInteractionModeDisabled(pObj, nInteractionID);

		//printf("%s - codename = %s interaction = %d disabled = %d", __FUNCTION__, pObj->GetCodeName(), nInteractionID, bIsDisabled);

		if (bIsDisabled)
		{
			LOG_WRITE(LOG_NORMAL, "%s - Disable interaction mode %d for codename %s", __FUNCTION__, nInteractionID, pObj->GetCodeName());
			return TRUE;
		}
	}

	return s_pfnCGObj_AddAvailableInteraction(pObj, nInteractionID);
}

void* __fastcall CNpcCustoms::MyCGObj_SelectRequest(IGObj* pTarget, CGObjPC* pPC)
{
	if (pTarget == NULL)
		return s_pfnCGObj_SelectRequest(pTarget, pPC);

	if(!CRefDataManager::IsSpecialTradeGoodsNpc(pTarget))
		return s_pfnCGObj_SelectRequest(pTarget, pPC);

	//Check if daily trade count limit is enabled.
	SJobCustomConfig* pstJobCfg = CConfigMgr::GetJobConfig();
	if (!pstJobCfg->bEnableTradeCountLimit)
		return s_pfnCGObj_SelectRequest(pTarget, pPC);

	CPcInstanceState* pState = g_pIDM->GetStateForPC(pPC);
	if (pState == NULL)
		return s_pfnCGObj_SelectRequest(pTarget, pPC);

	CMiscDBSet* pDbSet = CDbMgr::GetMiscDbSet();

	const std::string& strHwid = pState->GetString(E_PC_INSTANCE_STATE_STRING::HWID);
	const int nCharID = pPC->GetDBID();

	//global per-hwid
	int nMyDailyTradeCountByHwid = pDbSet->GetTodayTradeCountByHwid(strHwid.c_str());
	pState->SetInt(E_PC_INSTANCE_STATE_INT::TODAY_TRADE_COUNT_PER_HWID, nMyDailyTradeCountByHwid);

	//per this char dbid
	int nMyDailyTradeCountByCharID = pDbSet->GetTodayTradeCountByCharID(nCharID);
	pState->SetInt(E_PC_INSTANCE_STATE_INT::TODAY_TRADE_COUNT_FOR_CHARID, nMyDailyTradeCountByCharID);

	return s_pfnCGObj_SelectRequest(pTarget, pPC);

	/*
	//printf("%s - my trade count %d, limit %d, hwid %s", __FUNCTION__, nMyDailyTradeCount, nDailyTradeLimit, strHwid.c_str());

	if (nMyDailyTradeCount < nDailyTradeLimit)
		return s_pfnCGObj_SelectRequest(pTarget, pPC);

	//printf("%s - user has reached its daily trade limit !!! npc open req blocked", __FUNCTION__);

	//Unbug client. If you don't send this, player wont be able to select any objects after this one.
	CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0xB045);
	pMsg->Write<BYTE>(0x02);
	pMsg->Write<WORD>(0x00);
	pPC->SendMsgToPeer(pMsg);

	//Notify player, maybe change this to other msg type (quest msg?).
	CMsgStreamBuffer* pNoticeMsg = pPC->AllocMsgForPeer(0x3026);
	pNoticeMsg->Write<BYTE>(0x07);
	pNoticeMsg->WriteStringA("Daily trade count limit reached.");
	pPC->SendMsgToPeer(pNoticeMsg);
	*/


}