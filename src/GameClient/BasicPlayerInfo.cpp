#include "pch.h"
#include "BasicPlayerInfo.h"
#include "MemoryUtility.h"
#include "ICPlayer.h"

std::wstring CBasicPlayerInfo::strName;
std::wstring CBasicPlayerInfo::strGuildName;
std::wstring CBasicPlayerInfo::strJobType;
uint32_t CBasicPlayerInfo::nGameID;
BYTE CBasicPlayerInfo::btJobType; //0 = th
BYTE CBasicPlayerInfo::btLevel;
USHORT CBasicPlayerInfo::shRegionID;


void CBasicPlayerInfo::Update()
{
	//disabled for now
	return;
	if (g_pCICPlayer == NULL)
		return;

	strName = g_pCICPlayer->GetCharName();
	strGuildName = g_pCICPlayer->GetGuildName();
	nGameID = g_pCICPlayer->GetGameID();
	btJobType = g_pCICPlayer->GetJobType();
	btLevel = g_pCICPlayer->GetLevel();
	shRegionID = g_pCICPlayer->GetRegionID();

	switch (btJobType)
	{
	case 0:
		strJobType = L"Job Mode (Thief)";
		break;
	case 1:
		strJobType = L"Job Mode (Trader)";
		break;
	case 3:
		strJobType = L"Job Mode (Hunter)";
		break;
	case 4:
		strJobType = L"In Game";
		break;
	}

}