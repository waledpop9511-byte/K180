#pragma once
#include "pch.h"

#define g_pCTrainingCampManager			(*((CTrainingCampManager**)0xD6A99C))

class CTrainingCamp;

class CTrainingCampManager
{
public:
	CTrainingCamp* GetCampByID(int nCampID) const;
};