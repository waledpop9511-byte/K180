#include "pch.h"
#include "TrainingCampMember.h"

CInstanceTrainingCampMember* CTrainingCampMember::GetInstance() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x34, CInstanceTrainingCampMember*);
}