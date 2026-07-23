#include "pch.h"
#include "ClientManager.h"
#include "User.h"

void CClientManager::Initialize()
{

}

//check 0x234 (1 byte, 0x02 == spawned, 0x01 == embryo, 0x00 == gone ??)
bool CClientManager::IsCharOnlineByCharID(int nCharID)
{
	bool bResult = false;
	__LST_CLIENT_MANAGER_RECORDS_IT it;

	for (it = m_lstRecords.begin(); it != m_lstRecords.end(); it++)
	{
		SClientManagerRecord stRecord = *it;
		
		/*
		printf("CharName = %s, pUser = 0x%x, CharID = %d\n",
			stRecord.strCharName.c_str(), stRecord.pUser, stRecord.pUser->GetCharID()
		);
		*/

		CUser* pUser = stRecord.pUser;

		if (pUser == NULL)
		{
			bResult = false;
			break;
		}

		//High / low parts of [CUser + 0x234], prolly it's a struct { WORD, WORD };
		//Named this 'low / high' coz DWORD for now..
		WORD wLobbyStateLow = pUser->GetLobbyStateLow();
		WORD wLobbyStateHigh = pUser->GetLobbyStateHigh();

		if (stRecord.pUser->GetCharID() == nCharID && wLobbyStateLow == 0 && wLobbyStateHigh == 2)
		{
			bResult = true;
			break;
		}
	}
	return bResult;
}