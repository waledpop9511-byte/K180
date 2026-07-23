#pragma once

#define WIN32_LEAN_AND_MEAN             // Exclude rarely-used stuff from Windows headers
#define _CRT_SECURE_NO_WARNINGS

// Windows Header Files
#include <windows.h>
#include <iostream>
#include <vector>
#include <sstream>
#include <list>
#include <algorithm>
#include <assert.h>
#include <sstream>
#include <map>
#include <deque>
#include <queue>
#include <sql.h>
#include <sqlext.h>
#include <sqltypes.h>


#include "detours.h"
#pragma comment(lib, "detours.lib")

#include "../SilkCommonLib/Logger.h"
#include "../SilkCommonLib/RemodelUtility.h"
#include "../SilkCommonLib/MemoryUtility.h"
#include "../SilkCommonLib/NetDef.h"

#define CFG_ENABLE_NEW_DB_CONFIG_SYS

//Filter->GS
struct E_SRV_ADDON_NET_CMD_REQ_TYPE
{
	enum Enum
	{
		//Consignment caravan event control
		SM_BROADCAST_MSG_TO_ALL_GS = 0
	};
};

struct E_SRV_ADDON_NET_CMD_INNER_REQ_TYPE
{
	enum Enum
	{
		UPDATE_CONSIGNMENT_CARAVAN_STATUS = 0,
		TAG_SPAWN_MONSTER = 1,
		TAG_START_WALKING = 2,
		TAG_TELEPORT = 3,
	};
};
