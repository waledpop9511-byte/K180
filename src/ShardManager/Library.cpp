#include "pch.h"
#include "Library.h"
#include "MainProcess.h"
#include "DbMgr.h"
#include "MiscDBSet.h"
#include "ShardNetManager.h"
#include "ConfigMgr.h"
#include "StaticPatches.h"
#include "ShardManager.h"
#include "MsgStreamBuffer.h"
#include "DbTriggerActions.h"
#include "ClientManager.h"

#include "../SilkCommonLib/MemoryUtility.h"

#define PARTY_MATCHING_DC_FIX_OFFSET			0x0045055F


void CLibrary::Initialize()
{
	AllocConsole();
	freopen("CONOUT$", "w+", stdout);

	LOG_WRITE(LOG_NORMAL, "======================================");
	LOG_WRITE(LOG_NORMAL, "Phoenix - ShardManager library v1.0.7");
	LOG_WRITE(LOG_NORMAL, "Chernobyl, 2022");
	LOG_WRITE(LOG_NORMAL, "Skype: live:cherno0x2f | Discord: Chernobyl#1465");
	LOG_WRITE(LOG_NORMAL, "======================================");

	LOG_WRITE(LOG_NORMAL, "Compile time: %s | %s\n", __DATE__, __TIME__);

	LOG_WRITE(LOG_NORMAL, "======================================");

	CConfigMgr::Initialize();
	CConfigMgr::LoadIniSettings();

	SShardManagerConfig* pstShardCfg = CConfigMgr::GetShardManagerConfig();

	//First of all, apply all the static patches.
	CStaticPatches::Apply();

	CMainProcess::Initialize();

	//16.01.2022
	CShardNetManager::Setup();

	CShardManager::Setup();

	if (!CDbMgr::Initialize())
	{
		LOG_WRITE(LOG_ERROR, "Failed to initialize DB. The shard manager wont load properly.");
		return;
	}

	/*
	CDbMgr::Initialize();

	__DBSET_MISC_SDATASTRUCT_LST lst;

	CDbMgr::GetMiscDbSet()->LoadDataStructures(lst);

	__DBSET_MISC_SDATASTRUCT_LST_IT cur = lst.begin();
	__DBSET_MISC_SDATASTRUCT_LST_IT end = lst.end();

	for (; cur != end; cur++)
	{
		SDataStructure record = (SDataStructure)(*cur);
		printf("ID = %d, CharID = %d, String = %s\n", record.nID, record.nCharID, record.szSomeString);
	}
	*/

	//CreateThread(NULL, 0, DbTriggerActionsDbPollInitWorker, NULL, 0, NULL);

	//14.07.2022 update - add CClientManager / CUser
	CClientManager::Initialize();
	CDbTriggerActions::Setup();

	LOG_WRITE(LOG_NORMAL, "Library initialized");
}