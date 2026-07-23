#include "pch.h"
#include "LibThreadWorker.h"
#include "GInterface.h"
#include "ICPlayer.h"

//Squirrel love starts in %d %s

HANDLE CLibThreadWorker::s_hThread = NULL;
wchar_t* CLibThreadWorker::s_pwszCurBottomCoundownMsg = NULL;
int CLibThreadWorker::s_nCurBottomCountdownMsgRemainSec = 0;
bool CLibThreadWorker::s_bHasBottomCooldownMsg = false;
int CLibThreadWorker::s_nMsElapsedBeforeSec = 0;
int CLibThreadWorker::s_nLastTick = 0;
CRITICAL_SECTION CLibThreadWorker::s_cs;

#define WSTR_SECOND		L"Second"
#define WSTR_SECONDS	L"Seconds"
#define WSTR_MINUTE		L"Minute"
#define WSTR_MINUTES	L"Minutes"

#define SECONDS_IN_MINUTE	60
#define ONE_SECOND			1

void CLibThreadWorker::Start()
{
	//s_hThread = CreateThread(NULL, 0, CLibThreadWorker::ThreadWorker, NULL, 0, NULL);
	//printf("CLibThreadWorker -> worker thread spawned\n");
	InitializeCriticalSection(&s_cs);
}

void CLibThreadWorker::ShowBottomCountdownMsg(wchar_t* pwszMsg, int nTimeSecs)
{
	EnterCriticalSection(&s_cs);

	s_pwszCurBottomCoundownMsg = pwszMsg;
	s_nCurBottomCountdownMsgRemainSec = nTimeSecs;
	s_bHasBottomCooldownMsg = true;

	LeaveCriticalSection(&s_cs);
}

void CLibThreadWorker::ResetBottomCooldownMsg()
{
	EnterCriticalSection(&s_cs);

	s_pwszCurBottomCoundownMsg = NULL;
	s_nCurBottomCountdownMsgRemainSec = 0;
	s_bHasBottomCooldownMsg = true;

	LeaveCriticalSection(&s_cs);
}

void CLibThreadWorker::OnGameTick()
{
	EnterCriticalSection(&s_cs);

	if (g_pCICPlayer == NULL || g_pCGInterface == NULL)
	{
		LeaveCriticalSection(&s_cs);
		return;
	}

	try
	{
		if (s_nLastTick == 0)
			s_nLastTick = GetTickCount();

		int elapsed = GetTickCount() - s_nLastTick;
		s_nLastTick = GetTickCount();

		s_nMsElapsedBeforeSec += elapsed;

		bool secPassed = false;

		if (s_nMsElapsedBeforeSec >= 1000)
		{
			secPassed = true;
			s_nMsElapsedBeforeSec = 0;
			//printf("second passed %d\n", ++x);
		}

		if (s_bHasBottomCooldownMsg && g_pCICPlayer != NULL)
		{
			if (secPassed)
			{
				--s_nCurBottomCountdownMsgRemainSec;


				//printf("-- remain sec (%d) now\n", s_nCurBottomCountdownMsgRemainSec);

				if (s_nCurBottomCountdownMsgRemainSec < 0)
				{
					//printf("ncurremainsec < 0\n");
					s_bHasBottomCooldownMsg = false;
					g_pCGInterface->SetBottomMsgVisible(FALSE);
				}
				else
				{
					const wchar_t* wszTimeVal = NULL;

					//Seconds or minutes
					int nTimeVal = 0;

					if (s_nCurBottomCountdownMsgRemainSec >= SECONDS_IN_MINUTE)
					{
						//over 2 minute*s*
						if (s_nCurBottomCountdownMsgRemainSec >= (SECONDS_IN_MINUTE * 2))
							wszTimeVal = WSTR_MINUTES;
						else wszTimeVal = WSTR_MINUTE;

						nTimeVal = s_nCurBottomCountdownMsgRemainSec / SECONDS_IN_MINUTE;
					}
					else
					{
						if (s_nCurBottomCountdownMsgRemainSec > ONE_SECOND)
							wszTimeVal = WSTR_SECONDS;
						else wszTimeVal = WSTR_SECOND;

						nTimeVal = s_nCurBottomCountdownMsgRemainSec;
					}

					//wprintf(L"nTimeVal = %d, szTimeVal = %s\n", nTimeVal, wszTimeVal);

					//Squirrel love starts in %d %s
					if (nTimeVal != 0)
					{
						int nLen = lstrlen(s_pwszCurBottomCoundownMsg) + 1;

						wchar_t* pwszMsg = new wchar_t[nLen];
						ZeroMemory(pwszMsg, nLen);

						lstrcpyW(pwszMsg, s_pwszCurBottomCoundownMsg);
						wsprintf(pwszMsg, s_pwszCurBottomCoundownMsg, nTimeVal, wszTimeVal);
						g_pCGInterface->WriteBottomMsg(pwszMsg);
					}
				}
			}
		}
	}
	catch (...)
	{
		printf("Exception occoured lib thread worker\n");
	}
	LeaveCriticalSection(&s_cs);
}

bool CLibThreadWorker::IsCustomBottomMsgShowing()
{
	return s_bHasBottomCooldownMsg;
}
