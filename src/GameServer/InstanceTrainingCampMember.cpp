#include "pch.h"
#include "InstanceTrainingCampMember.h"

int CInstanceTrainingCampMember::GetCharID() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x1C, int);
}

int CInstanceTrainingCampMember::GetPoints() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x54, int);
}

void CInstanceTrainingCampMember::SetPoints(int nAmount)
{
	MEMUTIL_WRITE_BY_PTR_OFFSET(this, 0x54, int, nAmount);
}