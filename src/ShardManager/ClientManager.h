#pragma once
#include "pch.h"
#include "../SilkCommonLib/RemodelUtility.h"

class CUser;

//maybe, pair of std::string | CUser* ?
#pragma pack(push, 1)
struct SClientManagerRecord
{
	std::string strCharName;
	CUser* pUser;
};
#pragma pack(pop)

#define __LST_CLIENT_MANAGER_RECORDS		std::list<SClientManagerRecord>
#define __LST_CLIENT_MANAGER_RECORDS_IT		__LST_CLIENT_MANAGER_RECORDS::iterator

//CClientManager : CSingletonT<CClientManager>
class CClientManager
{
private:
	char pad[0xE4];
	__LST_CLIENT_MANAGER_RECORDS m_lstRecords;

public:
	//This one is actually coming from CSignletonT virtual dctor override?
	REMODEL_DECLARE_VIRTUAL_NOIMPL_DCTOR(CClientManager);

	static void Initialize();
	bool IsCharOnlineByCharID(int nCharID);

};

#define g_pCClientManager (*(CClientManager**)0x0085884C)