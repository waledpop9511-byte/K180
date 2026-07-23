#include "pch.h"
#include "StaticPatches.h"
#include "ConfigMgr.h"

#define PARTY_MATCHING_DC_FIX_OFFSET				0x0045055F

#define MAX_CHARS_PER_ACCOUNT_VALUE_OFFSET_1		(0x0040F47C + 2)
#define MAX_CHARS_PER_ACCOUNT_VALUE_OFFSET_2		(0x00429B83 + 2)

#define PARTY_SHARE_PT_MAX_MEMBER_COUNT_OFFSET		(0x0044DE92 + 2)
#define PARTY_FFA_PT_MAX_MEMBER_COUNT_OFFSET		(0x0044DEA3 + 2)
#define BA_PARTY_MEMBER_REQ_COUNT_OFFSET			(0x0066EB6C + 2)


#define PET_MAX_INVENTORY_SIZE_PATCH_OFFSET			(0x00491E70 + 6)


void CStaticPatches::Apply()
{
	SShardManagerConfig* pstShardMgrCfg = CConfigMgr::GetShardManagerConfig();
	SPartyConfig* pstPartyCfg = CConfigMgr::GetPartyConfig();

	//Misc..
	if (pstShardMgrCfg->bEnablePartyMatchingDcFix)
		CStaticPatches::ApplyPartyMatchingDcFix();

	//Misc / account
	CStaticPatches::SetMaxCharsPerAccount(pstShardMgrCfg->btMaxCharsPerAccount);

	//Party
	CStaticPatches::SetMaxMembersInParty(
		pstPartyCfg->btMaxAutoSharePtMemberCount, pstPartyCfg->btMaxFreeForAllPtMemberCount
	);

	//Battle arena party member count for reg..
	CStaticPatches::SetBattleArenaPartyMemberReq(
		pstPartyCfg->btBattleArenaPartyMemberReqCount
	);

	//Pet
	CStaticPatches::ApplyPetPatches();
}

void CStaticPatches::ApplyPartyMatchingDcFix()
{
	//Short relative jump.
	BYTE btInstruction = MEMUTIL_ASM_OPCODE_SHORT_JUMP;
	MEMUTIL_WRITE_VALUE(BYTE, PARTY_MATCHING_DC_FIX_OFFSET, btInstruction);
}

void CStaticPatches::SetMaxCharsPerAccount(BYTE btValue)
{
	MEMUTIL_WRITE_VALUE(BYTE, MAX_CHARS_PER_ACCOUNT_VALUE_OFFSET_1, btValue);
	MEMUTIL_WRITE_VALUE(BYTE, MAX_CHARS_PER_ACCOUNT_VALUE_OFFSET_2, btValue);
}

void CStaticPatches::SetMaxMembersInParty(BYTE btAutoShareCount, BYTE btFfaCount)
{
	MEMUTIL_WRITE_VALUE(BYTE, PARTY_SHARE_PT_MAX_MEMBER_COUNT_OFFSET, btAutoShareCount);
	MEMUTIL_WRITE_VALUE(BYTE, PARTY_FFA_PT_MAX_MEMBER_COUNT_OFFSET, btFfaCount);
}

void CStaticPatches::ApplyPetPatches()
{
	SPetConfig* pstPetConfig = CConfigMgr::GetPetConfig();
	MEMUTIL_WRITE_VALUE(BYTE, PET_MAX_INVENTORY_SIZE_PATCH_OFFSET, pstPetConfig->btGrabPetMaxInventorySize);
}

void CStaticPatches::SetBattleArenaPartyMemberReq(BYTE btValue)
{
	MEMUTIL_WRITE_VALUE(BYTE, BA_PARTY_MEMBER_REQ_COUNT_OFFSET, btValue);
}