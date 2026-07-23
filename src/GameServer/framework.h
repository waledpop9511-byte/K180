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
#include <sql.h>
#include <sqlext.h>
#include <sqltypes.h>
#include <queue>
#include <deque>
#include <math.h>
#include <cmath>

#include "detours.h"
#pragma comment(lib, "detours.lib")

#define FILTER_API_KEY "FILTER API SECRET KEY"

//#define ENABLE_SERVER_AUTOPOT_SYSTEM_UPDATE


#define ARR_ELEM_COUNT(arr) \
	sizeof(arr) / sizeof(arr[0])


#include "../SilkCommonLib/Logger.h"
#include "../SilkCommonLib/RemodelUtility.h"
#include "../SilkCommonLib/MemoryUtility.h"
#include "../SilkCommonLib/NetDef.h"


#define RAND_RANGED(min, max) min + rand() % (max - min + 1)

//#define CFG_USE_DB_CONFIG

//todo: move to utility
bool IsFloatApproximatelyEqual(float a, float b, float epsilon = 1e-5f);

struct E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE_DK
{
	enum Enum : int
	{
		OLD_TRIJOB_INFO_ON_SPAWN = 0,
		OLD_TRIJOB_SET_JOBMODE	= 1,
		RECALL_GUILD_MEMBER_LIST = 2
	};
};