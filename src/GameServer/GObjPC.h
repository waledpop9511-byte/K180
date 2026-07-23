#pragma once
#include "pch.h"
#include "IGObj.h"
#include "GObjChar.h"
#include "RefObjPC.h"
#include "Skill.h"
#include "RefDataDef.h"

class CInstancePC;
class CMsgStreamBuffer;
class CGuild;
class CGObjPC_COSManager;
class CGStorage;
class CParty;
class CTrainingCamp;
class CFleaMarket;

struct E_VITAL_STATE_UPDATE_MASK
{
public:
	enum Enum : DWORD
	{
		PK_PENALTY = 1024,
	};
};

enum INTERACTMODE : BYTE
{
	INTERACTMODE_NONE = 0,
	INTERACTMODE_HANDSHAKING = 1,
	INTERACTMODE_P2P = 2,
	INTERACTMODE_MARKET_OWNER = 3,
	INTERACTMODE_P2N_TALK = 4,
	INTERACTMODE_P2N_DEAL = 5,
	INTERACTMODE_P2N_OPENMKT_DEAL = 6,
};

enum GROUPMODE : BYTE
{
	GROUPMODE_SOLO = 0,
	GROUPMODE_PARTY_SETUP = 1,
	GROUPMODE_PARTY = 2,
	GROUPMODE_SOLOPARTY_SETUP = 3,
	GROUPMODE_SOLOPARTY = 4,
};

enum BATTLESTATE : BYTE
{
	BATTLESTATE_IN_PEACE = 0,
	BATTLESTATE_IN_BATTLE = 1,
};


#pragma pack(push, 1)
struct SObjectStateFlags
{
	//Dunno exact count atm fck it
	BYTE first;
	BYTE second;
	BYTE third;
	BYTE fourth;
	BYTE btMsgBlockState;
};
#pragma pack(pop)


#pragma pack(push, 1)
struct SMagParamAddInfo
{
	std::string strName;
	int nParamValue; //forced value, only used when bUseValue = TRUE
	BOOL bUseValue; //FALSE to randomize
};
#pragma pack(pop)


class CGItem;
class CFleaMarket;

#pragma pack(push, 1)
class CGObjPC : public CGObjChar
{
private:
	char m_pad[0x2308];



	typedef LPVOID(__thiscall* FN_ADD_ITEM_EXT)(
		CGObjPC*, DWORD dwStorageType, LPCSTR lpszCodename, int nItemCount,
		DWORD& dwResultCode, BYTE /* 0, unused? */, BOOL bVarianceRand,
		DWORD /* if set, return gets called earlier */, BYTE btPlusValue, std::list<SMagParamAddInfo>& lstMagParams /* 0 */, DWORD /* 1, maybe stack related */, DWORD /* 0, another plus (+) value.. wtf ? */, DWORD /* 0, pStorage */);

	typedef void(__thiscall* FN_UPDATE_VITAL_STATE)(
		const CGObjPC*, LPVOID pAttacker,
		int nDecreaseBy, int unkZero_1, DWORD dwUpdateReason, int unkZero_2);

	typedef void(__thiscall* FN_OFFSET_GOLD)(CGObjPC*, UINT64 lAmount, BYTE btReason, bool bSendUpdateMsg, bool bShowDeliveryMsg);

	//unk1 seem to always be 0x0000, unk2 = 0x00000002
	typedef bool(__thiscall* FN_TELEPORT_TO)(CGObjPC*, SWorldID& stWorldID, STeleportPos stTeleportPos, int unk1);
	typedef void(__thiscall* FN_OFFSET_SKILL_POINT)(CGObjPC*, int nAmount, DWORD dwUnknown1);
	typedef BOOL(__thiscall* FN_ENTER_PVP)(CGObjPC*, BYTE btState);

	//unique id - maybe used for animation (flying exp bubbles)
	typedef void(__thiscall* FN_OFFSET_EXP_POINT)(CGObjPC*, DWORD dwExpSourceObjUniqueID, long long qwLevelExp, long long qwSkillExp, DWORD& dwUnk);

	//004E0830
	typedef CMsgStreamBuffer* (__thiscall* FN_ALLOC_MSG_FOR_PEER)(CGObjPC*, WORD wMsgID);

	//004E0860
	typedef DWORD(__thiscall* FN_SEND_MSG_TO_PEER)(CGObjPC*, CMsgStreamBuffer* pMsg);

	typedef IGObj* (__thiscall* FN_GETITEMATSTORAGESLOT)(CGObjPC* pPC, int nSlotIndex);

	//TODO: Move to IGObj.
	typedef std::string* (__thiscall* FN_GET_GUILD_NAME)(CGObjPC* pPC, std::string& res);

	typedef int(__thiscall* FN_COUNT_EMPTY_INVENTORY)(CGObjPC* pPC, int nStorageType, WORD& pwResCode, int nStartSlotIdx, int nEndSlotIdx);

	typedef BOOL(__thiscall* FN_MUTATE_ITEM_AT)(CGObjPC*, int nSlotIndex, const char* szNewCodeName);

	typedef BOOL(__thiscall* FN_GET_PARTY_INFO)(CGObjPC*, SPartyInfo& pstRes);

	static FN_ADD_ITEM_EXT s_pfnAddItem_EXT;
	static FN_UPDATE_VITAL_STATE s_pfnUpdateVitalState;
	static FN_OFFSET_GOLD s_pfnOffsetGold;
	static FN_TELEPORT_TO s_pfnTeleportTo;
	static FN_OFFSET_SKILL_POINT s_pfnOffsetSkillPoint;
	static FN_OFFSET_EXP_POINT s_pfnOffsetExpPoint;
	static FN_ENTER_PVP s_pfnEnterPvp;
	static FN_ALLOC_MSG_FOR_PEER s_pfnAllocMsgForPeer;
	static FN_SEND_MSG_TO_PEER s_pfnSendMsgToPeer;
	static FN_MUTATE_ITEM_AT s_pfnMutateItemAt;
	static FN_GETITEMATSTORAGESLOT s_pfnGetItemAtStorageSlot;
	static FN_GET_GUILD_NAME s_pfnGetGuildName;
	static FN_COUNT_EMPTY_INVENTORY s_pfnCountEmptyInventory;
	static FN_GET_PARTY_INFO s_pfnGetPartyInfo;

	//25.01.2022 - custom hooked fns
	static void __fastcall MyOffsetExpPoint(CGObjPC* pPC, void* /* dummy edx*/, DWORD dwExpSourceObjUniqueID, long long qwLevelExp, long long qwSkillExp, DWORD& dwUnk);
	static void __fastcall MyOffsetGold(CGObjPC* pPC, void* /* dummy edx */, long long llAmount, BYTE btReason, bool bSendUpdateMsg, bool bShowDeliveryMsg);
	static void __fastcall MyOffsetSkillPoint(CGObjPC* pPC, void* /* dummy edx*/, int nSpToAdd, BYTE btUnk);
	//26.09.2022
	static bool __fastcall MyTeleportTo(CGObjPC* pPC, void* /* dummy edx */, SWorldID& stWorldID, STeleportPos stTeleportPos, int unk1);
	static int __fastcall MySendMsgToPeer(CGObjPC* pPC, void* /* dummy edx */, CMsgStreamBuffer* pMsg);

public:
	static void SetupFunctionPointers();

	//Begin customs & funcs not yet propertly organized in VFT
	CInstancePC* GetInstance() const;
	RefObjPC* GetRefObj() const;
	BOOL CanSendMessage();

	WORD GetCurFreeStatPoints();
	void SetCurFreeStatPoints(WORD wAmount);
	void AddStrInt(WORD wStr, WORD wInt);
	int GetDBID() const;

	void DealDamage(int nReasonMask, int nAmount);
	DWORD AddItem(DWORD dwStorageType, LPCSTR lpszCodename, int nCount, BYTE btPlusValue, bool bVarianceRand, std::list<SMagParamAddInfo>& lstMagParams);
	CGItem* AddItemWithObjResult(DWORD& dwResCode, E_STORAGE_TYPE::Enum eStorageType, const std::string& strCodename, int nCount, BYTE btPlusValue, bool bRandomizeVariance, std::list<SMagParamAddInfo>& lstMagParams);
	void AddGold(int nAmount, bool bShowDeliveryMsg);
	void TeleportTo(SWorldID& stWorldID, STeleportPos stPosInfo);
	void AddSkillPoints(int nAmount);
	void AddExpPoints(DWORD64 qwLevelExp, DWORD64 qwSpExp);
	void SetPvpState(BYTE btState);
	void TeleportToOwnPos();
	void UpdateHwanLevel(BYTE btNewLevel);
	//btUnk1 usually 0
	void UpdateZerkLevel(int nAmount, BYTE btUnk1);
	void UpdateSilk(int nSilk, int nSilkGift, int nSilkPoint, bool bSendPacket);


	CMsgStreamBuffer* AllocMsgForPeer(WORD wMsgID);
	void SendMsgToPeer(CMsgStreamBuffer* pMsg);
	BOOL MutateItemAt(int nSlotIndex, const char* szNewCodeName);
	void TeleportToTown();
	void Ressurect(float fRecoverHpMult, float fRecoverMpMult);
	void UpdateHpMp(int nHp, int nMp);

	IGObj* GetItemAtStorageSlot(int nSlotIndex);
	IGObj* GetItemAtAvatarSlot(int nSlotIndex);

	void SetExpGainRatio(float fltRatio);
	float GetExpGainRatio();


	CGuild* GetGuild() const;
	CTrainingCamp* GetTrainingCamp() const;

	int CountEmptyInventory(int nStartSlotIdx, int nEndSlotIdx);
	BYTE GetRace();
	IGObj* GetSelectedObject();
	BYTE GetPvpMode() const;

	CGObjPC_COSManager& GetCosManager() const;

	void BroadcastMsgToNearbyPlayers(CMsgStreamBuffer* pMsg);

	CAbnormalStatusStorage& GetAbnormalStatuses() const;
	//idx is basically mask see Skill.h def
	void RemoveAbnormalStatus(BYTE btIndex);

	BOOL GetPartyInfo(SPartyInfo& pstResult);


	CParty* GetParty() const;

	void ForceDisconnect();

	__SLevelData* GetLevelData() const;
	CFleaMarket* GetFleaMarket() const;
	void SetFleaMarket(CFleaMarket* pMarket);

	WORD GetStrength() const;
	WORD GetIntellect() const;

	CFleaMarket* GetFleaMarket();
	long long GetRemainGold() const;

};

#pragma pack(pop)