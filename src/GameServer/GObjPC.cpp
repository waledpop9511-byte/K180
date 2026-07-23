#include "pch.h"
#include "GObjPC.h"
#include "RefDataManager.h"
#include "ObjMgr.h"
#include "MsgStreamBuffer.h"
#include "InstanceDataManager.h"
#include "PcInstanceState.h"
#include "GObjPC_CosManager.h"
#include "NetHelper.h"
#include "PartyManager.h"
#include "ConfigMgr.h"
#include "TrainingCamp.h"
#include "Game.h"
#include "GStorage.h"
#include "InstanceDataManager.h"
#include "PcInstanceState.h"
#include "DbTriggerActions.h"


#include "../SilkCommonLib/MemoryUtility.h"

#define ADD_ITEM_EXT_FN_OFFSET						0x004EE370
#define UPDATE_VITAL_STATE_FN_OFFSET				0x0052AA30
#define OFFSET_GOLD_FN_OFFSET						0x004E4B60
#define TELEPORT_TO_FN_OFFSET						0x004DF590
#define OFFSET_SKILL_POINT_FN_OFFSET				0x004E4C60		
#define OFFSET_EXP_POINT_FN_OFFSET					0x004E5250
#define OFFSET_ENTER_PVP_FN_OFFSET					0x004F0E90
#define UPDATE_ZERK_POINTS_FN_OFFSET				0x004E4D00
#define ALLOC_MSG_FOR_PEER_FN_OFFSET				0x004E0830
#define SEND_MSG_TO_PEER_FN_OFFSET					0x004E0860
#define MUTATE_ITEM_AT_FN_OFFSET					0x004EFB60
#define TELEPORT_TO_TARGET_POINT_FN_OFFSET			0x004DF290
#define GET_ITEM_AT_MAIN_STORAGE_SLOT_FN_OFFSET		0x004A68E0
#define GET_GUILD_NAME_FN_OFFSET					0x004EA640
#define COUNT_EMPTY_INVENTORY_FN_OFFSET				0x004F15B0
//For any storage type (PC, Avatar).
#define GET_ITEM_AT_SLOT_FN_OFFSET					0x004B8000
#define GET_SELECTED_OBJECT_FN_OFFSET				0x005165F0
#define BROADCAST_MSG_TO_NEARBY_PLAYERS_FN_OFFSET	0x00484D90

#define REMOVE_ABNORMAL_STATUS_CALL_ADDR			0x004A5660

#define GET_PARTY_INFO_FN_OFFSET					0x004F09D0
#define SET_CUR_FREE_STAT_POINTS_FN_OFFSET			0x004F92F0
#define ADD_STR_INT_FN_OFFSET						0x00511470
#define UPDATE_HWAN_LEVEL_FN_OFFSET					0x004A9F40
#define UPDATE_SILK_FN_OFFSET						0x004F0940
 
CGObjPC::FN_ADD_ITEM_EXT CGObjPC::s_pfnAddItem_EXT;
CGObjPC::FN_UPDATE_VITAL_STATE CGObjPC::s_pfnUpdateVitalState;
CGObjPC::FN_OFFSET_GOLD CGObjPC::s_pfnOffsetGold;
CGObjPC::FN_TELEPORT_TO CGObjPC::s_pfnTeleportTo;
CGObjPC::FN_OFFSET_SKILL_POINT CGObjPC::s_pfnOffsetSkillPoint;
CGObjPC::FN_OFFSET_EXP_POINT CGObjPC::s_pfnOffsetExpPoint;
CGObjPC::FN_ENTER_PVP CGObjPC::s_pfnEnterPvp;
CGObjPC::FN_ALLOC_MSG_FOR_PEER CGObjPC::s_pfnAllocMsgForPeer;
CGObjPC::FN_SEND_MSG_TO_PEER CGObjPC::s_pfnSendMsgToPeer;
CGObjPC::FN_MUTATE_ITEM_AT CGObjPC::s_pfnMutateItemAt;
CGObjPC::FN_GETITEMATSTORAGESLOT CGObjPC::s_pfnGetItemAtStorageSlot;
CGObjPC::FN_GET_GUILD_NAME CGObjPC::s_pfnGetGuildName;
CGObjPC::FN_COUNT_EMPTY_INVENTORY CGObjPC::s_pfnCountEmptyInventory;
CGObjPC::FN_GET_PARTY_INFO CGObjPC::s_pfnGetPartyInfo;

void CGObjPC::SetupFunctionPointers()
{
	s_pfnAddItem_EXT = reinterpret_cast<FN_ADD_ITEM_EXT>(ADD_ITEM_EXT_FN_OFFSET);
	s_pfnUpdateVitalState = reinterpret_cast<FN_UPDATE_VITAL_STATE>(UPDATE_VITAL_STATE_FN_OFFSET);
	s_pfnOffsetGold = reinterpret_cast<FN_OFFSET_GOLD>(OFFSET_GOLD_FN_OFFSET);
	s_pfnTeleportTo = reinterpret_cast<FN_TELEPORT_TO>(TELEPORT_TO_FN_OFFSET);
	s_pfnOffsetSkillPoint = reinterpret_cast<FN_OFFSET_SKILL_POINT>(OFFSET_SKILL_POINT_FN_OFFSET);
	s_pfnOffsetExpPoint = reinterpret_cast<FN_OFFSET_EXP_POINT>(OFFSET_EXP_POINT_FN_OFFSET);
	s_pfnEnterPvp = reinterpret_cast<FN_ENTER_PVP>(OFFSET_ENTER_PVP_FN_OFFSET);
	s_pfnAllocMsgForPeer = reinterpret_cast<FN_ALLOC_MSG_FOR_PEER>(ALLOC_MSG_FOR_PEER_FN_OFFSET);
	s_pfnSendMsgToPeer = reinterpret_cast<FN_SEND_MSG_TO_PEER>(SEND_MSG_TO_PEER_FN_OFFSET);
	s_pfnMutateItemAt = reinterpret_cast<FN_MUTATE_ITEM_AT>(MUTATE_ITEM_AT_FN_OFFSET);
	s_pfnGetItemAtStorageSlot = reinterpret_cast<FN_GETITEMATSTORAGESLOT>(GET_ITEM_AT_MAIN_STORAGE_SLOT_FN_OFFSET);
	s_pfnGetGuildName = reinterpret_cast<FN_GET_GUILD_NAME>(GET_GUILD_NAME_FN_OFFSET);
	s_pfnCountEmptyInventory = reinterpret_cast<FN_COUNT_EMPTY_INVENTORY>(COUNT_EMPTY_INVENTORY_FN_OFFSET);
	s_pfnGetPartyInfo = reinterpret_cast<FN_GET_PARTY_INFO>(GET_PARTY_INFO_FN_OFFSET);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnOffsetExpPoint, CGObjPC::MyOffsetExpPoint);
	//DetourAttach(&(PVOID&)s_pfnOffsetGold, CGObjPC::MyOffsetGold);
	DetourAttach(&(PVOID&)s_pfnOffsetSkillPoint, CGObjPC::MyOffsetSkillPoint);
	
	//26.09.2022
	DetourAttach(&(PVOID&)s_pfnTeleportTo, CGObjPC::MyTeleportTo);

	//23.05.2025
	DetourAttach(&(PVOID&)s_pfnSendMsgToPeer, CGObjPC::MySendMsgToPeer);
	DetourTransactionCommit();
}

CInstancePC* CGObjPC::GetInstance() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x34, CInstancePC*);
}

RefObjPC* CGObjPC::GetRefObj() const
{
	CInstancePC* pInst = this->GetInstance();
	return MEMUTIL_READ_BY_PTR_OFFSET(pInst, 0x18, RefObjPC*);
}

//OK
BOOL CGObjPC::CanSendMessage()
{
	if (this->GetInstance() == NULL)
		return FALSE;

	//Get msg block state.

	try
	{
		CPcInstanceState* pPcState = g_pIDM->GetStateForPC(this);
		if (pPcState != NULL)
		{
			int nSpawnTime = pPcState->GetInt(E_PC_INSTANCE_STATE_INT::CREATE_TIME_STAMP);
			
			//Not yet spawned.
			if (nSpawnTime == 0)
				return FALSE;

			int nElapsedSinceCreate = GetTickCount() - nSpawnTime;

			//LOG_WRITE(LOG_WARNING, "%s - nElapsedSinceCreate = %d", __FUNCTION__, nElapsedSinceCreate);

			//Cannot send anything for 2.5 seconds after 'object created' - TODO:
			//better check for this.
			if (nElapsedSinceCreate < 2500)
				return TRUE; //WARNING !!! FOR TESTING !!!!!!!!!!! WARNING

			return TRUE;
		}
		else
		{
			LOG_WRITE(LOG_WARNING, "%s - wtf? failed to get PC state from instance data mgr!", __FUNCTION__);
			return FALSE;
		}	
	}
	catch (...)
	{
		LOG_WRITE(LOG_WARNING, "%s - Exception occoured.", __FUNCTION__);
		return FALSE;
	}

	return FALSE;
}

//Actually RefObjChar aligned (0x18[pos of CRefObjPC + 0x6C))
WORD CGObjPC::GetCurFreeStatPoints()
{
	CInstancePC* pInst = this->GetInstance();
	return MEMUTIL_READ_BY_PTR_OFFSET(pInst, 0x84, WORD);
}

//Actually RefObjChar aligned (0x18[pos of CRefObjPC + 0x6C))
void CGObjPC::SetCurFreeStatPoints(WORD wAmount)
{
	/*
	CInstancePC* pInst = this->GetInstance();
	MEMUTIL_WRITE_BY_PTR_OFFSET(pInst, 0x84, WORD, wAmount);
	*/

	const DWORD dwCallAddr = SET_CUR_FREE_STAT_POINTS_FN_OFFSET;
	DWORD dwTmpAmount = wAmount;
	CInstancePC* pInst = this->GetInstance();

	__asm pushad;
	__asm pushfd;

	__asm mov eax, pInst;
	__asm mov ecx, dwTmpAmount;
	__asm call dwCallAddr;

	__asm popfd;
	__asm popad;
}

void CGObjPC::AddStrInt(WORD wStr, WORD wInt)
{
	const DWORD dwCallAddr = ADD_STR_INT_FN_OFFSET;

	DWORD dwTmpStr = wStr;
	DWORD dwTmpInt = wInt;

	this->SetCurFreeStatPoints(this->GetCurFreeStatPoints() + wStr + wInt);

	__asm pushad;
	__asm pushfd;

	//int
	__asm push dwTmpInt;

	//str
	__asm mov eax, dwTmpStr;

	__asm mov ebx, this;
	__asm call dwCallAddr;

	__asm popfd;
	__asm popad;
}

int CGObjPC::GetDBID() const
{
	CInstancePC* pInstance = GetInstance();
	if (pInstance == NULL)
		return -1;

	return MEMUTIL_READ_BY_PTR_OFFSET(pInstance, 0x20, int);
}

/* 1 = Success, any other value = failure aka error code */
DWORD CGObjPC::AddItem(DWORD dwStorageType, LPCSTR lpszCodename, int nCount, BYTE btPlusValue, bool bVarianceRand, std::list<SMagParamAddInfo>& lstMagParams)
{
	DWORD dwResultCode = 0;
	s_pfnAddItem_EXT(
		this,
		dwStorageType,
		lpszCodename,
		nCount,
		dwResultCode,
		0, 
		(BOOL)bVarianceRand,
		0,
		btPlusValue,
		lstMagParams,
		1,
		0,
		0);
	return dwResultCode;
}

CGItem* CGObjPC::AddItemWithObjResult(DWORD& dwResCode, E_STORAGE_TYPE::Enum eStorageType, const std::string& strCodename, int nCount, BYTE btPlusValue, bool bRandomizeVariance, std::list<SMagParamAddInfo>& lstMagParams)
{
	dwResCode = 0;
	CGItem* pItem = (CGItem*)s_pfnAddItem_EXT(
		this,
		eStorageType,
		strCodename.c_str(),
		nCount,
		dwResCode,
		0,
		(BOOL)bRandomizeVariance,
		0,
		btPlusValue,
		lstMagParams,
		1,
		0,
		0);
	return pItem;
}


void CGObjPC::DealDamage(int nReasonMask, int nAmount)
{
	s_pfnUpdateVitalState(this, NULL, nAmount, 0, nReasonMask, 0);
}

void CGObjPC::AddGold(int nAmount, bool bShowDeliveryMsg)
{
	//Special cases (like 25) - 19, 20, 21... they are related to 100 000 and 200 000 
	s_pfnOffsetGold(this, nAmount, 25, true, bShowDeliveryMsg);
}

//see vft later
void CGObjPC::TeleportTo(SWorldID& stWorldID, STeleportPos stTeleportPos)
{
	s_pfnTeleportTo(this, stWorldID, stTeleportPos, 2);
}

void CGObjPC::AddSkillPoints(int nAmount)
{
	s_pfnOffsetSkillPoint(this, nAmount, 1);
}

void CGObjPC::AddExpPoints(DWORD64 qwLevelExp, DWORD64 qwSpExp)
{
	DWORD dwUnk = 0;
	s_pfnOffsetExpPoint(this, 0, qwLevelExp, qwSpExp, dwUnk);
}

void CGObjPC::SetPvpState(BYTE btState)
{
	s_pfnEnterPvp(this, btState);
}

void CGObjPC::TeleportToOwnPos()
{
	if (!this->CanSendMessage())
		return;

	SWorldID stWorldID;
	SPosInfo posInfo;

	this->GetWorldID(stWorldID);
	this->GetPosInfo(posInfo);

	this->TeleportTo(stWorldID, posInfo);
}

//userpurge 0x004A9F40, member of CGObjChar, but defined @ IGObj, but what CGObjPC does is
//only sending packet to player, so need to cal CGObjChar one... userpurge, some mess.
void CGObjPC::UpdateHwanLevel(BYTE btNewLevel)
{
	DWORD dwCallAddr = UPDATE_HWAN_LEVEL_FN_OFFSET;
	__asm pushad;
	__asm pushfd;

	//reordered for ebp...
	__asm mov ecx, this;
	__asm push btNewLevel;

	//ebp must be assigned after pushing btNewLevel otherwise it will fail.
	__asm mov ebp, NULL;

	//this func is a member of CGObjPC/CGObjChar, also defined @ IGObj, but well the one @ CGObjPC seem
	//to only send packet. TODO: Move this shit to proper place, but well its userpurge func so FUCK..
	__asm call dwCallAddr;

	__asm popfd;
	__asm popad;
}

void CGObjPC::UpdateZerkLevel(int nAmount, BYTE btUnk1)
{
	__asm pushad;
	__asm pushfd;

	//Temporal, for resister size to match.
	__asm movzx esi, btUnk1;
	
	//Arg3, btUnk1
	__asm push esi;

	//Arg2, nAmount
	__asm mov esi, nAmount;

	//Arg1, CGObjPC ptr
	__asm mov eax, this;


	__asm mov edx, UPDATE_ZERK_POINTS_FN_OFFSET;
	__asm call edx;

	__asm popfd;
	__asm popad;
}


void CGObjPC::UpdateSilk(int nSilk, int nSilkGift, int nSilkPoint, bool bSendPacket)
{
	const DWORD dwCallAddr = UPDATE_SILK_FN_OFFSET;

	__asm movzx eax, bSendPacket;

	__asm push eax;
	__asm mov esi, this;
	__asm mov ecx, nSilkPoint;
	__asm mov edx, nSilkGift;
	__asm mov eax, nSilk;

	__asm call dwCallAddr;
}

CMsgStreamBuffer* CGObjPC::AllocMsgForPeer(WORD wMsgID)
{
	return s_pfnAllocMsgForPeer(this, wMsgID);
}

void CGObjPC::SendMsgToPeer(CMsgStreamBuffer* pMsg)
{
	try
	{
		if (this->IsPC())
		{
			s_pfnSendMsgToPeer(this, pMsg);
		}
		else
		{
			LOG_WRITE(LOG_WARNING, "%s - trying to send msg to non-pc, msgid 0x%x", __FUNCTION__, pMsg->GetID());
		}
	}
	catch (...)
	{
		LOG_WRITE(LOG_WARNING, "%s - exception occoured", __FUNCTION__);
	}
}

BOOL CGObjPC::MutateItemAt(int nSlotIndex, const char* szNewCodeName)
{
	return s_pfnMutateItemAt(this, nSlotIndex, szNewCodeName);
}

void CGObjPC::TeleportToTown()
{
	try
	{
		const DWORD dwCallAddr = TELEPORT_TO_TARGET_POINT_FN_OFFSET;

		__asm pushad;
		__asm pushfd;

		__asm push 0;
		__asm mov eax, dword ptr[this];
		__asm call dwCallAddr;

		__asm popfd;
		__asm popad;
	}
	catch (...)
	{
		LOG_WRITE(LOG_WARNING, "%s - exception occoured on teleport to town", __FUNCTION__);
	}
}

void CGObjPC::Ressurect(float fRecoverHpMult, float fRecoverMpMult)
{
	//Ressurect first..
	const DWORD dwCallAddr = TELEPORT_TO_TARGET_POINT_FN_OFFSET;

	__asm pushad;
	__asm pushfd;

	__asm push 1;
	__asm mov eax, dword ptr[this];
	__asm call dwCallAddr;

	__asm popfd;
	__asm popad;

	//Update HP MP
	this->UpdateHpMp(this->GetMaxHealth() * fRecoverHpMult, this->GetMaxMana() * fRecoverMpMult);
}

void CGObjPC::UpdateHpMp(int nHp, int nMp)
{
	reinterpret_cast<void(__stdcall*)(CGObjPC*, int, int, int)>(0x004A86A0)(this, nHp, nMp, 8);
}

IGObj* CGObjPC::GetItemAtStorageSlot(int nSlotIndex)
{
	return s_pfnGetItemAtStorageSlot(this, nSlotIndex);
}

IGObj* CGObjPC::GetItemAtAvatarSlot(int nSlotIndex)
{
	IGObj* pRes = NULL;
	DWORD dwAddr = (DWORD)(this) + 0x1C34;

	DWORD dwCallAddr = GET_ITEM_AT_SLOT_FN_OFFSET;

	__asm pushad;
	__asm pushfd;

	__asm push nSlotIndex;
	__asm mov esi, dwAddr;
	__asm call dwCallAddr;
	__asm mov pRes, eax;

	__asm popfd;
	__asm popad;

	return pRes;
}


void CGObjPC::SetExpGainRatio(float fltRatio)
{
	MEMUTIL_WRITE_BY_PTR_OFFSET(this, 0x2280, float, fltRatio);
}

float CGObjPC::GetExpGainRatio()
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x2280, float);
}

CGuild* CGObjPC::GetGuild() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x1CBC, CGuild*);
}

CTrainingCamp* CGObjPC::GetTrainingCamp() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x1CCC, CTrainingCamp*);
}

void __fastcall CGObjPC::MyOffsetExpPoint(CGObjPC* pPC, void* /* dummy edx*/, DWORD dwExpSourceObjUniqueID, long long qwLevelExp, long long qwSkillExp, DWORD& dwUnk)
{
#define RES_SCROLL_RET_ADDR		0x004A0017
#define RES_SKILL_RET_ADDR		0x0046CCEE

	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	//LOG_WRITE(LOG_WARNING, "ExpPoint ret addr = 0x%x", dwRetAddr);

	SPosInfo posInfo;
	pPC->GetPosInfo(posInfo);

	SPartyInfo stPartyInfo;
	pPC->GetPartyInfo(stPartyInfo);

	bool bApplyPartyHwidBonus = false;
	bool bIsChina = pPC->GetRefObjID() < 2000;
	BYTE btMyLevel = pPC->GetLevel();

	SMiscConfig* pstMiscCfg = CConfigMgr::GetMiscConfig();
	CPcInstanceState* pMyState = g_pIDM->GetStateForPC(pPC);

	if (stPartyInfo.dwMemberCount > 0 && pMyState != NULL)
	{
		const std::string strMyHwid = pMyState->GetString(E_PC_INSTANCE_STATE_STRING::HWID);

		__VEC_PARTY_MEMBER_JID_IT itJid = stPartyInfo.vMemberJIDs.begin();
		
		for (; itJid != stPartyInfo.vMemberJIDs.end(); itJid++)
		{
			CGObjPC* pCurPlayer = CObjMgr::GetPlayerByJID(*itJid);
			if (pCurPlayer == NULL)
				continue;

			BYTE btCurPlayerLvl = pCurPlayer->GetLevel();
			int nLevelDiff = std::abs(btMyLevel - btCurPlayerLvl);

			if (nLevelDiff > pstMiscCfg->nSamePartyHwidExpModMaxLvlDiff)
				continue;

			CPcInstanceState* pCurState = g_pIDM->GetStateForPC(pCurPlayer);
			if (pCurState == NULL)
				continue;

			SPosInfo stCurPosInfo;
			pCurPlayer->GetPosInfo(stCurPosInfo);

			std::string strCurHwid = pCurState->GetString(E_PC_INSTANCE_STATE_STRING::HWID);
			if (strcmp(strCurHwid.c_str(), strMyHwid.c_str()) != 0 && stCurPosInfo.wRegionID == posInfo.wRegionID)
			{
				bApplyPartyHwidBonus = true;
				break;
			}
		}
	}


	SCustomExpRateRegionsDbRecord stCustomExp;
	bool bHasCustomExp = CRefDataManager::TryGetCustomExpRateInThisRegion(posInfo.wRegionID, stCustomExp);

	if (dwRetAddr != RES_SCROLL_RET_ADDR && dwRetAddr != RES_SKILL_RET_ADDR)
	{
		if (bHasCustomExp)
		{
			if (qwLevelExp > 0)
				qwLevelExp *= stCustomExp.fExpRate;

			if (qwSkillExp > 0)
				qwSkillExp *= stCustomExp.fSpRate;

			//Map exp boost in effect, dont add party hwid buff.
			s_pfnOffsetExpPoint(pPC, dwExpSourceObjUniqueID, qwLevelExp, qwSkillExp, dwUnk);
			return;
		}

		if (bApplyPartyHwidBonus)
		{
			if (qwLevelExp > 0)
				qwLevelExp *= (bIsChina) ? pstMiscCfg->fSamePartyHwidExpModForCH : pstMiscCfg->fSamePartyHwidExpModForEU;
			if (qwSkillExp > 0)
				qwSkillExp *= (bIsChina) ? pstMiscCfg->fSamePartyHwidExpModForCH : pstMiscCfg->fSamePartyHwidExpModForEU;

			s_pfnOffsetExpPoint(pPC, dwExpSourceObjUniqueID, qwLevelExp, qwSkillExp, dwUnk);
			return;
		}
	}

	s_pfnOffsetExpPoint(pPC, dwExpSourceObjUniqueID, qwLevelExp, qwSkillExp, dwUnk);
}

#if 1 == 0
void __fastcall CGObjPC::MyOffsetGold(CGObjPC* pPC, void* /* dummy edx */, long long llAmount, BYTE btReason, bool bSendUpdateMsg, bool bShowDeliveryMsg)
{
	SPosInfo posInfo;
	pPC->GetPosInfo(posInfo);

	SCustomExpRateRegionsDbRecord stCustomExp;
	bool bHasCustomExp = CRefDataManager::TryGetCustomExpRateInThisRegion(posInfo.wRegionID, stCustomExp);

	if (!bHasCustomExp)
	{
		s_pfnOffsetGold(pPC, llAmount, btReason, bSendUpdateMsg, bShowDeliveryMsg);
		return;
	}


	if(llAmount > 0)
		lAmount = llAmount * stCustomExp.fGoldRate;

	s_pfnOffsetGold(pPC, llAmount, btReason, bSendUpdateMsg, bShowDeliveryMsg);
}
#endif


void __fastcall CGObjPC::MyOffsetSkillPoint(CGObjPC* pPC, void* /* dummy edx*/, int nSpToAdd, BYTE btUnk)
{
	//LOG_WRITE(LOG_WARNING, "SkillPoint ret addr = 0x%x", (DWORD)REMODEL_GET_RETURN_ADDRESS());
#define ADHOC_SKILL_RESTORE_SCROLL_RET_ADDR_1	0x0059FD09
#define ADHOC_SKILL_RESTORE_SCROLL_RET_ADDR_2	0x0059FF2B
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
	
	if (dwRetAddr == ADHOC_SKILL_RESTORE_SCROLL_RET_ADDR_1 || dwRetAddr == ADHOC_SKILL_RESTORE_SCROLL_RET_ADDR_2)
	{
		s_pfnOffsetSkillPoint(pPC, nSpToAdd, btUnk);
		return;
	}

	if (nSpToAdd <= 0)
	{
		s_pfnOffsetSkillPoint(pPC, nSpToAdd, btUnk);
		return;
	}

	SPosInfo posInfo;
	pPC->GetPosInfo(posInfo);

	SCustomExpRateRegionsDbRecord stCustomExp;
	bool bHasCustomExp = CRefDataManager::TryGetCustomExpRateInThisRegion(posInfo.wRegionID, stCustomExp);

	if (bHasCustomExp)
	{
		if (nSpToAdd > 0)
			nSpToAdd *= stCustomExp.fSpRate;
	}

	s_pfnOffsetSkillPoint(pPC, nSpToAdd, btUnk);
}

//-1 for end slot idx = inv max size
int CGObjPC::CountEmptyInventory(int nStartSlotIdx, int nEndSlotIdx)
{
	WORD wResCode = 1;
	int nRes = 0;

	int nTmpRes = s_pfnCountEmptyInventory(this, E_STORAGE_TYPE::PC_STORAGE, wResCode, nStartSlotIdx, nEndSlotIdx);

	if (wResCode == 1)
		nRes = nTmpRes;

	return nRes;
}

BYTE CGObjPC::GetRace()
{
	CInstancePC* pInst = this->GetInstance();
	CRefObj* pRefObj = MEMUTIL_READ_BY_PTR_OFFSET(pInst, 0x18, CRefObj*);
	return MEMUTIL_READ_BY_PTR_OFFSET(pRefObj, 0x88, BYTE);
}

IGObj* CGObjPC::GetSelectedObject()
{
	IGObj* pRes = NULL;

	const DWORD dwCallAddr = GET_SELECTED_OBJECT_FN_OFFSET;

	__asm pushad;
	__asm pushfd;
	__asm mov eax, this;
	__asm call dwCallAddr;
	__asm mov pRes, eax;
	__asm popfd;
	__asm popad;

	return pRes;
}

BYTE CGObjPC::GetPvpMode() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x21EC, BYTE);
}

CGObjPC_COSManager& CGObjPC::GetCosManager() const
{
	DWORD dwAddr = (DWORD)((DWORD)this + 0x1CE8);
	//LOG_WRITE(LOG_WARNING, "dwAddr = 0x%x", dwAddr);
	CGObjPC_COSManager& instCosMgr = *(CGObjPC_COSManager*)(dwAddr);
	return instCosMgr;
}

void CGObjPC::BroadcastMsgToNearbyPlayers(CMsgStreamBuffer* pMsg)
{
	const DWORD dwCallAddr = BROADCAST_MSG_TO_NEARBY_PLAYERS_FN_OFFSET;
	SWorldID* pstWorldID = new SWorldID();

	__asm mov esi, this;
	__asm mov edi, pMsg;
	__asm mov ecx, pstWorldID;
	__asm call dwCallAddr;
}

CAbnormalStatusStorage& CGObjPC::GetAbnormalStatuses() const
{
	DWORD dwAddr = (DWORD)((DWORD)this + 0xD3C);
	CAbnormalStatusStorage& ref = *(CAbnormalStatusStorage*)dwAddr;
	return ref;
}


void CGObjPC::RemoveAbnormalStatus(BYTE btIndex)
{
	const DWORD dwCallAddr = REMOVE_ABNORMAL_STATUS_CALL_ADDR;
	//DWORD dwSelf = (DWORD)this;

	__asm mov esi, this;
	__asm add esi, 0xD30;
	__asm mov dl, btIndex;
	__asm call dwCallAddr;
}

BOOL CGObjPC::GetPartyInfo(SPartyInfo& pstResult)
{
	return s_pfnGetPartyInfo(this, pstResult);
}

bool __fastcall CGObjPC::MyTeleportTo(CGObjPC* pPC, void* /* dummy edx */, SWorldID& stWorldID, STeleportPos stTeleportPos, int unk1)
{
	//=========================================================================
	STeleportLayerRedirectDbRecord stLayerRedirRecord;

	bool bFoundRedir = CRefDataManager::TryFindTeleportLayerRedirectRecord(
		stLayerRedirRecord, stWorldID.wWorldID, stWorldID.wLayerID, stTeleportPos.wRegionID
	);

	if (bFoundRedir)
	{
		stWorldID.wLayerID = stLayerRedirRecord.wNewLayerID;
		//...  check stuff on stCurPlayerWorldID / stCurPlayerPosInfo and modify target (stWorldID, stTeleportPos) ?
		return s_pfnTeleportTo(pPC, stWorldID, stTeleportPos, unk1);
	}

	//=========================================================================
	STeleportRegionLvlLayerRedirectDbRecord stRegLvlRecord;

	bFoundRedir = CRefDataManager::TryFindRegionLvlLayerRedirectRecord(
		stRegLvlRecord, stTeleportPos.wRegionID, pPC->GetMaxLevel()
	);

	if (bFoundRedir)
	{
		LOG_WRITE(LOG_WARNING, "%s - tp player lvl %d to layer %d (target region %d)",
			__FUNCTION__, pPC->GetMaxLevel(), stRegLvlRecord.wRedirLayerID, stRegLvlRecord.wRegionID
		);

		stWorldID.wLayerID = stRegLvlRecord.wRedirLayerID;
		return s_pfnTeleportTo(pPC, stWorldID, stTeleportPos, unk1);
	}

	//=========================================================================
	if (!bFoundRedir && CRefDataManager::IsExistRegionLvllayerRedirectRecord(stTeleportPos.wRegionID))
	{
		//No level range / layer mapping found, but rule for this region exist, so teleport to town !
		pPC->TeleportToTown();

		return true; //not sure, maybe, return false if it fails !
	}

	//=========================================================================

	//=========================================================================
	STeleportRegionJobLayerRedirectDbRecord stRegJobRecord;

	bFoundRedir = CRefDataManager::TryFindRegionJobLayerRedirectRecord(
		stRegJobRecord, stTeleportPos.wRegionID, pPC->GetJobState()
	);

	if (bFoundRedir)
	{
		LOG_WRITE(LOG_WARNING, "%s - tp player job %d to layer %d (target region id %d)",
			__FUNCTION__, pPC->GetJobState(), stRegJobRecord.wRedirLayerID, stRegJobRecord.wRegionID
		);

		//world
		stWorldID.wLayerID = stRegJobRecord.wRedirLayerID;

		//pos
		stTeleportPos.wRegionID = stRegJobRecord.wRedirRegionID;
		stTeleportPos.fltX = stRegJobRecord.fRedirPosX;
		stTeleportPos.fltY = stRegJobRecord.fRedirPosY;
		stTeleportPos.fltZ = stRegJobRecord.fRedirPosZ;

		return s_pfnTeleportTo(pPC, stWorldID, stTeleportPos, unk1);
	}

	
	return s_pfnTeleportTo(pPC, stWorldID, stTeleportPos, unk1);
}



CParty* CGObjPC::GetParty() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x1CB8, CParty*);
}

void CGObjPC::ForceDisconnect()
{
#define ADHOC_FN_LOGOUT_USER_FN_CALL_OFFSET		0x0050EF70

	//TODO: Move me to session mgr or smth...
	const DWORD dwCallAddr = ADHOC_FN_LOGOUT_USER_FN_CALL_OFFSET;

	//Logout user from gs..

	__asm pushad;
	__asm pushfd;

	__asm push 0;
	__asm mov esi, this;
	__asm call dwCallAddr;

	__asm popfd;
	__asm popad;

	CMsgStreamBuffer* pShardMsgFirst = NEWMSG(0x7005, false);
	pShardMsgFirst->Write<int>(this->GetJID());
	pShardMsgFirst->Write<BYTE>(4);
	CNetHelper::SendMsgToSM(pShardMsgFirst);
}

__SLevelData* CGObjPC::GetLevelData() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x1CB0, __SLevelData*);
}

CFleaMarket* CGObjPC::GetFleaMarket() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x1CC4, CFleaMarket*);
}

void CGObjPC::SetFleaMarket(CFleaMarket* pMarket)
{
	MEMUTIL_WRITE_BY_PTR_OFFSET(this, 0x1CC4, CFleaMarket*, pMarket);
}

WORD CGObjPC::GetStrength() const
{
	CInstancePC* pInstance = this->GetInstance();
	return MEMUTIL_READ_BY_PTR_OFFSET(pInstance, 0x74, WORD);
}

WORD CGObjPC::GetIntellect() const
{
	CInstancePC* pInstance = this->GetInstance();
	return MEMUTIL_READ_BY_PTR_OFFSET(pInstance, 0x76, WORD);
}

CFleaMarket* CGObjPC::GetFleaMarket()
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x1CC4, CFleaMarket*);
}

long long CGObjPC::GetRemainGold() const
{
	CInstancePC* pInstance = this->GetInstance();
	return MEMUTIL_READ_BY_PTR_OFFSET(pInstance, 0x78, long long);
}

int __fastcall CGObjPC::MySendMsgToPeer(CGObjPC* pPC, void* /* dummy edx */, CMsgStreamBuffer* pMsg)
{
	int nReadPos = pMsg->GetReadPos();

	pMsg->SetReadPos(10);
	WORD wInnerMsgID = pMsg->Read<WORD>();

	if (wInnerMsgID == 0xB0B3)
	{
		CPcInstanceState* pState = g_pIDM->GetStateForPC(pPC);
		if (pState != NULL)
		{
			if (pState->GetBool(E_PC_INSTANCE_STATE_BOOL::STALLNET_BLOCK_STALL_TALK_ACK))
			{
				pMsg->SetReadPos(pMsg->GetWritePos());
				CNetHelper::FreeMsg(pMsg);
				return NULL;
			}
		}
	}

	//old trijob - tp to own pos when changing alias
	if (wInnerMsgID == 0xB0E3)
	{
		BYTE btResult = pMsg->Read<BYTE>();
		if (btResult == 1)
		{
			BYTE bt2 = pMsg->Read<BYTE>();
			if (bt2 != 0)
			{
				pMsg->SetReadPos(nReadPos);
				DWORD res = s_pfnSendMsgToPeer(pPC, pMsg);
				//pPC->TeleportToOwnPos();
				SInstantCharReloadDbRecord record;
				record.nID = -1;
				record.nCharID = pPC->GetDBID();

				CDbTriggerActions::PushDeliveryCharReload(record);
				return res;
			}
		}
	}

	if (wInnerMsgID == 0x30C8)
	{
		try
		{
			int nUniqueID = pMsg->Read<int>();
			int u1 = pMsg->Read<int>();
			int u2 = pMsg->Read<int>();
			int u3 = pMsg->Read<int>();

			//int nInvSizeReadPos = pMsg->GetReadPos();
			BYTE btInvSize = pMsg->Read<BYTE>();

			IGObj* pObject = CGame::GetObjByGameID(nUniqueID);
			if (pObject != NULL)
			{
				if (pObject->IsCart())
				{
					CGStorage* pStorage = (CGStorage*)pObject->GetStorage(E_STORAGE_TYPE::PC_STORAGE);
					pStorage->nMaxSlots = pStorage->nCurSlots;
					BYTE* pBuffer = pMsg->GetBuffer();
					MEMUTIL_WRITE_BY_PTR_OFFSET(pBuffer, 0x1A, BYTE, pStorage->nCurSlots);
				}
			}
		}
		catch (...)
		{
		}
	}

	pMsg->SetReadPos(nReadPos);
	return s_pfnSendMsgToPeer(pPC, pMsg);
}