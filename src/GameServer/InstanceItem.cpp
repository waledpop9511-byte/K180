#include "pch.h"
#include "InstanceItem.h"

#include "../SilkCommonLib/MemoryUtility.h"

//Maybe, we can simply use normal mem update but this is the way jmx did so..

#define MAG_PARAM_MAX_COUNT 12
const DWORD dwSetItemPlusFnOffset = 0x00506AE0;

long long CInstanceItem::GetItemID64()
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x20, long);
}

BYTE CInstanceItem::GetPlus()
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x2C, BYTE);
}

void CInstanceItem::SetPlus(BYTE btValue)
{
	MEMUTIL_WRITE_BY_PTR_OFFSET(this, 0x2C, BYTE, btValue);
	*(DWORD*)(this + 8) |= 8; //not rly neeeded?
}

BYTE CInstanceItem::GetMagParamCount() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x58, BYTE);
}

void CInstanceItem::SetMagParamCount(BYTE btValue)
{
	MEMUTIL_WRITE_BY_PTR_OFFSET(this, 0x58, BYTE, btValue);
}

SItemMagParam* CInstanceItem::GetMagParams() const
{
	SItemMagParam* magParams = (SItemMagParam*)(this + 0x60);
	return magParams;
}

bool CInstanceItem::CanAddMagParam() const
{
	return (this->GetMagParamCount() < MAG_PARAM_MAX_COUNT);
}

bool CInstanceItem::AddMagParam(int nType, int nValue) 
{
	if (!this->CanAddMagParam())
		return false;

	int nParamIndex = this->GetMagParamCount();

	SItemMagParam& param = this->GetMagParams()[nParamIndex];
	param.nParamType = nType;
	param.nParamValue = nValue;

	this->SetMagParamCount(nParamIndex + 1);
}

void CInstanceItem::ResetMagParams()
{
	SItemMagParam* pMagParams = this->GetMagParams();

	for (int i = 0; i < MAG_PARAM_MAX_COUNT; i++)
	{
		SItemMagParam& param = pMagParams[i];
		param.nParamType = 0;
		param.nParamValue = 0;
	}

	this->SetMagParamCount(0);
}

CRefObjItem* CInstanceItem::GetRefObj() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x18, CRefObjItem*);
}