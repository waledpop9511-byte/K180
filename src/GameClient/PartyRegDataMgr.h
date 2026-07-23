#pragma once
#include "pch.h"
#include "RemodelUtility.h"
#include "n_string.h"

#pragma pack(push, 1)
struct SPartyRegData
{
	int nPartyID;
	int nUnk1;
	BYTE btLeaderRace;
	BYTE btMemberCount;
	BYTE btSettingsFlag;
	BYTE btPurpose;
	BYTE btLevelRangeMin;
	BYTE btLevelRangeMax;
	char pad[2]; //prolly coz struct alignment... dont wanna play with it rn, so i just added padding
	w_string_last strLeaderName;
	w_string_last strTitle;

};
#pragma pack(pop)

class CPartyRegDataMgr
{
public:
	REMODEL_DECLARE_VIRTUAL_NOIMPL_DCTOR(CPartyRegDataMgr);

	int nUnk0;
	SPartyRegData stRegData;

	static CPartyRegDataMgr* GetInstance();
};