#pragma once

#define WIN32_LEAN_AND_MEAN             // Exclude rarely-used stuff from Windows headers
#define _CRT_SECURE_NO_WARNINGS

// Windows Header Files
#include <windows.h>
#include <iostream>
#include <string>

#include "../SilkCommonLib/MemoryUtility.h"
#include "../SilkCommonLib/RemodelUtility.h"



#include "detours.h"
#pragma comment(lib, "detours.lib")