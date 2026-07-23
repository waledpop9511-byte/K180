#pragma once
#include "pch.h"
#include <random>

//From CharData msg.
//ZeroMemory on CHwidManager::Initialize() !
struct SHwidCharData
{
public:
	bool bGotData;

	DWORD dwServerTime;
	DWORD dwRefObjID;
	BYTE btScale;
	BYTE btCurLevel;
	BYTE btMaxLevel;
	DWORD64 qwExpOffset;
	DWORD dwSExpOffset;
	DWORD64 qwGold;
	DWORD dwSkillPoint;
	WORD wRemainStatPoint;
	BYTE btRemainHwanCount;
	DWORD dwGatheredExpPoint;
	DWORD dwHealth;
	DWORD dwMana;
	BYTE btAutoInvestExp;
	BYTE btDailyPK;
	WORD wTotalPK;
	DWORD dwPkPenaltyPoint;
	BYTE btHwanLevel;
	BYTE btFreePvpMode;
	BYTE btInvSize;
	BYTE btInvItemCount;

};

extern SHwidCharData g_stHwidCharData;

class CHwidManager
{
private:
	static std::random_device s_rndDevice;
	static std::mt19937 s_rndMt;

	static BYTE GetRandomByte(BYTE btMin, BYTE btMax);

public:
	static void Initialize();
	static bool Exec();
};