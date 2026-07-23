#pragma once

#define WIN32_LEAN_AND_MEAN             // Exclude rarely-used stuff from Windows headers
#define _CRT_SECURE_NO_WARNINGS

// Windows Header Files
#include <windows.h>
#include <iostream>
#include <deque>
#include <list>
#include <vector>
#include <map>
#include <TlHelp32.h>
#include <Psapi.h>

#include "detours.h"
#pragma comment(lib, "detours.lib")

#include "MemoryUtility.h"
#include "RemodelUtility.h"
#include "AutoCriticalSection.h"