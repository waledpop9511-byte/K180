#include "pch.h"
#include "RegistryManager.h"

CRegistryManager::CRegistryManager()
{
}

CRegistryManager::~CRegistryManager()
{

}


bool CRegistryManager::Read(HKEY hKey, std::wstring strSubKeyName, std::wstring strValueName, LPVOID lpDest, DWORD dwBufLen)
{
	HKEY hOpenKey = NULL;
	LSTATUS lStatus = NULL;
	DWORD dwValueType = REG_SZ;

	lStatus = RegOpenKeyEx(hKey, strSubKeyName.c_str(), NULL, KEY_READ, &hOpenKey);

	//30.03.2022, add check if the reg key exists.
	if (lStatus == ERROR_FILE_NOT_FOUND)
	{
		RegCloseKey(hOpenKey);
		return false;
	}

	if (lStatus == ERROR_SUCCESS)
	{
		lStatus = RegQueryValueEx(
			hOpenKey, strValueName.c_str(), NULL, &dwValueType, static_cast<LPBYTE>(lpDest), &dwBufLen
		);

		//ERROR_FILE_NOT_FOUND : first shit
		RegCloseKey(hOpenKey);

		//All good, data was read.
		if (lStatus == ERROR_SUCCESS)
		{
			return true;
		}
	}

	return false;
}



bool CRegistryManager::Write(HKEY hKey, std::wstring strSubKeyName, std::wstring strValueName, DWORD dwRegType, LPVOID lpSrc, DWORD dwBufLen)
{
	HKEY hOpenKey = NULL;
	LSTATUS lOpenKeyRes = NULL;
	LSTATUS lSetValueRes = NULL;

	lOpenKeyRes = RegOpenKeyEx(hKey, strSubKeyName.c_str(), NULL, KEY_WRITE, &hOpenKey);

	/*
	//30.03.2022, add check if reg key exists.
	if (lOpenKeyRes == ERROR_FILE_NOT_FOUND)
	{	
		printf("%s - lOpenKeyRes = %d, ERROR_FILE_NOT_FOUND, will create new reg key")
		//need to use root key as first arg here
		RegCreateKeyEx(hKey, strSubKeyName.c_str(), NULL, NULL, REG_OPTION_NON_VOLATILE, KEY_ALL_ACCESS, NULL, &hOpenKey, NULL);
	}
	*/

	if (lOpenKeyRes == ERROR_SUCCESS)
	{
		lSetValueRes = RegSetValueEx(hOpenKey, strValueName.c_str(), NULL, dwRegType, static_cast<BYTE*>(lpSrc), dwBufLen);
		if (lOpenKeyRes == ERROR_SUCCESS || lSetValueRes == ERROR_SUCCESS)
		{
			RegCloseKey(hOpenKey);
		}
	}

	return lSetValueRes == ERROR_SUCCESS;
}