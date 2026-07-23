#include "pch.h"
#include "GItem.h"
#include "RefObjItem.h"
#include "STypeID.h"
#include "NetHelper.h"
#include "MsgStreamBuffer.h"

CGItem::FN_GET_STACK_COUNT CGItem::s_pfnGetStackCount;
CGItem::FN_SET_STACK_COUNT CGItem::s_pfnSetStackCount;

#define FN_GET_STACK_COUNT_FN_OFFSET		0x0049A150
#define FN_SET_STACK_COUNT_FN_OFFSET		0x0049A160
#define FN_WRITE_ITEM_INFO_TO_MSG_OFFSET	0x0048FB60
#define FN_REFRESH_ITEM_STATS_OFFSET		0x00495CA0
class CMsgStreamBuffer;

void CGItem::Setup()
{
	s_pfnGetStackCount = reinterpret_cast<FN_GET_STACK_COUNT>(FN_GET_STACK_COUNT_FN_OFFSET);
	s_pfnSetStackCount = reinterpret_cast<FN_SET_STACK_COUNT>(FN_SET_STACK_COUNT_FN_OFFSET);
}

int CGItem::GetStackCount()
{
	return s_pfnGetStackCount(this);
}

void CGItem::SetStackCount(int nCount)
{
	return s_pfnSetStackCount(this, nCount);
}

CInstanceItem* CGItem::GetInstance() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x34, CInstanceItem*);
}

int CGItem::GetDurability()
{
	CInstanceItem* pInstance = this->GetInstance();
	return MEMUTIL_READ_BY_PTR_OFFSET(pInstance, 0x38, int);
}

//TODO: Call the actual jmx func for db change tracker engine.
//For now, not needed as its only used for gold stuff.
void CGItem::SetDurability(int nValue)
{
	CInstanceItem* pInstance = this->GetInstance();
	MEMUTIL_WRITE_BY_PTR_OFFSET(pInstance, 0x38, int, nValue);
}

//use g_CStreamBufferUnk
void CGItem::WriteItemDataToMsg(void* pSteamBufferRelated, int eType)
{
	reinterpret_cast<void(__thiscall*)(CGItem*, void*, int)>(
		FN_WRITE_ITEM_INFO_TO_MSG_OFFSET)(this, pSteamBufferRelated, eType
			);
}

//CGItemCOSSummoner
void CGItem::WriteItemDataToMsg_COSSummoner(void* pStreamBufferUnk, int eType)
{
	reinterpret_cast<void(__thiscall*)(CGItem*, void*, int)>(
		0x00492D40)(this, pStreamBufferUnk, eType);
}

void CGItem::RefreshItemStats()
{
	const DWORD dwCallAddr = FN_REFRESH_ITEM_STATS_OFFSET;

	__asm pushad;
	__asm pushfd;

	__asm xor al, al;
	__asm mov ecx, this;
	__asm call dwCallAddr;

	__asm popfd;
	__asm popad;
}


int CGItem::GetItemDegree()
{
	if (this->IsEquip())
	{
		BYTE level = ((CRefObjItem*)this->GetRefObj())->GetReqLevel();
		if (level >= 131) return 15;
		if (level >= 121) return 14;
		if (level >= 118) return 13;
		if (level >= 111) return 12;
		if (level >= 101) return 11;
		if (level >= 90) return 10;
		if (level >= 76) return 9;
		if (level >= 64) return 8;
		if (level >= 52) return 7;
		if (level >= 42) return 6;
		if (level >= 32) return 5;
		if (level >= 24) return 4;
		if (level >= 16) return 3;
		if (level >= 8) return 2;
		return 1;
	}
	else
	return ((CRefObjItem*)this->GetRefObj())->GetItemExpendableDegree();
}

void CGItem::AppendItemDataToMsg(CMsgStreamBuffer* pDestMsg)
{
	CMsgStreamBuffer* pTmpMsg = CNetHelper::AllocMsg(0x0000, false);
	CNetHelper::BindStreamBufferWithMsg(pTmpMsg);

	if (this->IsContainerSummon() || this->IsSummonScroll())
		this->WriteItemDataToMsg_COSSummoner((void*)g_CStreamBufferUnk, 1);
	else
		this->WriteItemDataToMsg((void*)g_CStreamBufferUnk, 1);

	CNetHelper::FlushStreamBufferMsg(pTmpMsg);
	int nLen = pTmpMsg->GetWritePos() - 6;
	BYTE* pItemDataBuf = new BYTE[nLen];

	pTmpMsg->SetReadPos(6);
	pTmpMsg->Read(pItemDataBuf, nLen);

	pDestMsg->Write(pItemDataBuf, nLen);
	delete[] pItemDataBuf;
}