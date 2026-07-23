#include "pch.h"
#include "Library.h"
#include "ObjMgr.h"
#include "DbMgr.h"
#include "ConfigMgr.h"
#include "StaticPatches.h"
#include "DbTriggerActions.h"
#include "DebugHelper.h"
#include "DamageMeter.h"
#include "Game.h"
#include "MainProcess.h"
#include "MsgStreamBuffer.h"
#include "RegionRestrictionMgr.h"
#include "KillCounter.h"
#include "UniqueTarget.h"
#include "InDev.h"
#include "ItemCustoms.h"
#include "Region.h"
#include "MobCustoms.h"
#include "RegionAttackRestrictionsMgr.h"
#include "GStorage.h"
#include "SkillCustoms.h"
#include "InstanceDataManager.h"
#include "MiscCustoms.h"
#include "LogCustoms.h"
#include "CustomScrollManager.h"
#include "NewNet.h"
#include "ShardNetManager.h"
#include "CustomTimedJobManager.h"
#include "AutoCharActionManager.h"
#include "NpcCustoms.h"
#include "MovementCustoms.h"
#include "OverlapJobMgr.h"
#include "ParamCustoms.h"
#include "AutoRegionActionManager.h"
#include "GObjMisc.h"
#include "AutoPotManager.h"
#include "TJ_PenaltyKeeper.h"
#include "GObjPC.h"
#include "NetHelper.h"
#include "PartyManager.h"
#include "Enchant_Reinforce.h"
#include "RegionManagerBody.h"
#include "GameWorld.h"
#include "GameWorldManager.h"
#include "PaymentDeviceCustoms.h"
#include "GameWorldCustoms.h"
#include "MySkillMgr.h"
#include "EventCustoms.h"
#include "MobCustoms.h"
#include "TrijobCustoms.h"
#include "MobManager.h"
#include "AiMgr.h"
#include "InDevelopment.h"
#include "StallNetworkMgr.h"
#include "QuestMgr.h"
#include "NinjaMgr.h"
#include "MyJobMgr.h"
#include "MyDropMgr.h"
#include <math.h>
#include "MyParamMgr.h"
#include "MyPetMgr.h"
#include "NetCmdMgr.h"

#include "OldTrijobMgr.h"
#include "MobMgr.h"
#include "ConsignmentCaravanMgr.h"


//==========================================================================================
//TODO: Ensure size fixture from alloc.
#pragma pack(push, 1)
struct sDamageReturnData
{
	void* ptr;
	DWORD dwFirst;
	DWORD dwSecond;
	DWORD dwThird;
	DWORD dwSkillUserGID;
};
#pragma pack(pop)


//sDamageReturnData (0x0059B137 -> EBX)
//inj point 0x0059B146
//size 6
const DWORD cdwDistributeDamageHookAddr = 0x0059B146;
const DWORD cdwDistributeDamageHookJumpback = 0x0059B14C;
CGObjPC* pDamageDistribSkillOwnerPC = NULL;

#pragma pack(push, 1)
struct SObjStateStore
{
	char values[0x15];
};
#pragma pack(pop)

//You can add more checks depending on this two object stats here.
//TODO: Check PVP modes, do not re-assign if not in pvp or smth..
void __stdcall MyDamageDistributePerformEx(sDamageReturnData* pstDmgRetData, IGObj* pVictim)
{
	pDamageDistribSkillOwnerPC = NULL;

	if (pstDmgRetData == NULL)
	{
		LOG_WRITE(LOG_NORMAL, "%s - pstDmgRetData == NULL!", __FUNCTION__);
		pDamageDistribSkillOwnerPC = NULL;
		return;
	}

	if (pVictim == NULL)
	{
		LOG_WRITE(LOG_NORMAL, "%s - pVictim == NULL", __FUNCTION__);
		return;
	}

	LOG_WRITE(LOG_NORMAL, "%s - Damage issuer gid = %d", __FUNCTION__, pstDmgRetData->dwSkillUserGID);
	IGObj* pDamageDealer = CGame::GetObjByGameID(pstDmgRetData->dwSkillUserGID);


	if (pDamageDealer == NULL)
	{
		LOG_WRITE(LOG_NORMAL, "%s pDamageDealer == NULL!", __FUNCTION__);
		pDamageDistribSkillOwnerPC = NULL;
		return;
	}

	LOG_WRITE(LOG_NORMAL, "%s - attacker = %s, victim = %s", __FUNCTION__, pDamageDealer->GetCharName(), pVictim->GetCharName());

	
	if (pDamageDealer->IsPC() && pVictim->IsPC())
	{
		bool bIsDamageDealerInBa = CRefDataManager::IsInBattleArenaRegion((CGObjPC*)pDamageDealer);
		bool bIsVictimInBa = CRefDataManager::IsInBattleArenaRegion((CGObjPC*)pVictim);

		//We don't want to replace original logic outside BA regions.
		if (!bIsDamageDealerInBa || !bIsVictimInBa)
			return;

		//IsConflictingPvpMode
		DWORD dwCallAddr = 0x004EB320;

		int res = 0;

		__asm push 1;
		__asm mov edi, pDamageDealer;
		__asm mov esi, pVictim;
		__asm call dwCallAddr;

		__asm mov res, eax;
		
		if (res)
		{
			LOG_WRITE(LOG_NORMAL, "%s - the players are in conflict its all fine..!", __FUNCTION__);
			return;
		}


		pDamageDistribSkillOwnerPC = (CGObjPC*)pDamageDealer;
		LOG_WRITE(LOG_NORMAL, "%s damage dealer ptr assigned", __FUNCTION__);
	}
}

__declspec(naked) void IL_MyDistributeDamage()
{
	__asm pushad;
	__asm pushfd;

	//calculate pDamageDistribSkillOwnerPC
	__asm push ecx; //-> class ptr, should be the same - ecx, pVictim
	__asm push ebx; //-> esi, pstDamageReturnData
	__asm call MyDamageDistributePerformEx;

	__asm popfd;
	__asm popad;

	__asm push esi; //->push edi
	__asm push esi; //->push edi
	//Inject pAttacker
	__asm push pDamageDistribSkillOwnerPC;
	__asm call edx;

	__asm jmp cdwDistributeDamageHookJumpback;
}

//==========================================================================================

const DWORD cdwDistributeDamageSecondHookAddr = 0x0059B0FB;
const DWORD cdwDistirbuteDamageSecondHookJumpback = 0x0059B100;

//This one happens on 'death'.
__declspec(naked) void IL_MyDistributeDamageSecond()
{
	__asm pushad;
	__asm pushfd;

	//calculate pDamageDistribSkillOwnerPC
	__asm push edi; //pVictim
	__asm push ebx; //-> esi most likely, sDamageReturnData
	__asm call MyDamageDistributePerformEx;

	__asm popfd;
	__asm popad;

	//override res
	__asm mov esi, pDamageDistribSkillOwnerPC; //->edi

	//orig, csro OK
	__asm mov eax, dword ptr ss : [eax] ;
	__asm mov edi, dword ptr ss : [ebp] ;

	__asm jmp cdwDistirbuteDamageSecondHookJumpback;
}

typedef int(__stdcall* FN_GAMEWORLDCONTEXTCONTROLLER_FN_10)(IGObj* pVictim, IGObj* pAttacker, int nDamage, int nDamage2, int reasonMask, int a6);
FN_GAMEWORLDCONTEXTCONTROLLER_FN_10 pfnDefaultWorldContextController_Fn10 = reinterpret_cast<FN_GAMEWORLDCONTEXTCONTROLLER_FN_10>(0x00605140);
FN_GAMEWORLDCONTEXTCONTROLLER_FN_10 pfnSiegeWorldContextController_Fn10 = reinterpret_cast<FN_GAMEWORLDCONTEXTCONTROLLER_FN_10>(0x006055C0);

class CGame;
//CGame Ref
#define g_pCGame (*(CGame**)0x00D6A8E8)

float GetDistance(float x1, float y1, float x2, float y2)
{
	return sqrt(pow((x2 - x1), 2) + pow((y2 - y1), 2)) / 10.0f;
}
DWORD WINAPI MyTestGObjWorker(LPVOID lpParam)
{
	LOG_WRITE(LOG_NORMAL, "%s thread entry point", __FUNCTION__);

	while (true)
	{
		Sleep(10000);

		CObjMgr::GetMobListACS()->Enter();

		__OBJ_MGR_MOB_LST lstTigerGirls = CObjMgr::GetMobsByCodeName("MOB_CH_TIGERWOMAN");
		LOG_WRITE(LOG_NORMAL, "lstTigerGirls.size() = %d", lstTigerGirls.size());
		__OBJ_MGR_MOB_LST_IT it = lstTigerGirls.begin();

		while (it != lstTigerGirls.end())
		{
			IGObj* pCur = (IGObj*)*it;

			class CInstance;
			CInstance* pInst = MEMUTIL_READ_BY_PTR_OFFSET(pCur, 0x34, CInstance*);

			if (pInst != NULL)
			{
				SPosInfo posInfo;
				pCur->GetPosInfo(posInfo);

				if (posInfo.wRegionID == 24744)
				{
					LOG_WRITE(LOG_NORMAL, "TigerGirl GObj at rid %d, x %f y %f z %f",
						posInfo.wRegionID, posInfo.fltX, posInfo.fltY, posInfo.fltZ
					);

					LOG_WRITE(LOG_NORMAL, "TigerGirl will now get despawned...");
					CObjMgr::DespawnGObj(pCur);
					LOG_WRITE(LOG_NORMAL, "TigerGirl despawn complete...");
				}

			}
			++it;
		}

		CObjMgr::GetMobListACS()->Leave();
	}


#if 1 == 0
	while (true)
	{
		Sleep(180000);
		CObjMgr::GetNPCNPCListACS()->Enter();

		CGObjNPCNPC* pNPC = CObjMgr::GetNPCNPC_ByCodeName("NPC_CH_SMITH");
	
		if (pNPC != NULL)
		{
#ifdef __TEST__
			SPosInfo stNpcPos;
			((IGObj*)pNPC)->GetPosInfo(stNpcPos);
			DWORD dwNpcGameID = ((IGObj*)pNPC)->GetGameID();
#endif
			LOG_WRITE(LOG_NORMAL, "%s - smith npc found", __FUNCTION__);
			CObjMgr::DespawnGObj((IGObj*)pNPC);

#ifdef __TEST__
			//Notify players about despawn..
			CObjMgr::GetPlayerListACS()->Enter();

			__OBJ_MGR_PLAYER_LST& lstPlayers = CObjMgr::GetPlayers();
			__OBJ_MGR_PLAYER_LST_IT itPlayer = lstPlayers.begin();

			while (itPlayer != lstPlayers.end())
			{
				CGObjPC* pPC = *itPlayer;

				SPosInfo stPlayerPos;
				pPC->GetPosInfo(stPlayerPos);

				float fDistanceToNpc = GetDistance(stNpcPos.fltX, stNpcPos.fltY, stPlayerPos.fltX, stPlayerPos.fltY);

				LOG_WRITE(LOG_NORMAL, "%s - distance to npc = %f", __FUNCTION__, fDistanceToNpc);

				if (fDistanceToNpc <= 50.0)
				{
					LOG_WRITE(LOG_NORMAL, "Distance to NPC is less than 50 units..");
					CMsgStreamBuffer* pDespawnMsg = pPC->AllocMsgForPeer(0x3016);
					pDespawnMsg->Write<DWORD>(dwNpcGameID);
					pPC->SendMsgToPeer(pDespawnMsg);
				}

				++itPlayer;
			}

			CObjMgr::GetPlayerListACS()->Leave();
#endif

			LOG_WRITE(LOG_NORMAL, "%s - smith npc despawned !", __FUNCTION__);

		}
		else
		{
			LOG_WRITE(LOG_NORMAL, "%s - smith npc not found", __FUNCTION__);
		}

		CObjMgr::GetNPCNPCListACS()->Leave();
	}

#endif
	return 0;

}


DWORD WINAPI MyTestWorker(LPVOID lpParam)
{
	return 0;
	while (true)
	{
		Sleep(30000);
		CGameWorldManager* pMgr = CGameWorldManager::GetInstance();
		printf("pMgr = 0x%x\n", pMgr);

		if (pMgr != NULL)
		{
			pMgr->TestCreateGameWorld();
			//break;
		}
		
	}
#if 1 == 0
	while (true)
	{
		Sleep(1000);

			
		system("cls");
		LOG_WRITE(LOG_NORMAL, "==============");

		CAutoCriticalSection* pACS = CObjMgr::GetPlayerListACS();
		pACS->Enter();

		__OBJ_MGR_PLAYER_LST& lstPlayers = CObjMgr::GetPlayers(); 
		__OBJ_MGR_PLAYER_LST_IT it = lstPlayers.begin();


		while (it != lstPlayers.end())
		{
			CGObjPC* pPC = *it;
			//NOTE: Deleting this fucks everyything up, need to be static var or smth..

			BOOL bGotPartyInfo = pPC->GetPartyInfo(g_stPartyInfo);
			if (bGotPartyInfo)
			{
				LOG_WRITE(LOG_NORMAL, "member count %d", g_stPartyInfo.dwMemberCount);
				LOG_WRITE(LOG_NORMAL, "size = %d", g_stPartyInfo.vMemberJIDs.size());

				__VEC_PARTY_MEMBER_JID_IT cur = g_stPartyInfo.vMemberJIDs.begin();
				while (cur != g_stPartyInfo.vMemberJIDs.end())
				{
					DWORD dwJID = *cur;
					LOG_WRITE(LOG_NORMAL, "JID = %d", dwJID);
					++cur;
				}

				g_stPartyInfo.vMemberJIDs.clear();
			}

			//delete pstPartyInfo;
			++it;
		}

		pACS->Leave();
	}

#endif
	return 0;
}
DWORD WINAPI StartupWorker(LPVOID lpParams)
{
	Sleep(100);
	//CreateThread(NULL, 0, MyTestGObjWorker, NULL, 0, NULL);
	
	g_MyDropMgr.Initialize();
	g_MyParamMgr.Initialize();

#ifdef __DMG_DISTRIB_UPDATE__
	CMemoryUtility::Nop(cdwDistributeDamageHookAddr, 6);
	CMemoryUtility::SetupHook(E_MEMUTUL_HOOK_TYPE::LongJump, 
		(uintptr_t)cdwDistributeDamageHookAddr, (uintptr_t)IL_MyDistributeDamage
	);

	
	CMemoryUtility::SetupHook(E_MEMUTUL_HOOK_TYPE::LongJump,
		(uintptr_t)cdwDistributeDamageSecondHookAddr, (uintptr_t)IL_MyDistributeDamageSecond
	);
#endif

	/*
	DetourTransactionBegin();
	//DetourAttach(&(PVOID&)pfnDefaultWorldContextController_Fn10, MyGameWorldContextController_Fn10);
	//DetourAttach(&(PVOID&)pfnSiegeWorldContextController_Fn10, MyGameWorldContextController_Fn10);
	DetourTransactionCommit();
	*/

	CConfigMgr::Initialize();
	
	if (!CConfigMgr::LoadIniSettings())
		return false;


	if (!CDbMgr::Initialize())
		return false;


#ifdef CFG_USE_DB_CONFIG
	CRefDataManager::LoadBasicConfigs();
	CConfigMgr::LoadBasicConfigSettings();
#endif


	if (!CConfigMgr::LoadDbSettings())
		return false;

	if (!CObjMgr::Initialize())
		return false;

	if (!CDbTriggerActions::Initialize())
		return false;

	
	if (!CRegionRestrictionMgr::Initialize())
		return false;
	

	if (!CDebugHelper::Initialize())
		return false;

	//CItemCustoms::Setup();

	if (!CStaticPatches::Apply())
		return false;

	CGame::Initialize();
	CRegion::Initialize();



	//Load reference data.
	CRefDataManager::LoadUniqueInfo();
	CRefDataManager::LoadFortressRegionIDs();
	CRefDataManager::LoadBattleArenaRegionIDs();
	CRefDataManager::LoadFlagWorldRegionIDs();
	CRefDataManager::LoadHideClothRegionIDs();
	CRefDataManager::LoadDisabledItems();
	CRefDataManager::LoadAutoPvpStateRegions();
	CRefDataManager::LoadRegionMobAttackRestrictions();
	CRefDataManager::LoadRegionAttackRestrictions();
	CRefDataManager::LoadRegionBlockSkills();
	CRefDataManager::LoadRefMagicOption();
	CRefDataManager::LoadMagicOptionRandom();
	CRefDataManager::LoadBattleFieldRegions();
	CRefDataManager::LoadCustomRegionExpRate();
	CRefDataManager::LoadGlobalBlockSkills();
	CRefDataManager::LoadDisableNpcInteractionModes();
	CRefDataManager::LoadDisableNpcBuyByConds();
	CRefDataManager::LoadEventWorldRegionIDs();
	CRefDataManager::LoadTeleportLayerRedirects();
	CRefDataManager::LoadTeleportRegionLvlLayerRedirects();
	CRefDataManager::LoadTeleportRegionJobLayerRedirects();
	CRefDataManager::LoadBlockNpcInteractionByTime();
	CRefDataManager::LoadExtraDropItemOnDeath();
	CRefDataManager::LoadGlobalChatDef();
	CRefDataManager::LoadRandomItemBoxItems();
	CRefDataManager::LoadRefFmnTidGroupMap();
	CRefDataManager::LoadConsignmentCaravanDrop();
	CRefDataManager::LoadConsignmentCaravanDefs();

	CDamageMeter::Initialize();
	CKillCounter::Setup();

	CMainProcess::Initialize();
	CGStorage::Setup();
	CDbTriggerActions::StartPumpDbRecords();

	//04.03.2022
	//COverlapJobMgr::Setup();
	//COverlapJobMgr::Start();
	
	//NOTE, WARNINGS !!!! Experiemental features.
	//CInDev::Setup();

	CMobCustoms::Setup();
	CMobCustoms::SetupMobMaxDropsHook();

	//CInDev::Setup();
	

	//CMobCustoms::SetMobMaxDrops("MOB_CH_MANGNYANG", 60);
	//CMobCustoms::SetMobMaxDrops("MOB_CH_TIGERWOMAN", 75);

	//CMainProcess::RegisterMsgHandler(0x7777, (CMainProcess::FN_MSG_HANDLER)MyFilterMsgHandler);
	//CRegionAttackRestrictionsMgr::Setup();

	//20.11.2021
	//CItemCustoms::Setup();
	//CItemCustoms::SetupItemRandVariance();


	//28.11.2021 update
	//Currently, only setup extern symbol.
	CInstanceDataManager::Setup();
	//CMiscCustoms::Setup();
	CNewNet::Setup();
	CShardNetManager::Setup();
	CSkillCustoms::SetupSkillUseReqHook();

	//CCustomTimedJobManager::CreateConsumeThread();

	//11.12.2021 
	//CLogCustoms::Setup();


	//25.01.2022
	CAutoCharActionManager::Setup();

	//05.02.2022
	CNpcCustoms::Setup();
	CMovementCustoms::Setup();

	//15.02.2022
	//CMobCustoms::Setup();

	CItemCustoms::Setup();


	//CParamCustoms::Setup();

	CAutoRegionActionManager::Setup();

	CGObjMisc::Setup();

	//31.05.2022
	CAutoPotManager::Setup();

	CTJ_PenaltyKeeper::Setup();

	
	CRegionManagerBody::Setup();

	//CGameWorld::Initialize();
	//CGameWorldManager::Initialize();
	//CPaymentDeviceCustoms::Initialize();
	//CGameWorldCustoms::Initialize();
	CMySkillMgr::Initialize();

	
	CTrijobCustoms::Setup();

	//CEventCustoms::Initialize();
	//CMiscCustoms::Setup();

	//05.11.2022
	CNetHelper::Initialize();


	//09.01.2021 - custom scrolls
	CCustomScrollManager::Setup();

	//17.05.2025
	g_MobManager.Initialize();
	g_AiMgr.Initialize();
	g_InDevelopment.Initialize();
	g_QuestMgr.Initialize();

	g_NinjaMgr.Initialize();
	g_MyPetMgr.Initialize();
	g_ConsignmentCaravanMgr.Initialize();

	if (!CDbMgr::GetMiscDbSet()->CallGameServerStartedSP())
		return false;

	//CreateThread(NULL, 0, MyTestWorker, NULL, 0, NULL);

	
	CEnchant_Reinforce::Initialize();

	//16.06.2025
	g_StallNetworkMgr.Initialize();

	g_MyJobMgr.Initialize();

	g_OldTrijobMgr.Initialize();
	g_MobMgr.Initialize();

	//bool bTest = CDbMgr::GetMiscDbSet()->CanUseItemByDB(1, "Hello", 2, 3);
	//printf("bTest = 0x%x\n", bTest);

	LOG_WRITE(LOG_NORMAL, "%s - Library initialized", __FUNCTION__);
}

bool CLibrary::Initialize()
{
	LOG_WRITE(LOG_NORMAL, "======================================");
	LOG_WRITE(LOG_NORMAL, "Phoenix - GameServer library v1.0.8");
	LOG_WRITE(LOG_NORMAL, "Chernobyl, 2022");
	LOG_WRITE(LOG_NORMAL, "Skype: live:cherno0x2f | Discord: Chernobyl#1465");
	LOG_WRITE(LOG_NORMAL, "======================================");

	LOG_WRITE(LOG_NORMAL, "Compile time: %s | %s", __DATE__, __TIME__);

	LOG_WRITE(LOG_NORMAL, "======================================");
	CreateThread(NULL, 0, StartupWorker, NULL, 0, NULL);
	//StartupWorker(NULL);

	return true;
}
