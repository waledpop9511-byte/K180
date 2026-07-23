#include "pch.h"
#include "Skill.h"

bool CAbnormalStatusStorage::HasActiveStatus() const
{
	for (int i = 0; i < GOBJPC_ABNORMAL_STATUS_ARR_SIZE; i++)
	{
		if (arrStatus[i].bIsActive)
			return true;
	}
	return false;
}

bool CAbnormalStatusStorage::TryGetStatusByMask(DWORD dwMask, sAbnormalStatus& res) const
{
	for (int i = 0; i < GOBJPC_ABNORMAL_STATUS_ARR_SIZE; i++)
	{
		if (arrStatus[i].dwMask == dwMask)
		{
			res = arrStatus[i];
			return true;
		}
	}

	return false;
}

bool CAbnormalStatusStorage::IsStatusActiveByIndex(int nIndex) const
{
	return arrStatus[nIndex].bIsActive;
}