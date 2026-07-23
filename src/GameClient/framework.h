#pragma once

#define WIN32_LEAN_AND_MEAN             // Exclude rarely-used stuff from Windows headers
#define _CRT_SECURE_NO_WARNINGS			// Disable CRT security warnings
#define _CRT_NON_CONFORMING_SWPRINTFS

// Windows Header Files
#include <windows.h>
#include <WinSock2.h>
#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <map>
#include <functional>>
#include <algorithm>
#include <sstream>
#include <fstream>
#include <intrin.h>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include "NetDef.h"
#include "detours.h"

#pragma comment(lib, "detours.lib")
#pragma comment(lib, "ws2_32.lib")

#define ENABLE_GUI_SYSTEM
//#define ENABLE_DEBUG_CONSOLE
#define ENABLE_UI_DEV_MODE
#define ENABLE_CHARSELECT_DBLCLICK

#define ENABLE_UNIQUE_TARGET_SYS

#define ENABLE_VMPROTECT
//#define __ENABLE_FAST_LOGOUT__

//#ifdef ENABLE_VMPROTECT


#define __ENABLE_CHATITEMLINK_V1__

#include "VMProtectSDK.h"
#pragma comment(lib, "VMProtectSDK32.lib")

//#endif


#define ARR_ELEM_COUNT(arr) \
	sizeof(arr) / sizeof(arr[0])


