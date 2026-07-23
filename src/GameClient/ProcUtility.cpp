#include "pch.h"
#include "ProcUtility.h"
#include <TlHelp32.h>

bool CProcUtility::GetProcessList32(__PROC_UTIL_PROCESS_LST& lstResult)
{
	HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, NULL);

	PROCESSENTRY32 entry;
	ZeroMemory(&entry, sizeof(PROCESSENTRY32));
	entry.dwSize = sizeof(PROCESSENTRY32);

	if (!Process32First(hSnapshot, &entry))
		return false;


	lstResult.push_back(entry);

	while (Process32Next(hSnapshot, &entry))
	{
		PROCESSENTRY32 copy = entry;
		//wprintf(L"%s - szExeFile = %s\n", __FUNCTIONW__, copy.szExeFile);
		lstResult.push_back(copy);
	}

	CloseHandle(hSnapshot);

	return true;
}

bool CProcUtility::GetModuleList32(__PROC_UTIL_MODULE_LST& lstResult, DWORD dwPID)
{
	HANDLE hSnapshot = INVALID_HANDLE_VALUE;

	hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, dwPID);
	if (hSnapshot == INVALID_HANDLE_VALUE)
		return false;

	MODULEENTRY32 entry;
	ZeroMemory(&entry, sizeof(MODULEENTRY32));
	entry.dwSize = sizeof(MODULEENTRY32);

	if (!Module32First(hSnapshot, &entry))
		return false;

	lstResult.push_back(entry);
	
	while (Module32Next(hSnapshot, &entry))
	{
		MODULEENTRY32 copy = entry;
		lstResult.push_back(copy);
	}

	CloseHandle(hSnapshot);

	return true;
}