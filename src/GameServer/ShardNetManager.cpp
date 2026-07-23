#include "pch.h"
#include "ShardNetManager.h"
#include "MsgStreamBuffer.h"
#include "GObjMisc.h"
#include "Game.h"
#include "GObjPC.h"
#include "GObjPC_COSManager.h"
#include "ConfigMgr.h"

CShardNetManager::FN_SHARD_MSG_HANDLER CShardNetManager::s_pfnHandleUserLogout;


#define NET_ENGINE_HANDLE_USER_LOGOUT					0x00403520

void CShardNetManager::Setup()
{
	s_pfnHandleUserLogout = reinterpret_cast<FN_SHARD_MSG_HANDLER>(NET_ENGINE_HANDLE_USER_LOGOUT);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnHandleUserLogout, MyHandleUserLogout);
	DetourTransactionCommit();
}


void* __fastcall CShardNetManager::MyHandleUserLogout(void* pProcess, void* /* dummy edx */, CMsgStreamBuffer* pMsg, int a3, int a4, int a5)
{
	SJobCustomConfig* pstJobCfg = CConfigMgr::GetJobConfig();
	if (!pstJobCfg->bEnableInstanceTradeGoodsDropOnDc)
		return s_pfnHandleUserLogout(pProcess, pMsg, a3, a4, a5);

	DWORD dwJID = 0;

	WORD wOldReadPos = pMsg->GetReadPos();
	WORD wOldWritePos = pMsg->GetWritePos();

	dwJID = pMsg->Read<DWORD>();
	//printf("%s - dwJID = %d\n", __FUNCTION__, dwJID);

	pMsg->SetReadPos(wOldReadPos);
	pMsg->SetWritePos(wOldWritePos);
	
	CGObjPC* pPC = (CGObjPC*)CGame::GetObjByJID(dwJID);

	//case 1, will drop items on force kill client instantly, no cooldown will be applied coz COS list clear.. 
	
	if (pPC != NULL)
		CGObjMisc::CGObjCOS_ForceDropItemsOnLogout(pPC);

	//Let shard do what it wanted to after..
	void* pRes = s_pfnHandleUserLogout(pProcess, pMsg, a3, a4, a5);
	//CGObjPC_COSManager& instCosMgr = pPC->GetCosManager();
	//instCosMgr.ClearCosData();
	return pRes;
}