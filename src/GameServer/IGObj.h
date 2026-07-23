#pragma once
#include "pch.h"
#include "Param.h"
#include "../SilkCommonLib/MemoryUtility.h"
#include "../SilkCommonLib/RemodelUtility.h"

struct SPartyInfo;
class CRefObj;
class CInstance;
struct SMagParamAddInfo;
class CMsgStreamBuffer;
class CGuild;
class CGStorage;
class CSkillManager;
class CRTNavCellQuad;

#define __CGOBJ_AGGRO_LIST_MAP                       std::map<DWORD, SAggroMapSecondPairItem>
#define __CGOBJ_AGGRO_LIST_MAP_IT                    __CGOBJ_AGGRO_LIST_MAP::iterator
#define __CGOBJ_AGGRO_LIST_MAP_SECOND_ELEM_PAIR      std::pair<DWORD, SAggroMapSecondPairItem>

#pragma pack(push, 4)
typedef struct SAggroMapSecondPairItem
{
	DWORD dwPlayerGID;
	DWORD dwDamage;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct SWorldID
{
	union
	{
		struct
		{
			WORD wLayerID;
			WORD wWorldID;
		};
		DWORD dwWorldID;
	};

	SWorldID(WORD wLayerID, WORD wWorldID)
	{
		this->wLayerID = wLayerID;
		this->wWorldID = wWorldID;
	}

	SWorldID(DWORD dwWorldID)
	{
		this->dwWorldID = dwWorldID;
	}

	SWorldID() : wLayerID(0), wWorldID(0)
	{

	}
};
#pragma pack(pop)

//STeleportPos is same except padding 4
#pragma pack(push, 1)
struct SPosInfo
{
public:
	WORD wRegionID;
	float fltX;
	float fltY;
	float fltZ;

	SPosInfo(WORD wRegionID, float fltX, float fltY, float fltZ)
	{
		this->wRegionID = wRegionID;
		this->fltX = fltX;
		this->fltY = fltY;
		this->fltZ = fltZ;
	}

	SPosInfo() : wRegionID(0), fltX(0.0f), fltY(0.0f), fltZ(0.0f)
	{

	}
};
#pragma pack(pop)

#pragma pack(push, 1)
struct STeleportPos
{
public:
	WORD wRegionID;
	WORD wUnk1;
	float fltX;
	float fltY;
	float fltZ;

	STeleportPos(WORD wRegionID, float fltX, float fltY, float fltZ)
	{
		
		this->wRegionID = wRegionID;
		//Not sure about this one, but its 6DDD for instance world (dimension hole for example).
		this->wUnk1 = 0x0000;
		this->fltX = fltX;
		this->fltY = fltY;
		this->fltZ = fltZ;
	}

	STeleportPos(SPosInfo posInfo)
	{
		this->wRegionID = posInfo.wRegionID;
		this->wUnk1 = 0x0000;
		this->fltX = posInfo.fltX;
		this->fltY = posInfo.fltY;
		this->fltZ = posInfo.fltZ;
	}

	STeleportPos() : wRegionID(0), wUnk1(0), fltX(0.0f), fltY(0.0f), fltZ(0.0f)
	{

	}
};
#pragma pack(pop)

enum LIFESTATE : UINT8
{
	LIFESTATE_EMBRYO = 0,
	LIFESTATE_ALIVE = 1,
	LIFESTATE_DEAD = 2,
	LIFESTATE_GONE = 3,
};

enum MOTIONSTATE : UINT8
{
	MOTIONSTATE_STAND = 0,
	MOTIONSTATE_SKILL = 1,
	MOTIONSTATE_WALK = 2,
	MOTIONSTATE_RUN = 3,
	MOTIONSTATE_SIT = 4,
	MOTIONSTATE_JUMP = 5,
	MOTIONSTATE_SWIM = 6,
	MOTIONSTATE_RIDE = 7,
	MOTIONSTATE_KNOCKDOWN = 8,
	MOTIONSTATE_STUN = 9,
	MOTIONSTATE_FROZEN = 10,
	MOTIONSTATE_HIT = 11,
	MOTIONSTATE_REQ_HELP = 12,
	MOTIONSTATE_PAO = 13,
	MOTIONSTATE_COUNTERATTACK = 14,
	MOTIONSTATE_SKILL_ACTIONOFF = 15,
	MOTIONSTATE_SKILL_KNOCKBACK = 16,
	MOTIONSTATE_PROTECTIONWALL = 17,
	MOTIONSTATE_CHANGEMOTION = 18,
	MOTIONSTATE_SLEEP = 19,
	MOTIONSTATE_STONE = 20,
};

enum BODYMODE : UINT8
{
	BODYMODE_NORMAL = 0,
	BODYMODE_HWAN = 1,
	BODYMODE_UNTOUCHABLE = 2,
	BODYMODE_GM_INVINCIBLE = 3,
	BODYMODE_GM_INVISIBLE = 4,
	BODYMODE_BERZERKER = 5,
	BODYMODE_STEALTH = 6,
	BODYMODE_SKILL_INVISIBLE = 7,
};

enum JOBSTATE : UINT8
{
	JOBSTATE_NONE = 0,
	JOBSTATE_TRADER = 1,
	JOBSTATE_THIEF = 2,
	JOBSTATE_HUNTER = 3,
	JOBSTATE_NO_JOB = 4
};

enum TELEPORTSTATE : UINT8
{
	TELEPORTSTATE_NONE = 0,
};

enum MONSTERCLASS : UINT8
{
	MONSTERCLASS_NONE = 0,
};


struct E_STORAGE_TYPE
{
	enum Enum : BYTE
	{
		PC_STORAGE = 0,
		NPC_INVENTORY = 1,
		COS_INVENTORY = 2,
		CHEST = 3,
		GUILD_CHEST = 4,
		AVATAR_INVENTORY = 5,
		MAGIC_CUBE_STORAGE = 6
	};
};

#pragma pack(push, 1)
struct E_CHAT_TYPE
{
	enum Enum : BYTE
	{
		LOCAL_ALL = 1,
		PRIVATE = 2,
		LOCAL_GM = 3,
		PARTY = 4,
		GUILD = 5,
		GLOBAL = 6,
		NOTICE = 7,
		STALL = 9,
		UNION = 11,
		NPC = 13,
		ACADEMY = 16
	};
};
#pragma pack(pop)

//.rdata:00AE78F4
class IGObj
{
public:
	REMODEL_DECLARE_VIRTUAL_NOIMPL_DCTOR(IGObj);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(DWORD, GetRefObjID() const, 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(DWORD, GetJID() const, 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(DWORD, GetGameID() const, 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(WORD, GetTypeID() const, 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(SWorldID&, GetWorldID(SWorldID& dwResult) const, dwResult);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsChar() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsPC() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsNPC() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsNPCNPC() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsMonster() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsCOS() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsCart() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsVehicle() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsPet() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsMercenary() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsAttackableCOS() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsStruct() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsItem() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsExpendables() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsContainerItem() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsContainerSummon() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsSpecialty() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsPotion() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsScroll() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsBullet() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsArrow() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsBolt() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsHPPotion() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsMPPotion() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsElixir() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsGold() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsTownPortal() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsEquip() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsWeapon() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsShield() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsAccessory() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsTeleportGate() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsRobe() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsArmor() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsBow() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsCrossBow() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsSummonScroll() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsReinforceRecipe() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsReinforceProbUP() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsFreeBattleEquip() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsQuest_n_EventItem() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsCashItem() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, Unknown1() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, CanTrade() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, CanSell() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, CanBorrow() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, CanDrop() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, CanPick() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, CanRepair() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, CanRevive() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, CanUse() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, CanThrow() const, FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(LPCSTR, GetCodeName() const, NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(LPCSTR, GetCharName() const, NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(LPCSTR, GetNickName() const, NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(SPosInfo*, GetPosInfo(SPosInfo&) const, NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(LIFESTATE, GetLifeState() const, LIFESTATE_EMBRYO);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(MOTIONSTATE, GetMotionState() const, MOTIONSTATE_STAND);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BODYMODE, GetBodyMode() const, BODYMODE_NORMAL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(double, GetParam(GOBJ_PARAM wParamID) const, 0.0f); //max 61 dunno why coz there are assignments with 140 etc
	REMODEL_DECLARE_VIRTUAL_NOIMPL(DWORD, GetHealth() const, 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(DWORD, GetMana() const, 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(DWORD, GetMaxHealth() const, 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(DWORD, GetMaxMana() const, 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsTargeting() const, 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(JOBSTATE, GetJobState() const, JOBSTATE_NONE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(TELEPORTSTATE, GetTeleportState() const, TELEPORTSTATE_NONE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BYTE, GetLevel() const, 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BYTE, GetMaxLevel() const, 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(MONSTERCLASS, GetMonsterClass() const, MONSTERCLASS_NONE);
	//.rdata:00AEDEDC                 dd offset ?GetPartyInfo@OK_CGObj@@UAE@XZ ; OK_CGObj::GetPartyInfo(void)
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, GetPartyInfo(SPartyInfo*) const, NULL);

	//Not valid args (from static analysis, TODO !)
	//The args may be invalid, also the return types. Most of fns below need some advanced research on runtime.
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, AttachCustomTeleportCapability(int a1), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, RegisterEventHandler(int a1, int a2, int a3), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, UnregisterEventHandler(void* pEvent), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, RaiseEvent(int a1, int a2, int a3, int a4), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, RaiseEvent(int a1, int a2, int a3), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, SetEventResult(void* pResult), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, RaiseEventSingle(int a1, int a2, int a3), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, ShowMenu(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, TerminateMenu(), REMODEL_VOID_RET_PLACEHOLDER); //ok
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, GetMenuContext(), NULL); //0x2018
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, __cdecl OutputChatMsg(), REMODEL_VOID_RET_PLACEHOLDER); //unused?
	REMODEL_DECLARE_VIRTUAL_NOIMPL(std::string, SetCharName(const char* szCharName), std::string()); //CGObjNPC only?
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, AddAvailableInteraction(int nInteractionID), REMODEL_VOID_RET_PLACEHOLDER); //OK
	REMODEL_DECLARE_VIRTUAL_NOIMPL(int, CompareGold(int a2), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, OffsetGold(long long lAmount, BYTE btReason, bool bSendUpdateMsg, bool bShowDeliveryMsg), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, OffsetExpPoint(DWORD dwExpSourceObjUniqueID, long long qwLevelExp, long long qwSkillExp, DWORD& dwUnk), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, OffsetSkillPoint(int nAmount, DWORD dwUnknown1), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(std::string*, GetGuildName(std::string& result), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(int, GetPCGuildMemberAverageLevel(), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(int, GetPCGuildMemberHighestLevel(), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, GetQuestData(int nQuestID), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, PrepareQuestData(int a1, int a2, int a3), NULL); //0x1D98 ??
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, PrepareClosedQuestData(int a1), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, SaveClearQuestNow(int nID), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BYTE, GetQuestStatus(int nID), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BYTE, GetQuestStatusByName(const char* szQuestName), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, UpdateQuestStatus(int nQuestID, int a2, int a3, int a4), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, SaveQuestNow(int nQuestID), REMODEL_VOID_RET_PLACEHOLDER); //__fastcall on CGObjPC, CHECKME !!!
	REMODEL_DECLARE_VIRTUAL_NOIMPL(WORD, GetQuestAchievementCount(int nID), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, GetQuestEndDate(int a1, int a2), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(WORD, GetQuestAchievementCountByName(const char* szQuestName), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, AddQuestAchievementCount(int nID), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, SetQuestAchievementCount(int nID, int nCount), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BYTE, GetRecvQuestCount(), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BYTE, UpdateQuestContentsString(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, UpdateQuestStartDataAll(int nID), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, UpdateQuestTimeLimit(int a1, int a2, int a3, int a4), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, UpdateQuestNpcID(int nID, int nNpcID), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, SendQuestEventMessage(int a1, int a2, int a3), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, SendQuestNpcChat(int a1, int a2), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, SendQuestStartTimeBar(int a1, int a2), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, SendQuestCatchMobResult(int a1, int a2), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsCatchMob(int a1), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, DeleteMobForCatchQuest(int a1, int a2), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(int, SpawnCatchCOSForCatchQuest(int a1, int a2), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, SearchHaveCatchMob(int a1), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, DeleteCatchCOS(int a1), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BYTE, SetLifeState(LIFESTATE eNewState, int a2, float a3), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, SetChangeObjActiveState(), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, SetInsDungeonInfo(int a1, int a2), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, GetInsDungeonInfo(int a1), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, SetEventResultInfo(int a1, int a2, int a3), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, GetEventResultInfo(int a1, int a2), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, Zoe(int a1, int a2, int a3, int a4), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, GetVolatileQuestData(int nID), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, GetVolatileEventData(int nID), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, RegisterSpot_Object(int a1, int a2, int a3, int a4, int a5), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, RegisterSpot_Position(int a1, int a2, int a3, int a4, int a5, int a6, int a7), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, UnregisterSpot(int a1), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, UnregisterSpotByQuest(int a1), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, InquireSameItem(int a1, int a2, int a3, int a4, int a5), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(int, FindEmptySlotNum(int nStorageType, WORD& wResCode), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(LPVOID, AddItem_EXT(
		DWORD dwStorageType, LPCSTR lpszCodename, int nItemCount,
		DWORD& dwResultCode, BYTE /* 0 */, BOOL bVarianceRand,
		DWORD /* 0, maybe slot */, BYTE btPlusValue, std::list<SMagParamAddInfo>& lstMagParams /* 0 */, DWORD /* 1 */, DWORD /* 0 */, DWORD /* 0 */
	), NULL
	);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, DelItem_EXT(int a1, int nSlotIndex, int a3, int& a4, int a5, int a6), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, MutateItemAt(int nInvSlotIdx, const char* szNewCodeName), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, CompareMyAndGuildMaster(), FALSE); //Check if player is guild master
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, QB_ForceBlockOperation(int nOpID), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, QB_ReleaseBlockedJob(int nOpID), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, QB_IsBlocked(int nOpID), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BYTE, GetCurArmorType(int a1), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BYTE, GetGender(), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, __stdcall AddDisplayEffect(char* format, ...), REMODEL_VOID_RET_PLACEHOLDER); //NOTE: Not sure about this one..
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, ForceDropItem(const char* szCodeName, int nCount, int nGameID, void* a4_unk, int nDespawnTimeType, BOOL bQuestItemRelated, int nDespawnTimeVal2, int a9_db_table_related), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, GetWorldLayerData(int a1), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, SetWorldLayerData(int a1, int a2), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, GetInstanceWorldUsers(), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, SaveCurPosAsLastTelPosition(), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(int, GetEquipedWeaponType(int a1, int a2), 0); //__fastcall (from CGObjPC ??)
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, RefreshEventGuideData(), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, SetAvailableInteractionPerGObj(int a1), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, BackupData(int a1, int a2), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(CMsgStreamBuffer*, AllocMsgForPeer(WORD wMsgID), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, SendMsgToPeer(CMsgStreamBuffer* pMsg), REMODEL_VOID_RET_PLACEHOLDER);

	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, SetTalkMenuTitle(int a1), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, RegisterTalkMenuItem(int a1, int a2, int a3), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsFirstTalkMenuEnable(), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, ShowFirstTalkMenu(), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, EnableTalkMenuItem(int a1, int a2), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, ResetQuestBlock(), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, RegisterNPCInteractionBlock(int a1, int a2), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, UnregisterNPCInteractionBlock(int a1, int a2), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsInteractionAble(int a1), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, ChattingByProxy(std::string& strMsg), REMODEL_VOID_RET_PLACEHOLDER); //CGObjNPC
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, ChattingByProxyArg(std::string& str1, std::string& str2), REMODEL_VOID_RET_PLACEHOLDER); //CGObjNPC
	REMODEL_DECLARE_VIRTUAL_NOIMPL(double, SetCharacterState(BYTE btUpdateType, int nNewState), 0.0); //CHECKME (double)
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, EnterWorld(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11, int a12, int a13, int a14, int a15), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(WORD, ExpandInventory(BYTE btExpandBy), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(WORD, ExpandInventory(int a1, int a2), 0);

	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsUsingBonusTimeOfGoldTimeItem(), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsPremiumItemPlayState(), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsQuestByCompositeItem(int a1), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, UseQuestByCompositeItem(int a1), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(int, GetRemainCountOfQuestByCompositeItem(int a1), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(int, GetMaxCountOfQuestByCompositeItem(int a1), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, GetEventHandlers(), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, GetWorldLayerEventHandlers3(), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, LeaveWorldReq(), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, REH_OnTrapped(int a1, int a2, int a3), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(IGObj*, GetCurSelectedObj(), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IHaveTradeItem(), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IHaveCart(), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, GetWorldLayerEventHandlers3_Second(), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IHaveMercenary(), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, BanToDefaultWorld(), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, ActivateAI(int a1), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BYTE, GetMonsterType(), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsPartySupportMonster(), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(WORD, ConsumeHpMp(int nHp, int nMana, WORD wReason), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsChinsTombMonster(), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, EnterScriptMode(int a1, int a2), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, UpdateHwanLevel(int nLevel), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, SetBodyMode(BODYMODE eBodyMode, BYTE, float, BYTE), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(int, CountEmptyInventory(int a1, int a2, int a3, int a4), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, EngageBuffSkill(const char* szSkillName, int a2), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, PostTempleReputationSetReq(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, PostTempleReputationCheckReq(int a1, int a2, int a3, int a4, int a5, int a6, int a7), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void, NotifyClientAPIconStatus(), REMODEL_VOID_RET_PLACEHOLDER);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsActiveBuff(const char* szName), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(int, GetRemainSkillPoint(), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, ShowRewardWindow(int a1, int a2, int a3, int a4), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsAccomplishedCollectionBook_Theme(int a1), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsAccomplishedCollectionBook_Theme(const char* szName), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsRegisteredColleciton_Item(int a1), FALSE);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BOOL, IsRegisteredColleciton_Item(const char* szName), FALSE);


	IGObj* GetOwner() const;
	CInstance* GetInstance() const;
	CRefObj* GetRefObj() const;
	CGStorage* GetStorage(E_STORAGE_TYPE::Enum eStorageType) const;
	BYTE GetBattleState() const;


	CRTNavCellQuad* GetNavCellQuad()
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x7C, CRTNavCellQuad*);
	}

	void* GetGameWorldContext()
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x80, void*);
	}

	int CGObjMobile_Move(SPosInfo pos)
	{
		CRTNavCellQuad* pNavCell = this->GetNavCellQuad();
		void* pGameWorldContext = this->GetGameWorldContext();
		typedef int(__thiscall* FN_MOVE_TO)(IGObj*, CRTNavCellQuad*, void*, SPosInfo pos, int);
		FN_MOVE_TO pfnMove = REMODEL_GET_VIRTUAL_FN(this, FN_MOVE_TO, 0x39C);
		LOG_WRITE(LOG_WARNING, "Move = 0x%x", pfnMove);
		return pfnMove(this, pNavCell, pGameWorldContext, pos, 0);
	}

	void CancelBuff(int nRefSkillID);
	void SetParam(WORD wParamID, int nType1, int nType2, float fValue);
	CSkillManager* GetSkillManager();



};