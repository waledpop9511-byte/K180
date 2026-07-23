#include "pch.h"
#include "GPackageItem.h"

int CGPackageItem::GetRefPackageID() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(pData, 0x8, int);
}

std::string CGPackageItem::GetCodeName() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(pData, 0xC, std::string);
}