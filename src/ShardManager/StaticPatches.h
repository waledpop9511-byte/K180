#pragma once
#include "pch.h"

class CStaticPatches
{
private:
	static void ApplyPartyMatchingDcFix();
	static void SetMaxCharsPerAccount(BYTE btValue);
	static void SetMaxMembersInParty(BYTE btAutoShareCount, BYTE btFfaCount);
	static void ApplyPetPatches();
	static void SetBattleArenaPartyMemberReq(BYTE btValue);

public:
	static void Apply();
};