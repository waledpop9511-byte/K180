#pragma once
#include "pch.h"

class CRegistryManager
{
private:
public:
	CRegistryManager();
	~CRegistryManager();


	bool Read(HKEY hKey, std::wstring strSubKeyName, std::wstring strValueName, LPVOID lpDest, DWORD dwBufLen);
	bool Write(HKEY hKey, std::wstring strSubKeyName, std::wstring strValueName, DWORD dwRegType, LPVOID lpSrc, DWORD dwBufLen);
};
