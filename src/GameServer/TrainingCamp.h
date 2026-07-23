#pragma once
#include "pch.h"

class CTrainingCampMember;
class CInstanceTrainingCamp;

class CTrainingCamp
{
public:
	CInstanceTrainingCamp* GetInstaneTrainingCamp() const;
	CTrainingCampMember* GetMemberInfo(int nCharID);
};