#include "pch.h"
#include "ProtectionMgr.h"
#include "RemodelUtility.h"


CProtectionMgr::FN_WSA_CONNECT CProtectionMgr::s_pfnWSA_connect = nullptr;
CProtectionMgr::FN_WSA_INET_ADDR CProtectionMgr::s_pfnWSA_inet_addr = nullptr;
CProtectionMgr::FN_ON_CONNECT_HOOK_DETECTED CProtectionMgr::s_pfnOnConnectHookDetected = nullptr;
std::list<std::string> CProtectionMgr::s_lstValidConnectIps;
bool CProtectionMgr::s_bIsMyWsaConnectFnHookInstalled = false;
bool CProtectionMgr::s_bIsMyWsaInetAddrFnHookInstalled = false;
bool CProtectionMgr::s_bIsPlayerUsingExternalTool = false;

#define VALID_WSA_CONNECT_RET_ADDR			0x004B08AE
#define VALID_WSA_INET_ADDR_RET_ADDR_1		0x004C0434
#define VALID_WSA_INET_ADDR_RET_ADDR_2		0x004AACE6	

bool CProtectionMgr::Setup()
{
	HMODULE hWinsock2 = GetModuleHandleA("ws2_32.dll");
	
	if (hWinsock2 == NULL)
		return false;

	s_pfnWSA_connect = reinterpret_cast<FN_WSA_CONNECT>(GetProcAddress(hWinsock2, "connect"));
	if (s_pfnWSA_connect == NULL)
		return false;

	s_pfnWSA_inet_addr = reinterpret_cast<FN_WSA_INET_ADDR>(GetProcAddress(hWinsock2, "inet_addr"));
	if (s_pfnWSA_inet_addr == NULL)
		return false;

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnWSA_connect, MyWSA_connect);
	DetourAttach(&(PVOID&)s_pfnWSA_inet_addr, MyWSA_inet_addr);
	DetourTransactionCommit();
	return true;
}

void CProtectionMgr::RegisterValidConnectIP(std::string ip)
{
	s_lstValidConnectIps.emplace_back(ip);
}


//Return addresses:
//Starting client (server list): 0x004B08AE
//Connecting to agent :			 0x004B08AE
int WSAAPI CProtectionMgr::MyWSA_connect(SOCKET s, const sockaddr* name, int namelen)
{
	//printf("%s entered, return addr 0x%p\n", __FUNCTION__, REMODEL_GET_RETURN_ADDRESS());
	uintptr_t retAddr = REMODEL_GET_RETURN_ADDRESS();

	//This signals that this function was called at least once (hook is installed).
	s_bIsMyWsaConnectFnHookInstalled = true;

	if (retAddr != VALID_WSA_CONNECT_RET_ADDR)
	{
		s_bIsPlayerUsingExternalTool = true;

		if (s_pfnOnConnectHookDetected != nullptr)
			s_pfnOnConnectHookDetected();
	}

	return s_pfnWSA_connect(s, name, namelen);
}


//#define VALID_WSA_INET_ADDR_RET_ADDR_1		0x004C0434
//#define VALID_WSA_INET_ADDR_RET_ADDR_2		0x004AACE6	
unsigned long WSAAPI CProtectionMgr::MyWSA_inet_addr(const char* cp)
{
	uintptr_t retAddr = REMODEL_GET_RETURN_ADDRESS();

	//This signals that this function was called at least once (hook is installed).
	s_bIsMyWsaInetAddrFnHookInstalled = true;

	bool bIsIntercepted = false;

	if (retAddr != VALID_WSA_INET_ADDR_RET_ADDR_1 && retAddr != VALID_WSA_INET_ADDR_RET_ADDR_2)
		bIsIntercepted = true;

	auto it = std::find_if(s_lstValidConnectIps.begin(), s_lstValidConnectIps.end(),
		[cp](std::string& strCurIp)
		{
			if (strcmp(cp, strCurIp.c_str()) == 0)
				return true;
			return false;
		});

	//The ip was not found at the valid conn ips list.
	if (it == s_lstValidConnectIps.end())
	{
		s_bIsPlayerUsingExternalTool = true;

		if (!bIsIntercepted)
			bIsIntercepted = true;
	}

	if (bIsIntercepted)
	{
		s_bIsPlayerUsingExternalTool = true;

		if (s_pfnOnConnectHookDetected != nullptr)
			s_pfnOnConnectHookDetected();
	}

	return s_pfnWSA_inet_addr(cp);
}

void CProtectionMgr::SetOnConnectHookDetectedHandler(FN_ON_CONNECT_HOOK_DETECTED handler)
{
	s_pfnOnConnectHookDetected = handler;
}

/*
//__forceinline
bool CProtectionMgr::GetIsMyWsaHooksInstalled()
{
	return (s_bIsMyWsaConnectFnHookInstalled && s_bIsMyWsaInetAddrFnHookInstalled);
}

//__forceinline
bool CProtectionMgr::CheckIsKernel32HooksInstalled()
{
	HMODULE hKernel32 = GetModuleHandleA("kernel32.dll");
	if (hKernel32 == NULL)
		return true;

	FN_KERNEL32_GETPROCADDRESS fnGetProcAddress = reinterpret_cast<FN_KERNEL32_GETPROCADDRESS>(GetProcAddress(hKernel32, "GetProcAddress"));
	if (fnGetProcAddress == NULL)
		return true;

	MODULEINFO kernel32_info;

	BOOL bGotModuleInfo = GetModuleInformation(GetCurrentProcess(), hKernel32, &kernel32_info, sizeof(MODULEINFO));
	if (!bGotModuleInfo)
		return true;

	DWORD dwBaseOfDll = (DWORD)(kernel32_info.lpBaseOfDll);
	DWORD dwImageEndAddr = (dwBaseOfDll + kernel32_info.SizeOfImage);
	DWORD dwGetProcAddressAddr = (DWORD)fnGetProcAddress;

	//printf("dwBaseOfDll = 0x%x, dwImageEndAddr = 0x%x, dwGetProcAddressAddr = 0x%x\n",
	//	dwBaseOfDll, dwImageEndAddr, dwGetProcAddressAddr);

	if (dwGetProcAddressAddr < dwBaseOfDll || dwGetProcAddressAddr > dwImageEndAddr)
		return true;

	return false;
}

//__forceinline
bool CProtectionMgr::CheckIsPlayerUsingExternalTool()
{
	if (!CProtectionMgr::GetIsMyWsaHooksInstalled())
		return true;

	if (CProtectionMgr::CheckIsKernel32HooksInstalled())
		return true;

	if (s_bIsPlayerUsingExternalTool)
		return true;

	return false;
}
*/