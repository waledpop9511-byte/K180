#include "pch.h"
#include "StaticPatches.h"
#include "IGObj.h"
#include "GObjPC.h"
#include "MsgStreamBuffer.h"
#include "RefDataManager.h"
#include "ItemCustoms.h"
#include "InstanceDataManager.h"
#include "PcInstanceState.h"

class CGObj;
class CInstance;

const char* szUnknown = "Unknown";

//Cap
#define CHAR_MAX_LEVEL_OFFSET											0x004E52C9
#define CHAR_MAX_LEVEL_OFFSET_SECOND									0x004E5475
#define CHAR_MAX_LEVEL_OFFSET_THIRD										0x004E53FF
#define PET_MAX_LEVEL_OFFSET											0x004D641E
#define CH_MASTERY_MAX_LEVEL_OFFSET										0x0059C5E7
#define EU_MASTERY_MAX_LEVEL_OFFSET										0x00B46130

//Rates
#define RATE_LIMIT_BYPASS_INDIVIDUAL_OFFSET								0x0042714E
#define RATE_LIMIT_BYPASS_PARTY_OFFSET									0x004271F7
#define RATE_LIMIT_BYPASS_DROP_ITEM_RATIO_OFFSET						0x004272A2
#define RATE_LIMIT_BYPASS_DROP_GOLD_RATIO_OFFSET						0x0042734B

//Null instance fix
#define GOBJ_GET_CHAR_NAME_FUNC_OFFSET									0x004A66D0
#define GOBJ_GET_NICK_NAME_FUNC_OFFSET									0x004DDC50

//Green book
#define GREEN_BOOK_NOP_OFFSET_1											0x004142E2
#define GREEN_BOOK_NOP_OFFSET_2											0x0041474D

//Quest
#define QUEST_RAISE_EVENT_DISABLE_MSG_OFFSET							0x005805C8

//Flag world
#define FLAG_WORLD_KILL_REWARD_CODENAME_OFFSET							0x005F19AA
#define FLAG_WORLD_KILL_REWARD_COUNT_OFFSET								0x005F1998
#define FLAG_WORLD_WIN_REWARD_CODENAME_OFFSET							0x00646D43
#define FLAG_WORLD_WIN_REWARD_COUNT_OFFSET								0x00646D41

//Arena
#define BATTLE_ARENA_REWARD_CODENAME_OFFSET								0x006691C7
#define BATTLE_ARENA_GUILD_AND_JOB_WIN_REWARD_COUNT_OFFSET				0x0066915C
#define BATTLE_ARENA_GUILD_AND_JOB_LOSE_REWARD_COUNT_OFFSET				0x00669177
#define BATTLE_ARENA_PARTY_AND_RANDOM_WIN_REWARD_COUNT_OFFSET			0x00669163
#define BATTLE_ARENA_PARTY_AND_RANDOM_LOSE_REWARD_COUNT_OFFSET			0x0066917E

//PK
#define PK_MIN_LEVEL_OFFSET												0x005295DB
#define PK_MIN_LEVEL_FOR_ITEM_DROP_OFFSET								0x004E6A34
//The result code when checking attack level req.. if u wanna
//disable PK system, need to also set min req lvl to max (for ex 0xFF 255)
#define PK_DISABLE_ATTACK_PATCH_OFFSET									(0x005295E1 + 3)

//Job
#define JOB_MAX_LEVEL_OFFSET											0x0060DE6C
//2 nops here.
#define JOB_DISABLE_JOB_NPC_SPAWN_OFFSET_1								0x0060C4A9
//xor eax, eax
#define JOB_DISABLE_JOB_NPC_SPAWN_OFFSET_2								0x0060C4AB
#define JOB_TEMPLE_ENTRY_BUTTON_LEVEL_OFFSET							0x0051AE72
#define JOB_TEMPLE_AP_LEVEL_OFFSET										0x0051ABE9

#define JOB_FFA_ENABLE_OFFSET											0x004EB62E //0x004E247C
#define JOB_FFA_ENABLE_SAME_JOB_ITEM_PICK_OFFSET						0x00525E37

//5 payload, 13 nops in total
#define JOB_FFA_DISABLE_PK_PENALTY_OFFSET								0x004EB62E

#define JOB_LEAVE_PENALTY_SEC_OFFSET_1									(0x004E816C + 1)
#define JOB_LEAVE_PANALTY_PATCH_TMP_JOB_ID_OFFSET_1						(0x004E8171 + 1)
#define JOB_LEAVE_PENALTY_SEC_OFFSET_2									(0x005124BA + 1)
#define JOB_LEAVE_PANALTY_PATCH_TMP_JOB_ID_OFFSET_2						(0x005124BF + 1)

//Guild
#define GUILD_UNION_MAX_CHAT_PLAYERS_OFFSET								0x005C4B46
#define GUILD_LEVEL_REQ_FOR_MERCENARY_SPAWN_OFFSET						0x004FD02B
#define GUILD_ALLOW_NON_GM_SPAWN_MERCENARIES_OFFSET						0x004FD045
#define GUILD_DISABLE_GRANT_NAME_RESTRICTION_OFFSET_1					0x00517C20
#define GUILD_DISABLE_GRANT_NAME_RESTRICTION_OFFSET_2					0x005C75AB
#define GUILD_DISABLE_LEAVE_TIME_PENALTY_OFFSET_1						0x005C3F84
#define GUILD_DISABLE_DISBAND_TIME_PENALTY_OFFSET_1						0x005C8B2D


//Alchemy
#define ALCHEMY_MIN_ITEM_LEVEL_FOR_ASTRAL_TAKING_EFFECT_OFFSET			0x00506D94
#define ALCHEMY_ITEM_LEVEL_FOR_ASTRAL_RECOVERY_OFFSET					0x00506DD3

//Academy
#define ACADEMY_CREATION_LEVEL_REQUIREMENT_OFFSET						0x004E46C5
#define ACADEMY_CREATION_GOLD_REQUIREMENT_OFFSET						0x004E46E2
#define ACADEMY_MAX_SUB_MENTOR_COUNT_OFFSET								0x005E4457
#define ACADEMY_MAX_APPRENTICES_COUNT_OFFSET							0x005E44D7
#define ACADEMY_SUB_MENTOR_LEVEL_REQUIREMENT_OFFSET_1					0x005192CF			
#define ACADEMY_APPRENTICE_LEVEL_REQUIREMENT_OFFSET_1					0x00519304
#define ACADEMY_SUB_MENTOR_LEVEL_REQUIREMENT_OFFSET_2					0x005196CE
#define ACADEMY_APPRENTICE_LEVEL_REQUIREMENT_OFFSET_2					0x00519713
#define ACADEMY_SUB_MENTOR_LEVEL_REQUIREMENT_OFFSET_3					0x00519885
#define ACADEMY_APPRENTICE_LEVEL_REQUIREMENT_OFFSET_3					0x00519895
#define ACADEMY_DISBAND_PENALTY_OFFSET									0x005DD36B

//Monster
#define MONSTER_GIANT_SPAWN_DISABLE_PATCH_OFFSET_1						0x0056093C
#define MONSTER_GIANT_SPAWN_DISABLE_PATCH_OFFSET_2						0x0056093F

//NPC
#define NPC_SET_AVAILABLE_INTERACTIONS_FUNC_OFFSET						0x004C6350
#define NPC_ADD_AVAILABLE_INTERACTION_FUNC_OFFSET						0x004C3F50
#define NPC_MAX_LEVEL_TO_TELEPORT_AT_DEATH_POS__OR_RECALL_POINT_OFFSET	0x004F36F4

//Misc, Client side for ressurect at same pos offset = 0x00797E21
#define MISC_MAX_LEVEL_FOR_RESSURECT_AT_SAME_POS_OFFSET					0x00510180

//Other
#define MSG_WRITE_OUT_FUNC_OFFSET										0x00936640

//Pet
#define GRAB_PET_PER_PAGE_INVENTORY_SIZE_OFFSET							0x004D6F9F
#define GRAB_PET_TOTAL_INVENTORY_SIZE_OFFSET							(0x006A6170 + 6)

#define CGOBJPC_COS_MANAGER_POSITION_OFFSET								0x004FA430

#define CGOBJPC_USE_ITEM_OFFSET											0x00510980

#define JOB_LOGOUT_DELAY_SECS_VALUE_OFFSET								(0x0050EFD5 + 6)

#define NON_ENCODED_ITEM_REQUEST_PATCH_OFFSET							0x005109FA



//Drop
#define DROP_PROB_GROUP_COUNT_MAX										36

#define DROP_ALCHEMY_TABLET_PROB_GROUP_COUNT_VALUE_OFFSET				(0x006BDD84 + 1)
#define DROP_ALCHEMY_MAGIC_STONE_PROB_GROUP_COUNT_VALUE_OFFSET			(0x006BDDA9 + 1)
#define DROP_ALCHEMY_ATTR_STONE_PROB_GROUP_COUNT_VALUE_OFFSET			(0x006BDDCE + 1)


#define DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_1						(0x00726EC7 + 1)
#define DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_2						(0x00726F03 + 1)
#define DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_3						(0x00726F3E + 1)
#define DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_4						(0x00726F7A + 1)
#define DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_5						(0x00726FB9 + 1)
#define DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_6						(0x00726FF8 + 1)
#define DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_7						(0x00727037 + 1)
#define DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_8						(0x00727077 + 1)
#define DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_9						(0x007270B7 + 1)
#define DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_10						(0x007270F7 + 1)
#define DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_11						(0x00727137 + 1)

#define DISABLE_REF_DUNGEON_NOT_FOUND_MSG_PATCH_OFFSET					0x0054211F

DWORD arrMaxRewardGoldPatchOffsets_QuestnEventCommon[] =
{
#if 1 == 0
	//CQTUTORIAL2_CH_3::Func_67
	0x0087F163 + 1, 0x0087F16A + 1,
	//CQTUTORIAL2_CH_4::Func_67
	0x00880D63 + 1, 0x00880D6A + 1,
	//CQTUTORIAL2_EU_3::Func_67
	0x00885933 + 1, 0x0088593A + 1,
	//CQTUTORIAL2_EU_4::Func_67
	0x00887073 + 1, 0x0088707A + 1,
	//CQTUTORIAL_CH_6::Func_67
	0x00889343 + 1, 0x0088934A + 1,
	//CQTUTORIAL_EU_6::Func_67
	0x0088A243 + 1, 0x0088A24A + 1
#endif

	//CBasicQuest::Func_65
	0x00924468 + 1, 0x0092446F + 1,
	0x0092463F + 1, 0x00924646 + 1,
	0x00924786 + 1, 0x0092478D + 1,

	//CBasicQuest::Func_67
	0x00924F6F + 1, 0x00924F76 + 1,

	//CBasicQuest::Func_97
	0x00929384 + 1, 0x0092938B + 1,

	//CNormalEvent::Func_26
	0x0092F07F + 1, 0x0092F086 + 1

};

//Inline hooks, kinda mess to use dwords here but ok for now
const DWORD ORIG_UNIQUE_ENTERED_MSG_CALL_ADDR = 0x00936640;
const DWORD ORIG_UNIQUE_KILLED_MSG_CALL_ADDR = 0x00936640;
const DWORD UNIQUE_ENTERED_MSG_HOOK_JUMPBACK = 0x00414DB5;
const DWORD UNIQUE_KILLED_MSG_HOOK_JUMPBACK = 0x00414BAE;
const DWORD UNIQUE_ENTERED_MSG_HOOK_ADDR = 0x00414DB0;
const DWORD UNIQUE_KILLED_MSG_HOOK_ADDR = 0x00414BA9;


typedef int (WINAPI* fnMessageBoxA)(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType);
typedef int (WINAPI* fnMessageBoxW)(HWND hWnd, LPCSTR lpText, LPCWSTR lpCaption, UINT uType);
typedef const char* (__thiscall* fnGetCharName)(CGObj* pObj);
typedef const char* (__thiscall* fnGetNickName)(CGObj* pObj);
typedef bool(__thiscall* fnCGObjNPCNPC_SetAvailableInteractions)(IGObj*, int a2, int a3, int a4, int a5, int a6);
typedef void* (__thiscall* fnCGObjNPCNPC_AddAvailableInteraction)(IGObj*, int nInteractionID);

class CGObjPC_CosManager;
typedef void* (__stdcall* fnCGObjPC_COSManager_Position)(CGObjPC_CosManager* pMgr);
typedef void(__thiscall* FN_CGOBJPC_USEITEM)(CGObjPC* pPC, CMsgStreamBuffer* pMsg);


void __stdcall LogUniqueMonsterEntered(char* szUniqueName);
void __stdcall LogUniqueMonsterKilled(char* szUniqueName, char* szKillerName);

//__declspec(naked) void
void MyOnUniqueEnteredMsg();
void MyOnUniqueKilledMsg();

//Need to obtain addrs by GetProcAddress for those.
fnMessageBoxA pfnOrigMessageBoxA													= NULL;
fnMessageBoxW pfnOrigMessageBoxW													= NULL;
fnGetCharName pfnOrigGetCharName													= NULL;
fnGetNickName pfnOrigGetNickName													= NULL;
fnCGObjPC_COSManager_Position pfnOrigCGObjPC_CosManager_Position					= NULL;


//This are static.
fnCGObjNPCNPC_SetAvailableInteractions pfnOrigCGObjNPCNPC_SetAvailableInteractions =
reinterpret_cast<fnCGObjNPCNPC_SetAvailableInteractions>(NPC_SET_AVAILABLE_INTERACTIONS_FUNC_OFFSET);

fnCGObjNPCNPC_AddAvailableInteraction pfnOrigCGObjNPCNPC_AddAvailableInteraction =
reinterpret_cast<fnCGObjNPCNPC_AddAvailableInteraction>(NPC_ADD_AVAILABLE_INTERACTION_FUNC_OFFSET);

//25.04.2021 update.
FN_CGOBJPC_USEITEM pfnOrigCGObjPC_UseItem =
reinterpret_cast<FN_CGOBJPC_USEITEM>(CGOBJPC_USE_ITEM_OFFSET);

CInstance* GetGObjInstance(CGObj* pObj)
{
	return MEMUTIL_READ_BY_PTR_OFFSET(pObj, 0x34, CInstance*);
}


int WINAPI MyMessageBoxA(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType)
{
	LOG_WRITE(LOG_NORMAL, "MessageBoxA - (Caption %s, Text %s)", lpCaption, lpText);
	return 1;
}


const char* __fastcall MyGetCharName(CGObj* pObj, LPVOID /* dummy edx */)
{
	if (pObj == NULL)
		return szUnknown;

	if (GetGObjInstance(pObj) == NULL)
		return szUnknown;

	return pfnOrigGetCharName(pObj);
}

const char* __fastcall MyGetNickName(CGObj* pObj, LPVOID /* dummy edx */)
{
	if (pObj == NULL)
		return szUnknown;

	if (GetGObjInstance(pObj) == NULL)
		return szUnknown;

	return pfnOrigGetNickName(pObj);
}

void* __stdcall MyCGObjPC_COSManager_Position(CGObjPC_CosManager* pMgr)
{
	IGObj* pPC = MEMUTIL_READ_BY_PTR_OFFSET(pMgr, 0x2C, IGObj*);
	DWORD dwRetAddr = (DWORD)(REMODEL_GET_RETURN_ADDRESS());

	LOG_WRITE(LOG_NORMAL, "%s -> pPC = 0x%p, CharName = %s RetAddr = 0x%x", __FUNCTION__, pPC, pPC->GetCharName(), dwRetAddr);

	if (dwRetAddr == 0x004DF8B0)
	{
		SPosInfo pos;
		pPC->GetPosInfo(pos);

		if (pos.wRegionID == 25000)
		{
			LOG_WRITE(LOG_NORMAL, "%s->Disabling COS positioning on region 25000 !", __FUNCTION__);
			return NULL;
		}
	}

	return pfnOrigCGObjPC_CosManager_Position(pMgr);
}


void __fastcall MyCGObjPC_UseItem(CGObjPC* pPC, void* /* dummy edx */, CMsgStreamBuffer* pMsg)
{
	try
	{
		__int16 oldReadPos = pMsg->GetReadPos();
		__int16 oldWritePos = pMsg->GetWritePos();

		__int16 bytesToRead = (oldWritePos - 6);

		pMsg->SetReadPos(6);

		BYTE btSlotIndex = pMsg->Read<BYTE>();

		pMsg->SetReadPos(oldReadPos);

		IGObj* pItem = pPC->GetItemAtStorageSlot(btSlotIndex);
		
		if (pItem != NULL)
		{
			CPcInstanceState* pInstState = g_pIDM->GetStateForPC(pPC);
			if (pInstState != NULL)
			{
				// if (shItemBitmap == 0x29ED || shItemBitmap == 0x29EC)
				if (pItem->GetTypeID() == 0x29ED || pItem->GetTypeID() == 0x29EC)
					pInstState->SetInt(E_PC_INSTANCE_STATE_INT::LAST_USED_GLOBAL_CHAT_ITEM_REF_ID, pItem->GetRefObjID());
			}


			bool isDisabled = CRefDataManager::IsItemDisabled(pPC, pItem);

			if (isDisabled)
			{
				//"msg not completely used" fix.
				pMsg->SetReadPos(oldWritePos);

				//printf("%s -> This item (%s) is disabled here.", __FUNCTION__, pItem->GetCodeName());
				CMsgStreamBuffer* pNoticeMsg = pPC->AllocMsgForPeer(0x3026);
				pNoticeMsg->Write<BYTE>(7); //Notice
				pNoticeMsg->WriteStringA("This item can not be used in fortress or on job mode.");

				//FreeMsg is called by net engine.
				pPC->SendMsgToPeer(pNoticeMsg);

				return;
			}
		}
		else
		{
			LOG_WRITE(LOG_WARNING, "%s entered, but !!! pItem at requested slot == NULL !!! CharName = %s",
				__FUNCTION__, pPC->GetCharName()
			);
		}
	}
	catch (...)
	{
		printf("%s - exception occoured", __FUNCTION__);
	}

	return pfnOrigCGObjPC_UseItem(pPC, pMsg);
}


bool __fastcall MyCGObjNPCNPC_SetAvailableInteractions(IGObj* pObj, void* /* dummy edx */, int a2, int a3, int a4, int a5, int a6)
{
	bool bOrigResult = pfnOrigCGObjNPCNPC_SetAvailableInteractions(pObj, a2, a3, a4, a5, a6);

	const char* szCodeName128 = pObj->GetCodeName();
	//printf("[%s] NPC CodeName128 = [%s], ptr [0x%p]", __FUNCTION__, szCodeName128, pObj);

	__DBSET_CUSTOM_NPC_INTERACTION_DB_RECORD_LST lst = CConfigMgr::GetCustomNpcInteractions();

	__DBSET_CUSTOM_NPC_INTERACTION_DB_RECORD_LST_IT it = lst.begin();
	__DBSET_CUSTOM_NPC_INTERACTION_DB_RECORD_LST_IT end = lst.end();

	for (; it != end; it++)
	{
		SCustomNpcInteractionDbRecord record = (SCustomNpcInteractionDbRecord)(*it);
		if (strcmp(record.szCodeName128, szCodeName128) == 0)
		{
			//DWORD res = reinterpret_cast<int(__thiscall*)(IGObj*, int)>(0x4C3F50)(pObj, record.nInteractionID);
			void* res = pfnOrigCGObjNPCNPC_AddAvailableInteraction(pObj, record.nInteractionID);
			LOG_WRITE(LOG_NORMAL, "[%s] Added custom interaction mode for npc [%s] interaction id [%d] result 0x%x.", __FUNCTION__,
				szCodeName128, record.nInteractionID, res
			);
		}
	}

	return bOrigResult;
}

void __stdcall LogUniqueMonsterEntered(char* szUniqueName)
{
	//printf("entered unique name = %s", szUniqueName);
	//CDbMgr::GetMiscDbSet()->CallUniqueEnteredSP(szUniqueName);
}

void __stdcall LogUniqueMonsterKilled(char* szUniqueName, char* szKillerName)
{
	//printf("unique monster killed, unique = %s, killer = %s", szUniqueName, szKillerName);
	//CDbMgr::GetMiscDbSet()->CallUniqueKilledSP(szUniqueName, szKillerName);
}

__declspec(naked) void MyOnUniqueEnteredMsg()
{
	__asm push eax;
	__asm call LogUniqueMonsterEntered;
	__asm call ORIG_UNIQUE_ENTERED_MSG_CALL_ADDR;
	__asm jmp UNIQUE_ENTERED_MSG_HOOK_JUMPBACK;
}

__declspec(naked) void MyOnUniqueKilledMsg()
{
	__asm push ecx;
	__asm push eax;
	__asm call LogUniqueMonsterKilled;
	__asm call ORIG_UNIQUE_KILLED_MSG_CALL_ADDR;
	__asm jmp UNIQUE_KILLED_MSG_HOOK_JUMPBACK;
}

bool CStaticPatches::Apply()
{
	/*
	pfnOrigCGObjPC_CosManager_Position = reinterpret_cast<fnCGObjPC_COSManager_Position>(CGOBJPC_COS_MANAGER_POSITION_OFFSET);
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)pfnOrigCGObjPC_CosManager_Position, MyCGObjPC_COSManager_Position);
	DetourTransactionCommit();
	*/
	SGameServerConfig* pstGameServerConfig = CConfigMgr::GetGameServerConfig();
	SFlagWorldCustomConfig* pstFlagWorldConfig = CConfigMgr::GetFlagWorldConfig();
	SBattleArenaCustomConfig* pstBattleArenaConfig = CConfigMgr::GetBattleArenaConfig();
	SPKCustomConfig* pstPKConfig = CConfigMgr::GetPKConfig();
	SJobCustomConfig* pstJobConfig = CConfigMgr::GetJobConfig();
	SGuildCustomConfig* pstGuildConfig = CConfigMgr::GetGuildConfig();
	SAlchemyCustomConfig* pstAlchemyConfig = CConfigMgr::GetAlchemyConfig();
	SAcademyCustomConfig* pstAcademyConfig = CConfigMgr::GetAcademyConfig();
	SMonsterCustomConfig* pstMonsterConfig = CConfigMgr::GetMonsterConfig();
	SNPCConfig* pstNpcConfig = CConfigMgr::GetNpcConfig();
	SMiscConfig* pstMiscConfig = CConfigMgr::GetMiscConfig();
	SPetConfig* pstPetConfig = CConfigMgr::GetPetConfig();
	SWinterEventConfig* pstWinterEventConfig = CConfigMgr::GetWinterEventConfig();

	LPCSTR lpszCodename = NULL;

	//==============================================================================================================================

	//Basic gameserver cfg
	MEMUTIL_WRITE_VALUE(BYTE, CHAR_MAX_LEVEL_OFFSET, pstGameServerConfig->btMaxCharLevel);

	//NOTE: Needs to be tested (27.11.2022 - seems ok)
	DWORD dwLevelTemp = (pstGameServerConfig->btMaxCharLevel - 1) << 2;

	BYTE btLvlMax = pstGameServerConfig->btMaxCharLevel;
	MEMUTIL_WRITE_VALUE(DWORD, CHAR_MAX_LEVEL_OFFSET_SECOND, dwLevelTemp);
	MEMUTIL_WRITE_VALUE(BYTE, CHAR_MAX_LEVEL_OFFSET_THIRD, btLvlMax);
	MEMUTIL_WRITE_VALUE(BYTE, PET_MAX_LEVEL_OFFSET, pstGameServerConfig->btMaxPetLevel);
	MEMUTIL_WRITE_VALUE(DWORD, CH_MASTERY_MAX_LEVEL_OFFSET, pstGameServerConfig->dwMaxChinaMasteryLevel);

	LDOUBLE dblTmpMaxEuroMastery = static_cast<LDOUBLE>(pstGameServerConfig->dwMaxEuropeMasteryLevel);
	MEMUTIL_WRITE_VALUE(LDOUBLE, EU_MASTERY_MAX_LEVEL_OFFSET, dblTmpMaxEuroMastery);

	if (pstGameServerConfig->bBypassRatesLimit)
	{
		BYTE btPayload = 0x42;
		MEMUTIL_WRITE_VALUE(BYTE, RATE_LIMIT_BYPASS_INDIVIDUAL_OFFSET, btPayload);
		MEMUTIL_WRITE_VALUE(BYTE, RATE_LIMIT_BYPASS_PARTY_OFFSET, btPayload);
		MEMUTIL_WRITE_VALUE(BYTE, RATE_LIMIT_BYPASS_DROP_ITEM_RATIO_OFFSET, btPayload);
		MEMUTIL_WRITE_VALUE(BYTE, RATE_LIMIT_BYPASS_DROP_GOLD_RATIO_OFFSET, btPayload);
	}

	if (pstGameServerConfig->bEnableNullInstanceFix)
	{
		pfnOrigGetCharName = reinterpret_cast<fnGetCharName>(GOBJ_GET_CHAR_NAME_FUNC_OFFSET);
		pfnOrigGetNickName = reinterpret_cast<fnGetNickName>(GOBJ_GET_NICK_NAME_FUNC_OFFSET);

		DetourTransactionBegin();
		DetourAttach(&(PVOID&)pfnOrigGetCharName, MyGetCharName);
		DetourAttach(&(PVOID&)pfnOrigGetNickName, MyGetNickName);
		DetourTransactionCommit();
	}

	if (pstGameServerConfig->bDisableGreenBook)
	{
		MEMUTIL_NOP(GREEN_BOOK_NOP_OFFSET_1, 8);
		MEMUTIL_NOP(GREEN_BOOK_NOP_OFFSET_2, 5);
	}

	if (pstGameServerConfig->bRedirectMsgBoxes)
	{
		HMODULE hUser32 = GetModuleHandleA("User32.dll");
		pfnOrigMessageBoxA = reinterpret_cast<fnMessageBoxA>(GetProcAddress(hUser32, "MessageBoxA"));

		DetourTransactionBegin();
		DetourAttach(&(PVOID&)pfnOrigMessageBoxA, MyMessageBoxA);
		DetourTransactionCommit();
	}

	if (pstGameServerConfig->bDisableQuestRaiseEventMsg)
		MEMUTIL_NOP(QUEST_RAISE_EVENT_DISABLE_MSG_OFFSET,  19);

	if (pstGameServerConfig->bDisableRefDungeonNotFoundMsg)
		MEMUTIL_NOP(DISABLE_REF_DUNGEON_NOT_FOUND_MSG_PATCH_OFFSET, 5);

	//==============================================================================================================================

	//CTF - Kill reward
	lpszCodename = static_cast<LPCSTR>(pstFlagWorldConfig->strFlagWorldKillRewardCodename.c_str());
	MEMUTIL_WRITE_VALUE(LPCSTR, FLAG_WORLD_KILL_REWARD_CODENAME_OFFSET, lpszCodename);
	MEMUTIL_WRITE_VALUE(BYTE, FLAG_WORLD_KILL_REWARD_COUNT_OFFSET, pstFlagWorldConfig->btFlagWorldKillRewardCount);


	//CTF - Win reward
	lpszCodename = static_cast<LPCSTR>(pstFlagWorldConfig->strFlagWorldWinRewardCodename.c_str());
	MEMUTIL_WRITE_VALUE(LPCSTR, FLAG_WORLD_WIN_REWARD_CODENAME_OFFSET, lpszCodename);
	MEMUTIL_WRITE_VALUE(BYTE, FLAG_WORLD_WIN_REWARD_COUNT_OFFSET, pstFlagWorldConfig->btFlagWorldWinRewardCount);

	//==============================================================================================================================

	//BattleArena - reward codename
	lpszCodename = static_cast<LPCSTR>(pstBattleArenaConfig->strBattleArenaRewardCodename.c_str());
	MEMUTIL_WRITE_VALUE(LPCSTR, BATTLE_ARENA_REWARD_CODENAME_OFFSET, lpszCodename);

	//BattleArena - Guild and job win reward count
	MEMUTIL_WRITE_VALUE(BYTE, BATTLE_ARENA_GUILD_AND_JOB_WIN_REWARD_COUNT_OFFSET, pstBattleArenaConfig->btBattleArenaGuildAndJobWinRewardCount);

	//BattleArena - Guild and job lose reward count
	MEMUTIL_WRITE_VALUE(BYTE, BATTLE_ARENA_GUILD_AND_JOB_LOSE_REWARD_COUNT_OFFSET, pstBattleArenaConfig->btBattleArenaGuildAndJobLoseRewardCount);

	//BattleArena - Party and random win reward count
	MEMUTIL_WRITE_VALUE(BYTE, BATTLE_ARENA_PARTY_AND_RANDOM_WIN_REWARD_COUNT_OFFSET, pstBattleArenaConfig->btBattleArenaPartyAndRandomWinRewardCount);

	//BattleArena - Party and random lose reward count
	MEMUTIL_WRITE_VALUE(BYTE, BATTLE_ARENA_PARTY_AND_RANDOM_LOSE_REWARD_COUNT_OFFSET, pstBattleArenaConfig->btBattleArenaPartyAndRandomLoseRewardCount);

	//==============================================================================================================================

	//PK
	MEMUTIL_WRITE_VALUE(BYTE, PK_MIN_LEVEL_OFFSET, pstPKConfig->btMinLevel);
	MEMUTIL_WRITE_VALUE(BYTE, PK_MIN_LEVEL_FOR_ITEM_DROP_OFFSET, pstPKConfig->btMinLevelForItemDrop);


	if (pstPKConfig->bDisablePkAttack)
	{
		MEMUTIL_WRITE_VALUE(BYTE, PK_MIN_LEVEL_OFFSET, 250);
		MEMUTIL_WRITE_VALUE(WORD, PK_DISABLE_ATTACK_PATCH_OFFSET, 1);
	}

	//==============================================================================================================================

	//Job
	MEMUTIL_WRITE_VALUE(BYTE, JOB_MAX_LEVEL_OFFSET, pstJobConfig->btMaxLevel);

	//Job - temple access
	MEMUTIL_WRITE_VALUE(BYTE, JOB_TEMPLE_ENTRY_BUTTON_LEVEL_OFFSET, pstJobConfig->btJobCaveApLevel);
	MEMUTIL_WRITE_VALUE(BYTE, JOB_TEMPLE_AP_LEVEL_OFFSET, pstJobConfig->btJobCaveApLevel);

	if (pstJobConfig->bDisableJobNpcSpawn)
	{
		//Remove 'jl' instruction, so res is always 0 (next patch).
		MEMUTIL_NOP(JOB_DISABLE_JOB_NPC_SPAWN_OFFSET_1, 2);

		//xor eax, eax
		char payload[2] = { 0x33, 0xC0 };
		MEMUTIL_WRITE_POINTER(JOB_DISABLE_JOB_NPC_SPAWN_OFFSET_2, &payload, sizeof(payload));
	}

	
	
	if (pstJobConfig->bEnableJobFriendlyFire)
	{
		char payload[6] = 
		{
			//mov eax, 1
			0xB8 , 0x01, 0x00, 0x00, 0x00,
			//ret
			0xC3
		};
		MEMUTIL_WRITE_POINTER(JOB_FFA_ENABLE_OFFSET, &payload, sizeof(payload));

		//26.01.2023 - enable item pick of same job
		MEMUTIL_NOP(JOB_FFA_ENABLE_SAME_JOB_ITEM_PICK_OFFSET, 6);
	}

	if (pstJobConfig->bDisableJobFriendlyFirePkPenalty)
	{
		/*
		//diasm: jmp 0x004E66F5
		char payload[5] = { 0xE9, 0x7C, 0xFF, 0xFF, 0xFF };
		MEMUTIL_NOP(JOB_FFA_DISABLE_PK_PENALTY_OFFSET, 13);
		MEMUTIL_WRITE_POINTER(JOB_FFA_DISABLE_PK_PENALTY_OFFSET, &payload, sizeof(payload));
		*/
	}

	MEMUTIL_WRITE_VALUE(DWORD, JOB_LOGOUT_DELAY_SECS_VALUE_OFFSET, pstJobConfig->btLogoutDelaySecs);


	MEMUTIL_WRITE_VALUE(DWORD, JOB_LEAVE_PENALTY_SEC_OFFSET_1, pstJobConfig->nJobLeavePenaltySec);
	//25 is temporal timed job id used for interception @ CTF_PenaltyKeeper
	MEMUTIL_WRITE_VALUE(BYTE, JOB_LEAVE_PANALTY_PATCH_TMP_JOB_ID_OFFSET_1, 25); //todo: mode job id to DEFINE ?

	MEMUTIL_WRITE_VALUE(DWORD, JOB_LEAVE_PENALTY_SEC_OFFSET_2, pstJobConfig->nJobLeavePenaltySec);
	//25 is temporal timed job id used for interception @ CTF_PenaltyKeeper
	MEMUTIL_WRITE_VALUE(BYTE, JOB_LEAVE_PANALTY_PATCH_TMP_JOB_ID_OFFSET_2, 25); //todo: mode job id to DEFINE ?

	//==============================================================================================================================

	//Guild
	MEMUTIL_WRITE_VALUE(BYTE, GUILD_UNION_MAX_CHAT_PLAYERS_OFFSET, pstGuildConfig->btMaxUnionChatPlayers);
	MEMUTIL_WRITE_VALUE(BYTE, GUILD_LEVEL_REQ_FOR_MERCENARY_SPAWN_OFFSET, pstGuildConfig->btMinGuildLevelForMercenarySpawn);

	if (pstGuildConfig->bAllowNonGmMercenarySpawn)
	{
		//short jmp, skip check if summoner is guild master
		BYTE btInstruction = 0xEB;
		MEMUTIL_WRITE_VALUE(BYTE, GUILD_ALLOW_NON_GM_SPAWN_MERCENARIES_OFFSET, btInstruction);
	}

	if (pstGuildConfig->bDisableGrantNameRestriction)
	{
		//Short jmp, skip check if guild level is >= 4 and the player is guild master
		BYTE btInstruction = 0xEB;
		MEMUTIL_WRITE_VALUE(BYTE, GUILD_DISABLE_GRANT_NAME_RESTRICTION_OFFSET_1, btInstruction);
		MEMUTIL_WRITE_VALUE(BYTE, GUILD_DISABLE_GRANT_NAME_RESTRICTION_OFFSET_2, btInstruction);
	}

	if (pstGuildConfig->bDisableLeaveTimePenalty)
	{
		MEMUTIL_NOP(GUILD_DISABLE_LEAVE_TIME_PENALTY_OFFSET_1, 30);
	}


	if (pstGuildConfig->bDisableDisbandTimePenalty)
	{
		MEMUTIL_NOP(GUILD_DISABLE_DISBAND_TIME_PENALTY_OFFSET_1, 36);
	}

	//==============================================================================================================================

	//Alchemy
	MEMUTIL_WRITE_VALUE(BYTE, ALCHEMY_MIN_ITEM_LEVEL_FOR_ASTRAL_TAKING_EFFECT_OFFSET, pstAlchemyConfig->btMinItemLevelForAstralToTakeEffect);
	MEMUTIL_WRITE_VALUE(BYTE, ALCHEMY_ITEM_LEVEL_FOR_ASTRAL_RECOVERY_OFFSET, pstAlchemyConfig->btItemLevelForAstralRecovery);

	//==============================================================================================================================

	//Academy
	MEMUTIL_WRITE_VALUE(BYTE, ACADEMY_CREATION_LEVEL_REQUIREMENT_OFFSET, pstAcademyConfig->btCreationLevelRequirement);
	MEMUTIL_WRITE_VALUE(DWORD, ACADEMY_CREATION_GOLD_REQUIREMENT_OFFSET, pstAcademyConfig->dwCreationGoldRequirement);
	MEMUTIL_WRITE_VALUE(BYTE, ACADEMY_MAX_SUB_MENTOR_COUNT_OFFSET, pstAcademyConfig->btMaxSubMentors);
	MEMUTIL_WRITE_VALUE(BYTE, ACADEMY_MAX_APPRENTICES_COUNT_OFFSET, pstAcademyConfig->btMaxApprentices);

	//Two first level values need to be decreased by 1, this is how it is at GS (see IDA).
	BYTE btTmpLevel;

	btTmpLevel = pstAcademyConfig->btSubMentorLevelRequirement - 1;
	MEMUTIL_WRITE_VALUE(BYTE, ACADEMY_SUB_MENTOR_LEVEL_REQUIREMENT_OFFSET_1, btTmpLevel);
	btTmpLevel = pstAcademyConfig->btApprenticeLevelRequirement - 1;
	MEMUTIL_WRITE_VALUE(BYTE, ACADEMY_APPRENTICE_LEVEL_REQUIREMENT_OFFSET_1, btTmpLevel);

	MEMUTIL_WRITE_VALUE(BYTE, ACADEMY_SUB_MENTOR_LEVEL_REQUIREMENT_OFFSET_2, pstAcademyConfig->btSubMentorLevelRequirement);
	MEMUTIL_WRITE_VALUE(BYTE, ACADEMY_APPRENTICE_LEVEL_REQUIREMENT_OFFSET_2, pstAcademyConfig->btApprenticeLevelRequirement);
	MEMUTIL_WRITE_VALUE(BYTE, ACADEMY_SUB_MENTOR_LEVEL_REQUIREMENT_OFFSET_3, pstAcademyConfig->btSubMentorLevelRequirement);
	MEMUTIL_WRITE_VALUE(BYTE, ACADEMY_APPRENTICE_LEVEL_REQUIREMENT_OFFSET_3, pstAcademyConfig->btApprenticeLevelRequirement);

	MEMUTIL_WRITE_VALUE(DWORD, ACADEMY_DISBAND_PENALTY_OFFSET, pstAcademyConfig->dwDisbandPenaltySeconds);

	//==============================================================================================================================
	//Monster

	if (pstMonsterConfig->bDisableGiantSpawn)
	{
		//Monster type
		BYTE btPayload1 = 0xF0;
		BYTE btPayload2 = 0x00;

		MEMUTIL_WRITE_VALUE(BYTE, MONSTER_GIANT_SPAWN_DISABLE_PATCH_OFFSET_1, btPayload1);
		MEMUTIL_WRITE_VALUE(BYTE, MONSTER_GIANT_SPAWN_DISABLE_PATCH_OFFSET_2, btPayload2);
	}

	if (pstMonsterConfig->bEnableUniqueKillHook)
	{
		MEMUTIL_SETUP_HOOK(E_MEMUTUL_HOOK_TYPE::LONG_JUMP, (uintptr_t)UNIQUE_ENTERED_MSG_HOOK_ADDR, (uintptr_t)&MyOnUniqueEnteredMsg);
		MEMUTIL_SETUP_HOOK(E_MEMUTUL_HOOK_TYPE::LONG_JUMP, (uintptr_t)UNIQUE_KILLED_MSG_HOOK_ADDR, (uintptr_t)&MyOnUniqueKilledMsg);
	}

	//==============================================================================================================================

	//NPC
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)pfnOrigCGObjNPCNPC_SetAvailableInteractions, MyCGObjNPCNPC_SetAvailableInteractions);
	DetourTransactionCommit();

	MEMUTIL_WRITE_VALUE(BYTE, NPC_MAX_LEVEL_TO_TELEPORT_AT_DEATH_POS__OR_RECALL_POINT_OFFSET, pstNpcConfig->btMaxLevelForTeleportAtDeathPosOrRecallPoint);

	//==============================================================================================================================
	//Misc

	MEMUTIL_WRITE_VALUE(BYTE, MISC_MAX_LEVEL_FOR_RESSURECT_AT_SAME_POS_OFFSET, pstMiscConfig->btMaxLevelForRessurectAtSamePos);

	for (int i = 0; i < ARR_ELEM_COUNT(arrMaxRewardGoldPatchOffsets_QuestnEventCommon); i++)
		MEMUTIL_WRITE_VALUE(int, arrMaxRewardGoldPatchOffsets_QuestnEventCommon[i], pstMiscConfig->nMaxGoldReward);

	if (pstMiscConfig->bDisableAmmoConsumption)
		CItemCustoms::ApplyAmmoConsumptionDisablePatch();


	//==============================================================================================================================
	//Pet

	//Short relative jump, fix.
	//BYTE btPayload = 0xEB;
	//MEMUTIL_WRITE_VALUE(BYTE, GRAB_PET_PAGE_FIX_OFFSET, btPayload);

	//Jmx uses DWORD for inv size even tho it's actually byte iirc...
	DWORD dwGrabPetInvSize = (DWORD)pstPetConfig->btGrabPetInventorySize;
	MEMUTIL_WRITE_VALUE(DWORD, GRAB_PET_PER_PAGE_INVENTORY_SIZE_OFFSET, dwGrabPetInvSize);
	MEMUTIL_WRITE_VALUE(BYTE, GRAB_PET_TOTAL_INVENTORY_SIZE_OFFSET, pstPetConfig->btGrabPetMaxInventorySize);

	//Disable item by condition system.
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)pfnOrigCGObjPC_UseItem, MyCGObjPC_UseItem);
	DetourTransactionCommit();


	//25.01.2022 update, winter event config.
#ifndef CFG_USE_DB_CONFIG
#define SET_WINTER_EVENT_REWARD(base_instr_offset, str) \
		MEMUTIL_WRITE_VALUE(const char*, (base_instr_offset + 6), str);

	//TODO: Maybe, move this offsets to some better place.. but OK for now.
	int nCurWinterRewardStrIdx = 0;
	//TODO: Move offsets to array or smth..
	SET_WINTER_EVENT_REWARD(0x00876E57, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00876E97, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00876ED6, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00876F16, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00876F56, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00876F96, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00876FD6, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877016, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877056, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877096, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());

	SET_WINTER_EVENT_REWARD(0x008770D6, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877116, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877156, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877196, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x008771D6, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877216, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877256, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877296, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x008772D6, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877316, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());

	SET_WINTER_EVENT_REWARD(0x00877356, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877396, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x008773D6, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877416, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877456, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877496, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x008774D6, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877516, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877556, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877596, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());

	SET_WINTER_EVENT_REWARD(0x008775D6, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877616, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877656, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x00877699, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());
	SET_WINTER_EVENT_REWARD(0x008776DC, pstWinterEventConfig->rngStrEventRewards[nCurWinterRewardStrIdx++].c_str());

#endif
	//Drop configs
	SDropConfig* pstDropConfig = CConfigMgr::GetDropConfig();

	MEMUTIL_WRITE_VALUE(BYTE, DROP_ALCHEMY_TABLET_PROB_GROUP_COUNT_VALUE_OFFSET, pstDropConfig->btAlchemyTabletProbGroupCount);
	MEMUTIL_WRITE_VALUE(BYTE, DROP_ALCHEMY_MAGIC_STONE_PROB_GROUP_COUNT_VALUE_OFFSET, pstDropConfig->btAlchemyMagicStoneProbGroupCount);
	MEMUTIL_WRITE_VALUE(BYTE, DROP_ALCHEMY_ATTR_STONE_PROB_GROUP_COUNT_VALUE_OFFSET, pstDropConfig->btAlchemyAttrStoneProbGroupCount);

	MEMUTIL_WRITE_VALUE(BYTE, DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_1, DROP_PROB_GROUP_COUNT_MAX);
	MEMUTIL_WRITE_VALUE(BYTE, DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_2, DROP_PROB_GROUP_COUNT_MAX);
	MEMUTIL_WRITE_VALUE(BYTE, DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_3, DROP_PROB_GROUP_COUNT_MAX);
	MEMUTIL_WRITE_VALUE(BYTE, DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_4, DROP_PROB_GROUP_COUNT_MAX);
	MEMUTIL_WRITE_VALUE(BYTE, DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_5, DROP_PROB_GROUP_COUNT_MAX);
	MEMUTIL_WRITE_VALUE(BYTE, DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_6, DROP_PROB_GROUP_COUNT_MAX);
	MEMUTIL_WRITE_VALUE(BYTE, DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_7, DROP_PROB_GROUP_COUNT_MAX);
	MEMUTIL_WRITE_VALUE(BYTE, DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_8, DROP_PROB_GROUP_COUNT_MAX);
	MEMUTIL_WRITE_VALUE(BYTE, DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_9, DROP_PROB_GROUP_COUNT_MAX);
	MEMUTIL_WRITE_VALUE(BYTE, DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_10, DROP_PROB_GROUP_COUNT_MAX);
	MEMUTIL_WRITE_VALUE(BYTE, DROP_PROB_GROUP_COUNT_PATCH_SIZE_OFFSET_11, DROP_PROB_GROUP_COUNT_MAX);

	//31.05.2022 - disable item encode shit
	//MEMUTIL_WRITE_VALUE(BYTE, NON_ENCODED_ITEM_REQUEST_PATCH_OFFSET, MEMUTIL_ASM_OPCODE_SHORT_JUMP);

	//Guild max members per guild level
	MEMUTIL_WRITE_VALUE(int, 0x00ADE8DC, 5);
	MEMUTIL_WRITE_VALUE(int, 0x00ADE8E0, 10);
	MEMUTIL_WRITE_VALUE(int, 0x00ADE8E4, 16);
	MEMUTIL_WRITE_VALUE(int, 0x00ADE8E8, 20);
	MEMUTIL_WRITE_VALUE(int, 0x00ADE8EC, 24);

	return true;
}
