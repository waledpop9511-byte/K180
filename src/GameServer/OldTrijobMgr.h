#pragma once
#include "pch.h"
#include "../SilkCommonLib/DbRowReader.h"

class CMsgStreamBuffer;
class CGObjPC;


#define __OLD_TRIJOB_NO_ALIAS_SYSTEM
#define __OLD_TRIJOB_DISABLE_EQUIP_TIMER

//Used as DTO, so better explicit pragma align to 1 byte
#pragma pack(push, 1)
struct TBL_OldTrijob
{
	int CharID;

	BYTE JobLvl_Trader;
	int Trader_Exp;
	int Trader_Contribution;
	int Trader_Reward;

	BYTE JobLvl_Robber;
	int Robber_Exp;
	int Robber_Contribution;
	int Robber_Reward;

	BYTE JobLvl_Hunter;
	int Hunter_Exp;
	int Hunter_Contribution;
	int Hunter_Reward;

	//dont like ctor way
	TBL_OldTrijob()
	{
		CharID = -1;

		JobLvl_Trader = 1;
		Trader_Exp = 0;
		Trader_Contribution = 0;
		Trader_Reward = 0;

		JobLvl_Robber = 1;
		Robber_Exp = 0;
		Robber_Contribution = 0;
		Robber_Reward = 0;

		JobLvl_Hunter = 1;
		Hunter_Exp = 0;
		Hunter_Contribution = 0;
		Hunter_Reward = 0;
	}
};
#pragma pack(pop)

struct TBL_CharTrijob
{
	int CharID;
	BYTE JobType;
	BYTE Level;
	int Exp;
	int Contribution;
	int Reward;
};

class COldTrijobMgr
{
private:
	//esi = pSelf
	typedef BYTE(__stdcall* FN_CObjPC_TrijobMgr_GetJobType)();
	static FN_CObjPC_TrijobMgr_GetJobType s_pfnCGObjPC_TrijobMgr_GetJobType;

private:
	void AllowEquipAnyJobSuit();
	void DisableAliasRequirement();
	void DisableEquipTimer();

public:
	void InsertDbJobData(int nCharID);
	bool TryGetOldCharTrijobData(TBL_OldTrijob& result, int nCharID);
	bool TryGetCharTrijobData(TBL_CharTrijob& result, int nCharID);

	void UpdateOldTrijobData(int nCharID);
	void RestoreOldTrijobDataToCurrentTrijobData(int nCharID, BYTE btJobType);

	void SendJobExpInfoMsg(CGObjPC* pPC);
	void SendJobModeChangeMsg(CGObjPC* pPC, BYTE btMode);

	void HandleItemMoveMsg(CGObjPC* pPC, CMsgStreamBuffer* pMsg);

public:
	void Initialize();
};

extern COldTrijobMgr g_OldTrijobMgr;