#include "pch.h"
#include "ShardManager.h"

#pragma pack(push, 1)
struct SServerCord
{
	BYTE btNodeID;
	BYTE btUnk1;
	BYTE btOperationType;
	BYTE btGlobalOperationID;
	WORD wAssociatedShardID;
	WORD wNodeType;
	WORD wUnk2;
	WORD wServiceType;
	WORD wCertNodeID;
	WORD wPort;
	DWORD dwServiceState;

	//there are more, dont care atm
};
#pragma pack(pop)

#define SERVERCORD_LST_REF_PTR		0x008588D0
#define IS_SERVERCORD_REF_NULL() *(uintptr_t*)(SERVERCORD_LST_REF_PTR) == NULL

#define g_pServerCords (*(__LST_SERVERCORDS**)SERVERCORD_LST_REF_PTR)

DWORD WINAPI DumpModuleCordsWorker(LPVOID lpParam)
{
	while (true)
	{
		system("cls");


		__LST_SERVERCORDS lstCords;
		bool bGotCords = CShardManager::TryGetServerCords(lstCords);

		LOG_WRITE(LOG_NORMAL, "bGotCords == %d", bGotCords);

		if (bGotCords)
		{
			__LST_SERVERCORDS_IT it = lstCords.begin();

			for (; it != lstCords.end(); it++)
			{
				SServerCord* pServerCord = *it;
	
				LOG_WRITE(LOG_NORMAL, "cord -> 0x%x", pServerCord);

				LOG_WRITE(LOG_NORMAL, "AssocShard %d, ServiceType %d, ServiceState %d",
					pServerCord->wAssociatedShardID, pServerCord->wServiceType, pServerCord->dwServiceState);


			}
		}

		LOG_WRITE(LOG_NORMAL, "GameServers operating -> %d", CShardManager::IsAllGameServerCordActive());

		Sleep(1000);
	}
}

//at +0x10 == state, 0 = shutdown, 3 == starting, 4 == started (not yet operating) 5 == operating
void CShardManager::Setup()
{
	//CreateThread(NULL, 0, DumpModuleCordsWorker, NULL, 0, NULL);
}

bool CShardManager::TryGetServerCords(__LST_SERVERCORDS& result)
{
	if (IS_SERVERCORD_REF_NULL())
		return false;

	result = *g_pServerCords;
	return true;
}

bool CShardManager::IsAllGameServerCordActive()
{
	__LST_SERVERCORDS lstCords;
	bool bGotCords = CShardManager::TryGetServerCords(lstCords);

	if (!bGotCords)
		return false;

	__LST_SERVERCORDS_IT it = lstCords.begin();

	for (; it != lstCords.end(); it++)
	{
		SServerCord* pServerCord = *it;

		//wServiceType    ==	8 -> GameServer
		//dwServiceState  ==	5 -> Operating (ready for service)

		//If any of gameservers is not operating.. return false !
		if (pServerCord->wServiceType == 8 && pServerCord->dwServiceState != 5)
			return false;

	}

	return true;
}