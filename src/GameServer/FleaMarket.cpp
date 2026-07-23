#include "pch.h"
#include "FleaMarket.h"
#include "GObjPC.h"

int CFleaMarket::GetOwnerGID() const
{
	CGObjPC* pOwner = MEMUTIL_READ_BY_PTR_OFFSET(this, 0x0C, CGObjPC*);
	if (pOwner == NULL)
		return -1;

	return pOwner->GetGameID();
}

bool CFleaMarket::IsOpen() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x48, BOOL) == TRUE;
}