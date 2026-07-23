#include "pch.h"
#include "NetMgr.h"
#include "../SilkCommonLib/MemoryUtility.h"

CNetMgr g_NetMgr;

int CNetMgr::GetNetSessionIdByCordID(int nCordID)
{
	int nSessionID = -1;

	DWORD dwAddr = *(DWORD*)0x004E9B10;

	if (dwAddr != NULL)
	{
#define g_SessionListPtr (reinterpret_cast<std::list<SNetSessionInfo*>*>(dwAddr))
		std::list<SNetSessionInfo*>::iterator it = g_SessionListPtr->begin();

		for (; it != g_SessionListPtr->end(); it++)
		{
			SNetSessionInfo* pSessionInfo = *it;

			if (pSessionInfo->GetNodeID2() == nCordID) //sm
			{
				nSessionID = pSessionInfo->GetNetSessionID();
				break;
			}
		}
	}

	return nSessionID;
}