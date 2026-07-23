#include "pch.h"
#include "TrainingCampManager.h"

CTrainingCamp* CTrainingCampManager::GetCampByID(int nCampID) const
{
	return reinterpret_cast<CTrainingCamp* (__thiscall*)(CTrainingCampManager*, int)>(0x004DDDE0)(g_pCTrainingCampManager, nCampID);
}