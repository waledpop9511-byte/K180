#pragma once
#include "pch.h"
#include <Psapi.h>
#pragma comment(lib, "psapi.lib")

/*	
	* My idea to detect function hooks is the following:
	* 1. Hook function that we want to monitor
	* 2. On function that is the target func for hook done at step 1 check the return address
	*	 If the return address does not match the original from sro_client (can easily find it), the func is hooked
	* 
	* This should work just fine for connect() function. There are at least 2 times when that function is called
	* After client process starts:
	* 1. Connection to gateway server (server list, login)
	* 2. Connection to agent server (after login)
	* This means that if the check isnt done by our func right on startup, it will be done
	* at moment of redirection to agent server.
*/

//NOTE: This is very unreliable, but still better than nothing.
//Many funcs on this class need to be protected by something like vmprotect or analog.
class CProtectionMgr
{
private:
	using FN_WSA_CONNECT = int (WSAAPI*)(SOCKET s, const sockaddr* name, int namelen);
	using FN_WSA_INET_ADDR = unsigned long(WSAAPI*)(const char* cp);
	using FN_KERNEL32_GETPROCADDRESS = FARPROC(WINAPI*)(HMODULE hModule, LPCSTR lpProcName);

	using FN_KERNEL32_GETSYSTEMWINDOWSDIRECTORYA = UINT(WINAPI*)(LPSTR lpBuffer, UINT uSize);
	using FN_KERNEL32_GETSYSTEMWINDOWSDIRECTORYW = UINT(WINAPI*)(LPWSTR lpBuffer, UINT uSize);

	using FN_KERNEL32_GETVOLUMEINFORMATIONA = BOOL(WINAPI*)
		(
		LPCSTR  lpRootPathName,
		LPSTR   lpVolumeNameBuffer,
		DWORD   nVolumeNameSize,
		LPDWORD lpVolumeSerialNumber,
		LPDWORD lpMaximumComponentLength,
		LPDWORD lpFileSystemFlags,
		LPSTR   lpFileSystemNameBuffer,
		DWORD   nFileSystemNameSize
		);

	using FN_KERNEL32_GETVOLUMEINFORMATIONW = BOOL(WINAPI*)
		(
		LPCWSTR lpRootPathName,
		LPWSTR  lpVolumeNameBuffer,
		DWORD   nVolumeNameSize,
		LPDWORD lpVolumeSerialNumber,
		LPDWORD lpMaximumComponentLength,
		LPDWORD lpFileSystemFlags,
		LPWSTR  lpFileSystemNameBuffer,
		DWORD   nFileSystemNameSize
		);

	using FN_ON_CONNECT_HOOK_DETECTED = std::function<void(void)>;
	static FN_WSA_CONNECT s_pfnWSA_connect;
	static FN_WSA_INET_ADDR s_pfnWSA_inet_addr;

	static FN_ON_CONNECT_HOOK_DETECTED s_pfnOnConnectHookDetected;

	static std::list<std::string> s_lstValidConnectIps;
	static bool s_bIsPlayerUsingExternalTool;
	static bool s_bIsMyWsaConnectFnHookInstalled;
	static bool s_bIsMyWsaInetAddrFnHookInstalled;

	static int WSAAPI MyWSA_connect(SOCKET s, const sockaddr* name, int namelen);
	static unsigned long WSAAPI MyWSA_inet_addr(const char* cp);

public:
	static bool Setup();

	//Sets fn that gets called once a connection redirection is detected on client.
	static void SetOnConnectHookDetectedHandler(FN_ON_CONNECT_HOOK_DETECTED handler);

	static void RegisterValidConnectIP(std::string ip);

	//Checks if *our* hooks are installed on the wsa api.
	//__forceinline
	static bool __forceinline GetIsMyWsaHooksInstalled()
	{
		return (s_bIsMyWsaConnectFnHookInstalled && s_bIsMyWsaInetAddrFnHookInstalled);
	}

	//Currently checks if the GetProcAddress is hooked (by abuser?).
	//__forceinline
	static bool __forceinline CheckIsKernel32HooksInstalled()
	{
		HMODULE hKernel32 = GetModuleHandleA("kernel32.dll");
		if (hKernel32 == NULL)
			return true;

		FN_KERNEL32_GETPROCADDRESS fnGetProcAddress = reinterpret_cast<FN_KERNEL32_GETPROCADDRESS>(
			GetProcAddress(hKernel32, "GetProcAddress")
			);

		if (fnGetProcAddress == NULL)
			return true;

		FN_KERNEL32_GETSYSTEMWINDOWSDIRECTORYA fnGetSystemWindowsDirectoryA = reinterpret_cast<FN_KERNEL32_GETSYSTEMWINDOWSDIRECTORYA>(
			GetProcAddress(hKernel32, "GetSystemWindowsDirectoryA")
			);

		if (fnGetSystemWindowsDirectoryA == NULL)
			return true;


		FN_KERNEL32_GETSYSTEMWINDOWSDIRECTORYW fnGetSystemWindowsDirectoryW = reinterpret_cast<FN_KERNEL32_GETSYSTEMWINDOWSDIRECTORYW>(
			GetProcAddress(hKernel32, "GetSystemWindowsDirectoryW")
			);

		if (fnGetSystemWindowsDirectoryW == NULL)
			return true;

		FN_KERNEL32_GETVOLUMEINFORMATIONA fnGetVolumeInformationA = reinterpret_cast<FN_KERNEL32_GETVOLUMEINFORMATIONA>(
			GetProcAddress(hKernel32, "GetVolumeInformationA")
			);

		if (fnGetVolumeInformationA == NULL)
			return true;

		FN_KERNEL32_GETVOLUMEINFORMATIONW fnGetVolumeInformationW = reinterpret_cast<FN_KERNEL32_GETVOLUMEINFORMATIONW>(
			GetProcAddress(hKernel32, "GetVolumeInformationW")
			);

		if (fnGetVolumeInformationW == NULL)
			return true;


		MODULEINFO kernel32_info;

		BOOL bGotModuleInfo = GetModuleInformation(GetCurrentProcess(), hKernel32, &kernel32_info, sizeof(MODULEINFO));
		if (!bGotModuleInfo)
			return true;

		DWORD dwBaseOfDll = (DWORD)(kernel32_info.lpBaseOfDll);
		DWORD dwImageEndAddr = (dwBaseOfDll + kernel32_info.SizeOfImage);
		DWORD dwGetProcAddressAddr = (DWORD)fnGetProcAddress;
		DWORD dwGetSystemWindowsDirectoryAAddr = (DWORD)fnGetSystemWindowsDirectoryA;
		DWORD dwGetSystemWindowsDirectoryWAddr = (DWORD)fnGetSystemWindowsDirectoryW;
		DWORD dwGetVolumeInformationAAddr = (DWORD)fnGetVolumeInformationA;
		DWORD dwGetVolumeInformationWAddr = (DWORD)fnGetVolumeInformationA;

		//printf("dwBaseOfDll = 0x%x, dwImageEndAddr = 0x%x, dwGetProcAddressAddr = 0x%x\n",
		//	dwBaseOfDll, dwImageEndAddr, dwGetProcAddressAddr);

		if (dwGetProcAddressAddr < dwBaseOfDll || dwGetProcAddressAddr > dwImageEndAddr)
			return true;

		if (dwGetSystemWindowsDirectoryAAddr < dwBaseOfDll || dwGetSystemWindowsDirectoryAAddr > dwImageEndAddr)
			return true;


		if (dwGetSystemWindowsDirectoryWAddr < dwBaseOfDll || dwGetSystemWindowsDirectoryWAddr > dwImageEndAddr)
			return true;

		if (dwGetVolumeInformationAAddr < dwBaseOfDll || dwGetVolumeInformationAAddr > dwImageEndAddr)
			return true;

		if (dwGetVolumeInformationWAddr < dwBaseOfDll || dwGetVolumeInformationWAddr > dwImageEndAddr)
			return true;

		return false;
	}

	//__forceinline
	static bool __forceinline CheckIsPlayerUsingExternalTool()
	{
		//return false;

		/*
		if (!CProtectionMgr::GetIsMyWsaHooksInstalled())
			return true;

		if (CProtectionMgr::CheckIsKernel32HooksInstalled())
			return true;
		*/

		if (s_bIsPlayerUsingExternalTool)
			return true;

		return false;
	}
};
