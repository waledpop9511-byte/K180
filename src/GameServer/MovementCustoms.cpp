#include "pch.h"
#include "MovementCustoms.h"
#include "GObjPC.h"
#include "MsgStreamBuffer.h"
#include "ConfigMgr.h"
#include <time.h>

CMovementCustoms::FN_TELEPORT_TO CMovementCustoms::s_pfnTeleportTo;

#define FN_TELEPORT_TO_OFFSET		0x004DF590

void CMovementCustoms::Setup()
{
	s_pfnTeleportTo = reinterpret_cast<FN_TELEPORT_TO>(
		FN_TELEPORT_TO_OFFSET);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnTeleportTo, MyTeleportTo);
	DetourTransactionCommit();
}

//TODO: Move to utility
bool IsInTimePeriod(int nStartHour, int nStartMinute, int nEndHour, int nEndMinute)
{
	//Used for mktime to work properly..
	time_t tmp_time_t;
	time(&tmp_time_t);

	//Start
	tm tm_start;
	ZeroMemory(&tm_start, sizeof(tm));
	tm_start = *localtime(&tmp_time_t);

	tm_start.tm_hour = nStartHour;
	tm_start.tm_min = nStartMinute;
	tm_start.tm_sec = 0;

	//End
	tm tm_end;
	ZeroMemory(&tm_end, sizeof(tm));
	tm_end = *localtime(&tmp_time_t);

	tm_end.tm_hour = nEndHour;
	tm_end.tm_min = nEndMinute;
	tm_end.tm_sec = 0;


	time_t time_t_start;
	time_t time_t_end;

	time_t_start = mktime(&tm_start);
	time_t_end = mktime(&tm_end);

	//printf("cur %lld start %lld end %lld\n", tmp_time_t, time_t_start, time_t_end);

	if (tmp_time_t >= time_t_start && tmp_time_t <= time_t_end)
		return true;

	return false;
}

bool __fastcall CMovementCustoms::MyTeleportTo(CGObjPC* pPC, void* /* dummy edx */, SWorldID& stWorldID, STeleportPos stTeleportPos, int unk1)
{
#ifdef CFG_USE_DB_CONFIG
	return s_pfnTeleportTo(pPC, stWorldID, stTeleportPos, unk1);
#endif
	//DW CAVE
	if (stTeleportPos.wRegionID == 32769)
	{
		SDwCaveConfig* pstCaveConfig = CConfigMgr::GetDwCaveConfig();

		//printf("%s Restrict teleport by AJ\n", __FUNCTION__);

		if (pstCaveConfig->bRequireJob)
		{
			if (pPC->GetJobState() == 4)
			{
				CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0x3026);
				pMsg->Write<BYTE>(0x07);
				pMsg->WriteStringA(pstCaveConfig->strJobSuitRequiredToEnter);
				pPC->SendMsgToPeer(pMsg);
				return true;
			}
		}

		if (pPC->GetLevel() < pstCaveConfig->btRequireLevel)
		{
			CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0x3026);
			pMsg->Write<BYTE>(0x07);
			pMsg->WriteStringA(pstCaveConfig->strLevelTooLowToEnter);
			pPC->SendMsgToPeer(pMsg);
			return true;
		}


		if (pstCaveConfig->bEnableTimeRestriction)
		{
			bool bIsOpen = false;

			std::list<SDwCaveEntryTimeConfig>::iterator it = pstCaveConfig->lstEntryTimes.begin();

			while (it != pstCaveConfig->lstEntryTimes.end())
			{
				SDwCaveEntryTimeConfig cur = *it;

				if (IsInTimePeriod(cur.nOpenHour, cur.nOpenMinute, cur.nCloseHour, cur.nCloseMinute))
				{
					bIsOpen = true;
					break;
				}

				++it;
			}

			if (!bIsOpen)
			{
				CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(0x3026);
				pMsg->Write<BYTE>(0x07);
				pMsg->WriteStringA(pstCaveConfig->strCannotEnterAtThisTime);
				pPC->SendMsgToPeer(pMsg);
				return true;
			}
		}
	}

	return s_pfnTeleportTo(pPC, stWorldID, stTeleportPos, unk1);
}