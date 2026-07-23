#include "pch.h"
#include "ObjMgr.h"
#include "GObjPC.h"
#include "InstanceDataManager.h"
#include "PcInstanceState.h"
#include "RegionManagerBody.h"
#include "IGObj.h"
#include "TrainingCampManager.h"
#include "Party.h"
#include "PartyManager.h"
#include "Guild.h"
#include "InstanceGuild.h"
#include "TrainingCamp.h"
#include "InstanceTrainingCamp.h"
#include "FleaMarket.h"
#include "Game.h"
#include "NetHelper.h"
#include "MsgStreamBuffer.h"
#include "MyParamMgr.h"


#define FN_GET_PC_OFFSET					0x004DE260
#define FN_RET_PC_OFFSET					0x004DE2A0

#define FN_CGOBJNPCNPC_CREATE_OFFSET		0x004C6350
#define FN_CGOBJNPCNPC_DELETE_OFFSET		0x004C5E00 

#define FN_CGOBJMOB_CREATE_OFFSET			0x004C10C0
#define FN_CGOBJMOB_DELETE_OFFSET			0x004C0EB0

#define FN_CGOBJCOSCART_DELETE_OFFSET		0x004D2E30

const DWORD FN_DESPAWN_OBJ_FN_OFFSET =		0x00485E50;

class CGObjNPCNPC;
class CGObjCOS_Cart;

std::list<CGObjPC*> CObjMgr::s_lstPlayers;
CAutoCriticalSection* CObjMgr::s_playerListACS;

__OBJ_MGR_NPCNPC_LST CObjMgr::s_lstNPCNPCs;
CAutoCriticalSection* CObjMgr::s_npcnpcListACS;

__OBJ_MGR_MOB_LST CObjMgr::s_lstMobs;
CAutoCriticalSection* CObjMgr::s_mobListACS;


typedef CGObjPC* (__stdcall* fnGetPC)();
typedef void(__stdcall* fnReleasePC)(CGObjPC** ppPC);

typedef CGObjNPCNPC* (__thiscall* FN_CGOBJNPCNPC_CREATE)(CGObjNPCNPC* pSelf, int a2, int a3, int a4, int a5, int a6);
typedef void(__stdcall* FN_CGOBJNPCNPC_DELETE)(CGObjNPCNPC** ppSelf);

typedef CGObjMob* (__thiscall* FN_CGOBJMOB_CREATE)(CGObjMob* pSelf, int a2, int a3, int a4, int a5, int a6);
typedef void(__stdcall* FN_CGOBJMOB_DELETE)(CGObjMob** ppSelf);

typedef void(__stdcall* FN_CGOBJCOSCART_DELETE)(CGObjCOS_Cart** ppSelf);

fnGetPC pfnGetPC;
fnReleasePC pfnReturnPC;
FN_CGOBJNPCNPC_CREATE pfnCGObjNPCNPC_Create;
FN_CGOBJNPCNPC_DELETE pfnCGObjNPCNPC_Delete;
FN_CGOBJMOB_CREATE pfnCGObjMob_Create;
FN_CGOBJMOB_DELETE pfnCGObjMob_Delete;
FN_CGOBJCOSCART_DELETE pfnCGObjCOSCart_Delete;

CGObjPC* __stdcall OnGetPC();
void __stdcall OnReturnPC(CGObjPC** ppPC);

CGObjNPCNPC* __fastcall MyCGObjNPCNPC_Create(CGObjNPCNPC* pSelf, void* /* dummy edx*/, int a2, int a3, int a4, int a5, int a6);
void __stdcall MyCGObjNPCNPC_Delete(CGObjNPCNPC** ppSelf);

CGObjMob* __fastcall MyCGObjMob_Create(CGObjMob* pSelf, void* /* dummy edx */, int a2, int a3, int a4, int a5, int a6);
void __stdcall MyCGObjMob_Delete(CGObjMob** ppSelf);

void __stdcall MyCGObjCOSCart_Delete(CGObjCOS_Cart** ppSelf);

bool CObjMgr::Initialize()
{
	s_playerListACS = new CAutoCriticalSection();
	s_npcnpcListACS = new CAutoCriticalSection();
	s_mobListACS = new CAutoCriticalSection();

	pfnGetPC = reinterpret_cast<fnGetPC>(FN_GET_PC_OFFSET);
	pfnReturnPC = reinterpret_cast<fnReleasePC>(FN_RET_PC_OFFSET);

	pfnCGObjNPCNPC_Create = reinterpret_cast<FN_CGOBJNPCNPC_CREATE>(FN_CGOBJNPCNPC_CREATE_OFFSET);
	pfnCGObjNPCNPC_Delete = reinterpret_cast<FN_CGOBJNPCNPC_DELETE>(FN_CGOBJNPCNPC_DELETE_OFFSET);

	pfnCGObjMob_Create = reinterpret_cast<FN_CGOBJMOB_CREATE>(FN_CGOBJMOB_CREATE_OFFSET);
	pfnCGObjMob_Delete = reinterpret_cast<FN_CGOBJMOB_DELETE>(FN_CGOBJMOB_DELETE_OFFSET);

	pfnCGObjCOSCart_Delete = reinterpret_cast<FN_CGOBJCOSCART_DELETE>(FN_CGOBJCOSCART_DELETE_OFFSET);


	CGObjPC::SetupFunctionPointers();

	DetourTransactionBegin();

	DetourAttach(&(PVOID&)pfnGetPC, OnGetPC);
	DetourAttach(&(PVOID&)pfnReturnPC, OnReturnPC);
	DetourAttach(&(PVOID&)pfnCGObjNPCNPC_Create, MyCGObjNPCNPC_Create);
	DetourAttach(&(PVOID&)pfnCGObjNPCNPC_Delete, MyCGObjNPCNPC_Delete);
	DetourAttach(&(PVOID&)pfnCGObjMob_Create, MyCGObjMob_Create);
	DetourAttach(&(PVOID&)pfnCGObjMob_Delete, MyCGObjMob_Delete);


	//experimental
	//DetourAttach(&(PVOID&)pfnCGObjCOSCart_Delete, MyCGObjCOSCart_Delete);

	DetourTransactionCommit();

	return true;
}

void __stdcall MyCGObjCOSCart_Delete(CGObjCOS_Cart** ppSelf)
{
	IGObj* pObj = (IGObj*)*ppSelf;
	if (pObj->IsCart())
	{
		LOG_WRITE(LOG_WARNING, "%s - the obj is cart, force drop items on terminate..", __FUNCTION__);

		reinterpret_cast<int(__thiscall*)(CGObjCOS_Cart*, IGObj* pKiller)>(0x004C3F60)((CGObjCOS_Cart*)pObj, NULL);
		CObjMgr::DespawnGObj(pObj);

		LOG_WRITE(LOG_WARNING, "%s force drop items done", __FUNCTION__);
	}

	return pfnCGObjCOSCart_Delete(ppSelf);
}


__OBJ_MGR_PLAYER_LST& CObjMgr::GetPlayers() { return s_lstPlayers; }
CAutoCriticalSection* CObjMgr::GetPlayerListACS() { return s_playerListACS; }

CGObjPC* CObjMgr::GetPlayerByDBID(int nID)
{
	CGObjPC* pResult = NULL;

	s_playerListACS->Enter();

	__OBJ_MGR_PLAYER_LST_IT itCur = s_lstPlayers.begin();
	__OBJ_MGR_PLAYER_LST_IT itEnd = s_lstPlayers.end();

	for (; itCur != itEnd; itCur++)
	{
		CGObjPC* pPC = *itCur;
		if (pPC->GetInstance() == NULL)
			continue;

		if (pPC->GetDBID() == nID)
		{
			pResult = pPC;
			break;
		}
	}

	s_playerListACS->Leave();

	return pResult;
}

CGObjPC* CObjMgr::GetPlayerByGameID(int nGameID)
{
	CGObjPC* pResult = NULL;

	s_playerListACS->Enter();

	__OBJ_MGR_PLAYER_LST_IT itCur = s_lstPlayers.begin();
	__OBJ_MGR_PLAYER_LST_IT itEnd = s_lstPlayers.end();

	for (; itCur != itEnd; itCur++)
	{
		CGObjPC* pPC = *itCur;
		if (pPC->GetInstance() == NULL)
			continue;

		if (pPC->GetGameID() == nGameID)
		{
			pResult = pPC;
			break;
		}
	}

	s_playerListACS->Leave();

	return pResult;
}


CGObjPC* CObjMgr::GetPlayerByCharName(std::string strCharName)
{
	CGObjPC* pResult = NULL;

	s_playerListACS->Enter();

	__OBJ_MGR_PLAYER_LST_IT itCur = s_lstPlayers.begin();
	__OBJ_MGR_PLAYER_LST_IT itEnd = s_lstPlayers.end();

	for (; itCur != itEnd; itCur++)
	{
		CGObjPC* pPC = *itCur;
		if (pPC->GetInstance() == NULL)
			continue;

		if (strcmp(pPC->GetCharName(), strCharName.c_str()) == 0)
		{
			pResult = pPC;
			break;
		}
	}

	s_playerListACS->Leave();

	return pResult;
}

std::list<CGObjPC*> CObjMgr::GetPlayersByRegionIDs(std::list<WORD>& lstRegionIDs)
{
	std::list<CGObjPC*> res;

	s_playerListACS->Enter();

	__OBJ_MGR_PLAYER_LST_IT itCur = s_lstPlayers.begin();
	__OBJ_MGR_PLAYER_LST_IT itEnd = s_lstPlayers.end();

	for (; itCur != itEnd; itCur++)
	{
		CGObjPC* pPC = *itCur;
		if (pPC->GetInstance() == NULL)
			continue;

		SPosInfo posInfo;
		pPC->GetPosInfo(posInfo);


		for (std::list<WORD>::iterator itCurRegion = lstRegionIDs.begin(); itCurRegion != lstRegionIDs.end(); itCurRegion++)
		{
			WORD wRegionID = *itCurRegion;

			if (posInfo.wRegionID == wRegionID)
			{
				res.push_back(pPC);
				break; //break region list loop
			}
		}
	}

	s_playerListACS->Leave();

	return res;
}

CGObjPC* CObjMgr::GetPlayerByJID(int nJID)
{
	CGObjPC* pResult = NULL;;

	s_playerListACS->Enter();

	__OBJ_MGR_PLAYER_LST_IT itCur = s_lstPlayers.begin();
	__OBJ_MGR_PLAYER_LST_IT itEnd = s_lstPlayers.end();

	for (; itCur != itEnd; itCur++)
	{
		CGObjPC* pPC = *itCur;
		if (pPC->GetInstance() == NULL)
			continue;

		if (pPC->GetJID() == nJID)
		{
			pResult = pPC;
			break;
		}
	}

	s_playerListACS->Leave();

	return pResult;
}


CGObjPC* __stdcall OnGetPC()
{
	CAutoCriticalSection* pACS = CObjMgr::GetPlayerListACS();

	pACS->Enter();

	__OBJ_MGR_PLAYER_LST& lst = CObjMgr::GetPlayers();

	CGObjPC* pPC = pfnGetPC();

	//28.11.2021 update
	g_pIDM->AddPC(pPC);
	LOG_WRITE(LOG_WARNING, "%s - pPC = 0x%p", __FUNCTION__, pPC);

	lst.push_back(pPC);

	pACS->Leave();

	return pPC;
}

void __stdcall OnReturnPC(CGObjPC** ppPC)
{
	CAutoCriticalSection* pACS = CObjMgr::GetPlayerListACS();

	pACS->Enter();

	__OBJ_MGR_PLAYER_LST& lst = CObjMgr::GetPlayers();

	//28.11.2021 update
	g_pIDM->RemovePC(*ppPC);
	lst.remove(*ppPC);

	pACS->Leave();

	pfnReturnPC(ppPC);
}

#ifdef OBJMGR_SPAWN_MONSTER_IMPROVEMENT
IGObj* CObjMgr::SpawnMonster(SPosInfoForMobSpawn* pPosInfo, BYTE btType, float fltRange, DWORD dwRefObjID, SWorldID worldID)
{
	IGObj* pResult = NULL;

	const DWORD dwGameWorldMgr = 0x00D0B380;
	const DWORD dwFuncCallAddr = 0x005F6EB0;

	CRefObj* pRefObj = CRefDataManager::GetRefObjByID(dwRefObjID);
	RMB_SPosInfoForObjSpawn stPosInfo(pPosInfo->dwRegionID, pPosInfo->fltPosX, pPosInfo->fltPosY, pPosInfo->fltPosZ);
	BOOL btRegRes = CRegionManagerBody::MakeNavCellFromPos(&stPosInfo);
	LOG_WRITE(LOG_WARNING, "%s - region mgr res %d, ref = 0x%x", __FUNCTION__, btRegRes, &stPosInfo);
	//MessageBoxA(0, 0, 0, 0);


	//Create AI
	class CAI;

	CAI* pAI = reinterpret_cast<CAI * (__stdcall*)()>(0x0041BC40)();
	LOG_WRITE(LOG_WARNING, "pAI = 0x%x", pAI);

	DWORD dwCreateAiFuncAddr = 0x54C0E0;
	void* pAiPtr = NULL;

	__asm pushad;
	__asm pushfd;
	__asm push 0;
	__asm mov ecx, pAI;
	__asm mov eax, pRefObj;
	__asm call dwCreateAiFuncAddr;
	__asm mov pAiPtr, eax;
	__asm popfd;
	__asm popad;

	LOG_WRITE(LOG_WARNING, "pAiPtr = 0x%x", pAiPtr);

#pragma pack(push, 1)
	struct SCharData
	{
		void* ptr;
		void* ptr1;
		char pad[4092];
	};
#pragma pack(pop)

	SCharData* pCharData = new SCharData();
	reinterpret_cast<void(__thiscall*)(SCharData*)>(0x00426690)(pCharData);
	pCharData->ptr1 = malloc(2048);

	LOG_WRITE(LOG_WARNING, "pCharData = 0x%x", pCharData);
	const float fltArgZero = 0.0f;

	__asm pushad;
	__asm pushfd;

	__asm push 0;			  			//can be 1, OK
	__asm push fltArgZero;	  			//can be 0.0flt, OK
	__asm push 0;			  			//can be 0, OK
	__asm push pCharData;			  	//can be 0, OK (chardata)
	__asm push btType;		  			//mob type (general unique etc etc), OK
	__asm push fltRange;	  			//prolly range
	__asm push fltArgZero;
	__asm push pAiPtr;						//pAI?
	__asm push 0;
	__asm push pRefObj;		  			//ref obj ptr, OK
	__asm push 0;
	__asm push worldID;
	__asm push dwGameWorldMgr;			//CGameWorldMgr, OK
	__asm lea eax, stPosInfo; 			//ref to nav cell, OK?
	__asm call dwFuncCallAddr;
	__asm mov pResult, eax;
	__asm popfd;
	__asm popad;
}

void CObjMgr::SpawnMonsterNearPlayer(CGObjPC* pPC, BYTE btType, float fltRange, DWORD dwRefObjID)
{
	SWorldID sWorldID;
	pPC->GetWorldID(sWorldID);

	SPosInfoForMobSpawn* pPcPosInfo = reinterpret_cast<SPosInfoForMobSpawn*>(
		(DWORD)(pPC)+0x7C
		);

	//SPosInfoForMobSpawn* pos = new SPosInfoForMobSpawn(24744, 993.000f, -8.497, 1396.000);
	LOG_WRITE(LOG_WARNING, "spawn near player");
	__asm pushad;
	__asm pushfd;
	SpawnMonster(pPcPosInfo, btType, fltRange, dwRefObjID, sWorldID);
	__asm popfd;
	__asm popad;
	//---
}

#endif

IGObj* CObjMgr::SpawnMonster(SPosInfoForMobSpawn* pPosInfo, BYTE btType, float fltRange, DWORD dwRefObjID, SWorldID worldID)
{
	IGObj* pObject = NULL;

	const DWORD dwGameWorldMgr = 0x00D0B380;
	const DWORD dwFuncCallAddr = 0x005F6EB0;

	CRefObj* pRefObj = CRefDataManager::GetRefObjByID(dwRefObjID);

	const float fltArgZero = 0.0f;

	__asm push 1;								//can be 1, OK
	__asm push fltArgZero;						//can be 0.0flt, OK
	__asm push 0;								//can be 0, OK
	__asm push 0;								//can be 0, OK
	__asm push btType;							//mob type (general unique etc etc), OK
	__asm push fltRange;						//prolly range
	__asm push fltArgZero;
	__asm push 0;
	__asm push 0;
	__asm push pRefObj;							//ref obj ptr, OK
	__asm push 0;
	__asm push worldID;
	__asm push dwGameWorldMgr;					//CGameWorldMgr, OK
	__asm mov eax, pPosInfo;				//ref to nav cell, OK?
	__asm call dwFuncCallAddr;
	__asm mov pObject, eax;

	return pObject;
}

void CObjMgr::SpawnMonsterNearPlayer(CGObjPC* pPC, BYTE btType, float fltRange, DWORD dwRefObjID)
{
	SWorldID sWorldID;
	pPC->GetWorldID(sWorldID);

	SPosInfoForMobSpawn* pPcPosInfo = reinterpret_cast<SPosInfoForMobSpawn*>(
		(DWORD)(pPC)+0x7C
		);

	//SPosInfoForMobSpawn* pos = new SPosInfoForMobSpawn(24744, 993.000f, -8.497, 1396.000);

	SpawnMonster(pPcPosInfo, btType, fltRange, dwRefObjID, sWorldID);
	//---
}

void CObjMgr::EngageBuffSkill(CGObjPC* pPC, const char* szSkillCodeName128)
{
	const DWORD dwCGObjPC_EngageBuffSkill_Addr = 0x004F1800;

	const double dblUnk1 = 1.00;
	const int nUnk2 = 1;

	__asm push nUnk2;
	__asm push szSkillCodeName128;
	__asm fld dblUnk1;
	__asm mov ecx, pPC;
	__asm call dwCGObjPC_EngageBuffSkill_Addr;
}


__OBJ_MGR_NPCNPC_LST& CObjMgr::GetNPCNPCs()
{
	return s_lstNPCNPCs;
}

CAutoCriticalSection* CObjMgr::GetNPCNPCListACS()
{
	return s_playerListACS;
}

__OBJ_MGR_MOB_LST& CObjMgr::GetMobs()
{
	return s_lstMobs;
}

CAutoCriticalSection* CObjMgr::GetMobListACS()
{
	return s_mobListACS;
}

__OBJ_MGR_MOB_LST CObjMgr::GetMobsByCodeName(const char* szCodeName)
{
	std::list<CGObjMob*> lstRes;

	CObjMgr::GetMobListACS()->Enter();

	__OBJ_MGR_MOB_LST& lstAllMobs = CObjMgr::GetMobs();
	__OBJ_MGR_MOB_LST_IT it = lstAllMobs.begin();

	for (; it != lstAllMobs.end(); it++)
	{
		IGObj* pCur = (IGObj*)*it;

		class CInstance;
		CInstance* pInst = MEMUTIL_READ_BY_PTR_OFFSET(pCur, 0x34, CInstance*);
		if (pInst != NULL)
		{
			try
			{
				if (strcmp(pCur->GetCodeName(), szCodeName) == 0)
					lstRes.push_back((CGObjMob*)pCur);
			}
			catch (...) {} //dont care about null codename etc
		}
	}

	CObjMgr::GetMobListACS()->Leave();

	return lstRes;
}

CGObjNPCNPC* CObjMgr::GetNPCNPC_ByCodeName(const char* szCodeName)
{
	CGObjNPCNPC* pRes = NULL;

	CObjMgr::GetNPCNPCListACS()->Enter();

	__OBJ_MGR_NPCNPC_LST& lst = CObjMgr::GetNPCNPCs();
	__OBJ_MGR_NPCNPC_LST_IT it = lst.begin();


	for (; it != lst.end(); it++)
	{
		IGObj* pCur = (IGObj*)*it;

		class CInstance;
		CInstance* pInst = MEMUTIL_READ_BY_PTR_OFFSET(pCur, 0x34, CInstance*);

		if (pInst != NULL)
		{
			if (strcmp(pCur->GetCodeName(), szCodeName) == 0)
			{
				pRes = (CGObjNPCNPC*)pCur;
				break;
			}
		}
	}

	CObjMgr::GetNPCNPCListACS()->Leave();

	return pRes;
}

CGObjNPCNPC* __fastcall MyCGObjNPCNPC_Create(CGObjNPCNPC* pSelf, void* /* dummy edx*/, int a2, int a3, int a4, int a5, int a6)
{
	CObjMgr::GetNPCNPCListACS()->Enter();

	__OBJ_MGR_NPCNPC_LST& lst = CObjMgr::GetNPCNPCs();
	lst.push_back(pSelf);

	CObjMgr::GetNPCNPCListACS()->Leave();

	return pfnCGObjNPCNPC_Create(pSelf, a2, a3, a4, a5, a6);
}

void __stdcall MyCGObjNPCNPC_Delete(CGObjNPCNPC** ppSelf)
{
	CAutoCriticalSection* pACS = CObjMgr::GetNPCNPCListACS();

	pACS->Enter();

	__OBJ_MGR_NPCNPC_LST& lst = CObjMgr::GetNPCNPCs();
	//LOG_WRITE(LOG_WARNING, "%s entered", __FUNCTION__);

	lst.remove(*ppSelf);

	pACS->Leave();

	pfnCGObjNPCNPC_Delete(ppSelf);
}



CGObjMob* __fastcall MyCGObjMob_Create(CGObjMob* pSelf, void* /* dummy edx */, int a2, int a3, int a4, int a5, int a6)
{
	CObjMgr::GetMobListACS()->Enter();
	
	__OBJ_MGR_MOB_LST& lst = CObjMgr::GetMobs();
	lst.push_back(pSelf);

	CObjMgr::GetMobListACS()->Leave();

	return pfnCGObjMob_Create(pSelf, a2, a3, a4, a5, a6);
}

void __stdcall MyCGObjMob_Delete(CGObjMob** ppSelf)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	CAutoCriticalSection* pACS = CObjMgr::GetMobListACS();

	pACS->Enter();

	__OBJ_MGR_MOB_LST& lst = CObjMgr::GetMobs();

	IGObj* pThisMob = (IGObj*)*ppSelf;

	//LOG_WRITE(LOG_WARNING, "%s entered, mob codename = %s, ret addr = 0x%x", __FUNCTION__, pThisMob->GetCodeName(), dwRetAddr);

	lst.remove(*ppSelf);

	pACS->Leave();

	pfnCGObjMob_Delete(ppSelf);
}

void CObjMgr::DespawnGObj(IGObj* pObj)
{
	__asm pushad;
	__asm pushfd;
	__asm mov esi, pObj;
	__asm call FN_DESPAWN_OBJ_FN_OFFSET;
	__asm popfd;
	__asm popad;
}



__OBJ_MGR_PLAYER_LST CObjMgr::GetPlayersNearGameObj(IGObj* pObj, float fRange)
{
	__OBJ_MGR_PLAYER_LST lstResult;
	SPosInfo stPosInfo;
	pObj->GetPosInfo(stPosInfo);

#define GET_DISTANCE(x1, y1, x2, y2) \
	sqrt(pow((x2 - x1), 2) + pow((y2 - y1), 2));


	CObjMgr::GetPlayerListACS()->Enter();

	__OBJ_MGR_PLAYER_LST& lstAllPlayers = CObjMgr::GetPlayers();
	__OBJ_MGR_PLAYER_LST_IT it = lstAllPlayers.begin();

	for (; it != lstAllPlayers.end(); it++)
	{
		CGObjPC* pCurPC = *it;

		SPosInfo stCurPcPos;
		pCurPC->GetPosInfo(stCurPcPos);

		float fMyDistance = GET_DISTANCE(stCurPcPos.fltX, stCurPcPos.fltY, stPosInfo.fltX, stPosInfo.fltY);

		if (fMyDistance <= fRange)
			lstResult.push_back(pCurPC);
	}
	

	CObjMgr::GetPlayerListACS()->Leave();

	return lstResult;
}


#pragma pack(push, 1)
struct SDummyPosInfo
{
	float x;
	float y;
	float z;
	SDummyPosInfo() {}
	SDummyPosInfo(SPosInfo& posInfo) { x = posInfo.fltX, y = posInfo.fltY, z = posInfo.fltZ;  }
} stMyPos, stMemberPos;
#pragma pack(pop)

SDummyPosInfo* WIP_CGObjMoverByCmd_Move_Calculated_sub_430AD0(
	SDummyPosInfo& result,
	const SDummyPosInfo& stPos1, const SDummyPosInfo& stPos2,
	__int16 wRegionID1, unsigned __int16 wRegionID2
)
{
	// Extract values from arguments
	unsigned __int16 isDungeonFlag1 = (unsigned __int16)wRegionID1 >> 15;
	unsigned __int16 isDungeonFlag2 = wRegionID2 >> 15;

	// Check if upper bits of wRegionID1 and wRegionID2 (isDungeon flags) are the same
	if (isDungeonFlag1 == isDungeonFlag2)
	{
		if (wRegionID1 < 0)
		{
			// Case when wRegionID1 is negative
			result.x = stPos2.x - stPos1.x;
			result.y = 0.0;
			result.z = stPos2.z - stPos1.z;
		}
		else
		{
			// Case when wRegionID1 is non-negative
			int v7 = *((unsigned __int8*)&wRegionID2 + 1) - *((unsigned __int8*)&wRegionID1 + 1);
			result.x = (double)(wRegionID2 - wRegionID1) * 1920.0 + (stPos2.x - stPos1.x);
			result.y = 0.0;
			result.z = 1920.0 * (double)v7 + (stPos2.z - stPos1.z);
		}
	}
	else
	{
		// Case when upper bits (isDungeon flags) are not the same
		result.x = 9.9999997e37; //actually 10.0f ?
		result.y = 9.9999997e37; //actually 10.0f ?
		result.z = 9.9999997e37; //actually 10.0f ?
	}

	return &result;
}


std::vector<CGObjPC*> CObjMgr::GetPartyMembersNearby(CGObjPC* pPC, float fRange)
{
	std::vector<CGObjPC*> vResult;

	SPartyInfo stPartyInfo;
	if (!pPC->GetPartyInfo(stPartyInfo))
		return vResult;

	SWorldID stMyWorldID;
	pPC->GetWorldID(stMyWorldID);

	SPosInfo stMyPosInfo;
	pPC->GetPosInfo(stMyPosInfo);

	std::vector<DWORD>::iterator itPartyMember = stPartyInfo.vMemberJIDs.begin();
	for (; itPartyMember != stPartyInfo.vMemberJIDs.end(); itPartyMember++)
	{
		DWORD dwMemberJID = *itPartyMember;
		CGObjPC* pMemberPC = (CGObjPC*)g_pCGame->GetObjByJID(dwMemberJID);
		if (pMemberPC == NULL)
			continue;

		//NOTE: May want to check lifestate
		SWorldID stMemberWorldID;
		pMemberPC->GetWorldID(stMemberWorldID);


		SPosInfo stMemberPosInfo;
		pMemberPC->GetPosInfo(stMemberPosInfo);

		stMyPos.x = stMyPosInfo.fltX;
		stMyPos.y = stMyPosInfo.fltY;
		stMyPos.z = stMyPosInfo.fltZ;

		stMemberPos.x = stMemberPosInfo.fltX;
		stMemberPos.y = stMemberPosInfo.fltY;
		stMemberPos.z = stMemberPosInfo.fltZ;

		WORD wMyRegionID = stMyPosInfo.wRegionID;
		WORD wMemberRegionID = stMemberPosInfo.wRegionID;

		SDummyPosInfo stResult;
		WIP_CGObjMoverByCmd_Move_Calculated_sub_430AD0(stResult, stMyPos, stMemberPos, wMyRegionID, wMemberRegionID);

		//NOTE: Originally i see some euclidiant geometry bs.. but it seems that can just use abs(stResult.z)
		float fDistance = fabs(stResult.z);
		//printf("Calculated distance to %s = %f\n", pMemberPC->GetCharName(), fDistance);

		if (fDistance <= fRange)
			vResult.push_back(pMemberPC);
	}

	return vResult;
}

float CObjMgr::GetDistance(SPosInfo point1, SPosInfo point2)
{
	float fResult = 0.0f;

	SDummyPosInfo stResult;
	SDummyPosInfo pos1(point1);
	SDummyPosInfo pos2(point2);

	//float pos1[3] = { point1.fltX, point1.fltY, point1.fltZ }; - could use instead that SDummyPosInfo later

	WIP_CGObjMoverByCmd_Move_Calculated_sub_430AD0(stResult, pos1, pos2, point1.wRegionID, point2.wRegionID);

	return sqrtf(fabs(stResult.x * stResult.x +
		stResult.y * stResult.y +
		stResult.z * stResult.z));
}


__OBJ_MGR_PLAYER_LST CObjMgr::GetPartyMembers(int nPartyID)
{
	__OBJ_MGR_PLAYER_LST lstResult;

	CObjMgr::GetPlayerListACS()->Enter();

	__OBJ_MGR_PLAYER_LST& lstAllPlayers = CObjMgr::GetPlayers();
	__OBJ_MGR_PLAYER_LST_IT it = lstAllPlayers.begin();

	for (; it != lstAllPlayers.end(); it++)
	{
		CGObjPC* pCurPC = *it;
		CParty* pCurParty = pCurPC->GetParty();
		if (pCurParty != NULL)
		{
			if(pCurParty->GetID() == nPartyID)
				lstResult.push_back(pCurPC);
		}
	}

	CObjMgr::GetPlayerListACS()->Leave();

	return lstResult;

}

__OBJ_MGR_PLAYER_LST CObjMgr::GetGuildMembers(int nGuildID)
{
	__OBJ_MGR_PLAYER_LST lstResult;

	CObjMgr::GetPlayerListACS()->Enter();

	__OBJ_MGR_PLAYER_LST& lstAllPlayers = CObjMgr::GetPlayers();
	__OBJ_MGR_PLAYER_LST_IT it = lstAllPlayers.begin();

	for (; it != lstAllPlayers.end(); it++)
	{
		CGObjPC* pCurPC = *it;
		CGuild* pCurGuild = pCurPC->GetGuild();

		if (pCurGuild != NULL)
		{
			CInstanceGuild* pInst = pCurGuild->GetInstance();
			if(pInst->GetID() == nGuildID)
				lstResult.push_back(pCurPC);
		}
	}

	CObjMgr::GetPlayerListACS()->Leave();


	return lstResult;
}

__OBJ_MGR_PLAYER_LST CObjMgr::GetTrainingCampMembers(int nCampID)
{
	__OBJ_MGR_PLAYER_LST lstResult;

	CObjMgr::GetPlayerListACS()->Enter();

	__OBJ_MGR_PLAYER_LST& lstAllPlayers = CObjMgr::GetPlayers();
	__OBJ_MGR_PLAYER_LST_IT it = lstAllPlayers.begin();

	for (; it != lstAllPlayers.end(); it++)
	{
		CGObjPC* pCurPC = *it;
		CTrainingCamp* pCurTrainingCamp = pCurPC->GetTrainingCamp();

		if (pCurTrainingCamp != NULL)
		{
			CInstanceTrainingCamp* pInst = pCurTrainingCamp->GetInstaneTrainingCamp();
			if(pInst->GetID() == nCampID)
				lstResult.push_back(pCurPC);
		}
	}

	CObjMgr::GetPlayerListACS()->Leave();

	return lstResult;
}

__OBJ_MGR_PLAYER_LST CObjMgr::GetAllianceMembers(int nAllianceID)
{
	__OBJ_MGR_PLAYER_LST lstResult;

	CObjMgr::GetPlayerListACS()->Enter();

	__OBJ_MGR_PLAYER_LST& lstAllPlayers = CObjMgr::GetPlayers();
	__OBJ_MGR_PLAYER_LST_IT it = lstAllPlayers.begin();

	for (; it != lstAllPlayers.end(); it++)
	{
		CGObjPC* pCurPC = *it;
		CGuild* pCurGuild = pCurPC->GetGuild();
		if (pCurGuild == NULL)
			continue;

		CInstanceGuild* pCurInstGuild = pCurGuild->GetInstance();
		if (pCurInstGuild == NULL)
			continue;

		const int nCurAllianceID = pCurInstGuild->GetAllianceID();
		if (nCurAllianceID != 0)
		{
			if (nCurAllianceID == nAllianceID)
				lstResult.push_back(pCurPC);
		}
	}

	CObjMgr::GetPlayerListACS()->Leave();

	return lstResult;
}

__OBJ_MGR_PLAYER_LST CObjMgr::GetStallMembers(int nOwnerGID)
{
	__OBJ_MGR_PLAYER_LST lstResult;

	CObjMgr::GetPlayerListACS()->Enter();

	__OBJ_MGR_PLAYER_LST& lstAllPlayers = CObjMgr::GetPlayers();
	__OBJ_MGR_PLAYER_LST_IT it = lstAllPlayers.begin();

	for (; it != lstAllPlayers.end(); it++)
	{
		CGObjPC* pCurPC = *it;

		CFleaMarket* pFleaMarket = pCurPC->GetFleaMarket();
		if (pFleaMarket == NULL)
			continue;

		if (pFleaMarket->GetOwnerGID() == nOwnerGID)
			lstResult.push_back(pCurPC);
	}

	CObjMgr::GetPlayerListACS()->Leave();

	return lstResult;
}

void CObjMgr::BroadcastToAllPC(CMsgStreamBuffer* pMsg)
{
	__OBJ_MGR_PLAYER_LST& lstAllPlayers = CObjMgr::GetPlayers();
	__OBJ_MGR_PLAYER_LST_IT it = lstAllPlayers.begin();
	WORD wMsgID = pMsg->GetID();

	for (; it != lstAllPlayers.end(); it++)
	{
		CGObjPC* pCurPC = *it;
		
		CMsgStreamBuffer* pCopy = pCurPC->AllocMsgForPeer(wMsgID);

		pMsg->SetReadPos(6);
		const int nDataLen = pMsg->GetWritePos() - 6;

		BYTE* pBuf = new BYTE[nDataLen];
		pMsg->Read(pBuf, nDataLen);
		pCopy->Write(pBuf, nDataLen);

		pCurPC->SendMsgToPeer(pCopy);
		delete[] pBuf;
	}
}

CGObjPC* CObjMgr::GetSessionToSendFilterMsg()
{
	__OBJ_MGR_PLAYER_LST lstPlayers = CObjMgr::GetPlayers();
	__OBJ_MGR_PLAYER_LST_IT it = lstPlayers.begin();

	for (; it != lstPlayers.end(); it++)
	{
		CGObjPC* pPC = *it;

		CPcInstanceState* pState = g_pIDM->GetStateForPC(pPC); 
		if (pState == NULL)
			continue;

		return pPC;
	}

	return NULL;
}