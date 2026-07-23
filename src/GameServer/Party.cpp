#include "pch.h"
#include "Party.h"

int CParty::GetID() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x08, int);
}