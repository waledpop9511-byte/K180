#pragma once
#include "pch.h"
#include <TlHelp32.h>

#define __PROC_UTIL_PROCESS_LST			std::list<PROCESSENTRY32>
#define __PROC_UTIL_PROCESS_LST_IT		__PROC_UTIL_PROCESS_LST::iterator

#define __PROC_UTIL_MODULE_LST			std::list<MODULEENTRY32>
#define __PROC_UTIL_MODULE_LST_IT		__PROC_UTIL_MODULE_LST::iterator

class CProcUtility
{
public:
	static bool GetProcessList32(__PROC_UTIL_PROCESS_LST& lstResult);
	static bool GetModuleList32(__PROC_UTIL_MODULE_LST& lstResult, DWORD dwPID);
};