#include "pch.h"
#include "ProtectionHelper.h"
#include "ProcUtility.h"
#include <Psapi.h>
#include "MemoryUtility.h"

UINT arrRestrictNonFocusWndMsgs[] =
{ WM_KEYDOWN, WM_KEYUP, WM_CHAR, WM_LBUTTONDOWN, WM_LBUTTONUP };

void CProtectionHelper::Setup()
{
	//HWND dummyHWND = ::CreateWindowA("SRO_Client", "SRO_Client", WS_CHILD, 0, 0, 0, 0, NULL, NULL, NULL, NULL);
	//printf("dummyWnd = 0x%x\n", dummyHWND);
}

void CProtectionHelper::HandleWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	//CGraphicsMgr::GetActiveWindowHandle() == GetActiveWindow() !
	bool bIsFocused = (hWnd == GetActiveWindow());
	bool bIsExternalPress = false;

	
	if (!bIsFocused)
	{
		for (int i = 0; i < ARR_ELEM_COUNT(arrRestrictNonFocusWndMsgs); i++)
		{
			if (uMsg == arrRestrictNonFocusWndMsgs[i])
			{
				bIsExternalPress = true;
				break;
			}
		}
	}

	

	printf("%s - bIsFocused = %d IsExternalPress = %s, uMsg = 0x%x, wParam = 0x%x\n",
		__FUNCTION__, bIsFocused, (bIsExternalPress) ? "yes" : "no", uMsg, wParam
	);


}


bool naive_algorithm(char* szText, int textLen, const char* szPattern)
{
	//length of text string stored in n
	int n = textLen;
	//length of pattern string stored in m 
	int m = strlen(szPattern);
	int i, j;
	//Loop for text
	for (i = 0; i <= n - m; i++)
	{
		//Loop for pattern
		for (j = 0; j < m; j++)
		{
			if (szText[i + j] != szPattern[j])
				break;
		}
		//if j==pattern length means pattern found
		if (j == m)
			return true;
	}

	return false;
}

struct EnumWindowsProcData
{
	unsigned long pid;
	HWND hWnd;
};

BOOL IsMainWindow(HWND hWnd)
{
	return GetWindow(hWnd, GW_OWNER) == (HWND)0 && IsWindowVisible(hWnd);
}

BOOL CALLBACK EnumWindowsCallback(HWND hWnd, LPARAM lParam)
{
	EnumWindowsProcData& data = *(EnumWindowsProcData*)lParam;
	unsigned long pid = 0;
	GetWindowThreadProcessId(hWnd, &pid);
	if (data.pid != pid || !IsMainWindow(hWnd))
		return TRUE;

	data.hWnd = hWnd;
	return FALSE;
}

HWND FindMainWidow(unsigned long pid)
{
	EnumWindowsProcData data;
	data.pid = pid;
	data.hWnd = NULL;
	EnumWindows(EnumWindowsCallback, (LPARAM)&data);
	return data.hWnd;
}

bool CProtectionHelper::CheckIsRunning_iTools()
{
	return false;

	VMProtectBeginUltra(__FUNCTION__);
	bool bResult = false;

	try
	{
		std::list<PROCESSENTRY32> lstProcesses;
		CProcUtility::GetProcessList32(lstProcesses);

		__PROC_UTIL_PROCESS_LST_IT it = lstProcesses.begin();
		for (; it != lstProcesses.end(); it++)
		{
			HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, it->th32ProcessID);
			if (hProcess == NULL || hProcess == INVALID_HANDLE_VALUE)
				continue;

			HWND hMainWnd = FindMainWidow(it->th32ProcessID);

			if (hMainWnd != NULL)
			{
				int nBufLen = GetWindowTextLength(hMainWnd) + 2;

				if (nBufLen > 0)
				{
					wchar_t* pwszBuf = new wchar_t[nBufLen];
					ZeroMemory(pwszBuf, nBufLen);

					GetWindowText(hMainWnd, pwszBuf, nBufLen);

					if (wcscmp(pwszBuf, VMProtectDecryptStringW(L"iTools")) == 0)
					{
						CloseHandle(hProcess);
						bResult = true;
						delete[] pwszBuf;
						break;
					}

					delete[] pwszBuf;
				}
			}

			CloseHandle(hProcess);

#ifdef __OLD_SLOW_ITOOLS_DETECTION__
			__PROC_UTIL_MODULE_LST lstModules;

			if (!CProcUtility::GetModuleList32(lstModules, it->th32ProcessID))
				continue;

			__PROC_UTIL_MODULE_LST_IT itModule = lstModules.begin();

			char* buf = new char[itModule->modBaseSize];
			SIZE_T nBytesRead = 0;

			ReadProcessMemory(hProcess, itModule->modBaseAddr, buf, itModule->modBaseSize, &nBytesRead);

			bool bHasToolVerStr = naive_algorithm(buf, itModule->modBaseSize, VMProtectDecryptStringA("iTools - Version"));
			bool bHasCodedByStr = naive_algorithm(buf, itModule->modBaseSize, VMProtectDecryptStringA("Coded by "));

			delete[] buf;

			if (bHasToolVerStr && bHasCodedByStr)
			{
				bResult = true;
				break;
			}
#endif
		}
	}
	catch (...)
	{
		printf("Exception occoured in %s\n", __FUNCTION__);
	}

	VMProtectEnd();

	return bResult;
}