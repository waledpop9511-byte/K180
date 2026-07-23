#include "pch.h"
#include "AlchemyMisc.h"
#include "Enchant.h"

#define CGOBJPC_ALCHEMY_INFO_BASE_ADDR		0x2242

SEnchantItemInfo& CAlchemyMisc::GetEnchantItemInfo(CGObjPC* pPC, int nIndex)
{
	int nIndexAlign = (sizeof(SEnchantItemInfo) * nIndex);
	uintptr_t ptr = MEMUTIL_ADD_PTR(pPC, CGOBJPC_ALCHEMY_INFO_BASE_ADDR) + nIndexAlign;
	SEnchantItemInfo& ref = *(SEnchantItemInfo*)ptr;
	return ref;
}