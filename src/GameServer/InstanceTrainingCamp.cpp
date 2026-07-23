#include "pch.h"
#include "InstanceTrainingCamp.h"

int CInstanceTrainingCamp::GetID() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x18, int);
}