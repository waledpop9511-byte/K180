#include "pch.h"
#include "TrainingCamp.h"

CTrainingCampMember* CTrainingCamp::GetMemberInfo(int nCharID)
{
	return reinterpret_cast<CTrainingCampMember * (__thiscall*)(CTrainingCamp*, int)>(0x005E4260)(this, nCharID);
}

CInstanceTrainingCamp* CTrainingCamp::GetInstaneTrainingCamp() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x18, CInstanceTrainingCamp*);
}