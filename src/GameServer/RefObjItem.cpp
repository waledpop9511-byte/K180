#include "pch.h"
#include "RefObjItem.h"

int CRefObjItem::GetMaxStack() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x198, int);
}

BYTE CRefObjItem::GetItemExpendableDegree() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x1A8, BYTE);
}

BYTE CRefObjItem::GetReqLevel() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0xB8, BYTE);
}