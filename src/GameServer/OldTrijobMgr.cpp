#include "pch.h"
#include "OldTrijobMgr.h"
#include "IGObj.h"
#include "GObjPC.h"
#include "GStorage.h"
#include "GItem.h"
#include "STypeID.h"
#include "DbMgr.h"
#include "ShardDBSet.h"
#include "MsgStreamBuffer.h"

#include "../SilkCommonLib/DbConnection.h"
#include "../SilkCommonLib/DbRowReader.h"

#define MSGID_OLD_TRIJOB_INFO		0x5010

COldTrijobMgr g_OldTrijobMgr;
static float s_fltZero = 0.0f;

class CInstanceCharTrijob
{
public:
	void SetJobType(BYTE btType) { MEMUTIL_WRITE_BY_PTR_OFFSET(this, 0x1C, BYTE, btType); }
};

#define	__OLD_TRIJOB_EQUIP_ANY_SUIT_PATCH_OFFSET			0x00529805
#define __OLD_TRIJOB_DISABLE_ALIAS_REQUIREMENT_PATCH_OFFSET	0x00529828
#define __OLD_TRIJOB_TRIJOB_MGR_GET_JOB_TYPE_OFFSET			0x0060E040

COldTrijobMgr::FN_CObjPC_TrijobMgr_GetJobType COldTrijobMgr::s_pfnCGObjPC_TrijobMgr_GetJobType;


BYTE __stdcall MyCGObjPC_TrijobMgr_GetJobType()
{
	class CTrijobMgr
	{
	public:
		CGObjPC* pPC;
		CInstanceCharTrijob* pInstanceTrijob; //CDBRecord...
		int unk;
	};

	CTrijobMgr* pTrijobMgr = NULL;
	__asm mov pTrijobMgr, esi;

	CGObjPC* pPC = pTrijobMgr->pPC;
	g_OldTrijobMgr.InsertDbJobData(pPC->GetDBID());

	return pPC->GetJobState();
}


typedef double(__thiscall* FN_CGObjPC_TeleportTo)(CGObjPC* pPC, SWorldID world, STeleportPos pos, BYTE flag);
FN_CGObjPC_TeleportTo pfnCGObjPC_TeleportTo;



double __fastcall MyCGObjPC_TeleportTo(CGObjPC* pPC, void* /* dummy edx */, SWorldID world, STeleportPos pos, BYTE flag)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
	//from itemuse related fn... 
	if (dwRetAddr == 0x4E764C)
	{
		//here mby need to add check what item was used last... not hard u kno
		SPosInfo posInfo;
		pPC->GetPosInfo(posInfo);

		pos.wRegionID = pos.wRegionID;
		pos.fltX = posInfo.fltX;
		pos.fltY = posInfo.fltY;
		pos.fltZ = posInfo.fltZ;
	}

	LOG_WRITE(LOG_WARNING, "[ret 0x%x] Teleporting [%s] to world 0x%x to %d %f %f %f flag %d",
		dwRetAddr,
		pPC->GetCharName(), world.dwWorldID,
		pos.wRegionID, pos.fltX, pos.fltY, pos.fltZ,
		flag);

	return pfnCGObjPC_TeleportTo(pPC, world, pos, flag);
}

void COldTrijobMgr::Initialize()
{
	//test code
	pfnCGObjPC_TeleportTo = reinterpret_cast<FN_CGObjPC_TeleportTo>(0x004DF590);
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)pfnCGObjPC_TeleportTo, MyCGObjPC_TeleportTo);
	DetourTransactionCommit();


	this->AllowEquipAnyJobSuit();

#ifdef __OLD_TRIJOB_NO_ALIAS_SYSTEM
	this->DisableAliasRequirement();
#endif

#ifdef __OLD_TRIJOB_DISABLE_EQUIP_TIMER
	this->DisableEquipTimer();
#endif

	s_pfnCGObjPC_TrijobMgr_GetJobType = reinterpret_cast<FN_CObjPC_TrijobMgr_GetJobType>(
		__OLD_TRIJOB_TRIJOB_MGR_GET_JOB_TYPE_OFFSET
		);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCGObjPC_TrijobMgr_GetJobType, MyCGObjPC_TrijobMgr_GetJobType);
	DetourTransactionCommit();

	//Allow set job name @ npc
	//MEMUTIL_WRITE_VALUE(BYTE, 0x00512808, MEMUTIL_ASM_OPCODE_SHORT_JUMP);
	//MEMUTIL_WRITE_VALUE(BYTE, 0x005123AE, MEMUTIL_ASM_OPCODE_SHORT_JUMP);

	MEMUTIL_WRITE_VALUE(BYTE, 0x00512806, MEMUTIL_ASM_OPCODE_SHORT_JUMP);

}

void COldTrijobMgr::AllowEquipAnyJobSuit()
{
	MEMUTIL_WRITE_VALUE(BYTE, __OLD_TRIJOB_EQUIP_ANY_SUIT_PATCH_OFFSET, MEMUTIL_ASM_OPCODE_SHORT_JUMP);
}

void COldTrijobMgr::DisableAliasRequirement()
{
	MEMUTIL_WRITE_VALUE(BYTE, __OLD_TRIJOB_DISABLE_ALIAS_REQUIREMENT_PATCH_OFFSET, MEMUTIL_ASM_OPCODE_SHORT_JUMP);
}

void COldTrijobMgr::DisableEquipTimer()
{
#define ADHOC_PATCH_OFFSET (0x004E0C86 + 2)
	MEMUTIL_WRITE_VALUE(float*, ADHOC_PATCH_OFFSET, &s_fltZero);
}

void COldTrijobMgr::InsertDbJobData(int nCharID)
{
	CShardDBSet* pDbSet = CDbMgr::GetShardDbSet();
	char szQuery[128] = { 0 };

	sprintf(szQuery, "_InsertCharTrijobSafeTradeData %d, 0, 0", nCharID);
	pDbSet->TryExecNonQuery(szQuery);
}

bool COldTrijobMgr::TryGetOldCharTrijobData(TBL_OldTrijob& result, int nCharID)
{
	CDbConnection* pConn = CDbMgr::GetShardDbConnection();

	CDbRowReader reader;
	pConn->ExecuteReader(
		reader,
		"SELECT CharID, " \
		"JobLvl_Trader, Trader_Exp, Trader_Contribution, Trader_Reward,"	 \
		"JobLvl_Robber, Robber_Exp, Robber_Contribution, Robber_Reward,"	 \
		"JobLvl_Hunter, Hunter_Exp, Hunter_Contribution, Hunter_Reward "	 \
		"FROM _OldTrijob WHERE CharID = %d", nCharID
	);

	if (reader.FetchNext())
	{
		result.CharID = reader.Read<int>();

		result.JobLvl_Trader = reader.Read<BYTE>();
		result.Trader_Exp = reader.Read<int>();
		result.Trader_Contribution = reader.Read<int>();
		result.Trader_Reward = reader.Read<int>();

		result.JobLvl_Robber = reader.Read<BYTE>();
		result.Robber_Exp = reader.Read<int>();
		result.Robber_Contribution = reader.Read<int>();
		result.Robber_Reward = reader.Read<int>();

		result.JobLvl_Hunter = reader.Read<BYTE>();
		result.Hunter_Exp = reader.Read<int>();
		result.Hunter_Contribution = reader.Read<int>();
		result.Hunter_Reward = reader.Read<int>();

		reader.Close();
		return true;
	}

	reader.Close();
	return false;
}

bool COldTrijobMgr::TryGetCharTrijobData(TBL_CharTrijob& result, int nCharID)
{
	CDbConnection* pConn = CDbMgr::GetShardDbConnection();

	CDbRowReader reader;
	pConn->ExecuteReader(
		reader, 
		"SELECT JobType, Level, Exp, Contribution, Reward FROM _CharTrijob WHERE CharID=%d",
		nCharID
	);

	if (reader.FetchNext())
	{
		result.CharID = nCharID;
		result.JobType = reader.Read<int>();
		result.Level = reader.Read<BYTE>();
		result.Exp = reader.Read<int>();
		result.Contribution = reader.Read<int>();
		result.Reward = reader.Read<int>();
		reader.Close();
		return true;
	}

	reader.Close();
	return false;
}

void COldTrijobMgr::UpdateOldTrijobData(int nCharID)
{
	CShardDBSet* pDbSet = CDbMgr::GetShardDbSet();
	char szQuery[256] = { 0 };
	sprintf(szQuery, "EXEC __SaveCurTrijobToOldTrijobData %d", nCharID);
	pDbSet->TryExecNonQuery(szQuery);
}

void COldTrijobMgr::RestoreOldTrijobDataToCurrentTrijobData(int nCharID, BYTE btJobType)
{
	CShardDBSet* pDbSet = CDbMgr::GetShardDbSet();
	char szQuery[256] = { 0 };
	sprintf(szQuery, "EXEC __RestoreOldTrijobToCurrentTrijobData %d, %d", nCharID, btJobType);
	pDbSet->TryExecNonQuery(szQuery);
}

void COldTrijobMgr::SendJobExpInfoMsg(CGObjPC* pPC)
{
	CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(MSGID_FILTER_OR_GS_TO_CLIENT);
	pMsg->Write<int>(E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE_DK::OLD_TRIJOB_INFO_ON_SPAWN);

	TBL_OldTrijob trijobData;
	this->TryGetOldCharTrijobData(trijobData, pPC->GetDBID());

	//test db read
	LOG_WRITE(LOG_WARNING, "Get trijob data exp %d %d %d",
		trijobData.Trader_Exp, trijobData.Robber_Exp, trijobData.Hunter_Exp);

	pMsg->Write(&trijobData, sizeof(TBL_OldTrijob));
	pPC->SendMsgToPeer(pMsg);
	LOG_WRITE(LOG_WARNING, "%s completed", __FUNCTION__);
}

void COldTrijobMgr::SendJobModeChangeMsg(CGObjPC* pPC, BYTE btMode)
{
	CMsgStreamBuffer* pMsg = pPC->AllocMsgForPeer(MSGID_FILTER_OR_GS_TO_CLIENT);
	pMsg->Write<int>(E_FILTER_OR_GS_TO_CLIENT_MSG_TYPE_DK::OLD_TRIJOB_SET_JOBMODE);
	pMsg->Write<BYTE>(btMode);
	pPC->SendMsgToPeer(pMsg);
}

void COldTrijobMgr::HandleItemMoveMsg(CGObjPC* pPC, CMsgStreamBuffer* pMsg)
{
#define ADHOC_EXTRA_SLOT_IDX 8

	BYTE btSrcSlot = pMsg->Read<BYTE>();
	BYTE btDestSlot = pMsg->Read<BYTE>();
	WORD wQuantity = pMsg->Read<WORD>();

	//Job suit slot
	if (btSrcSlot == ADHOC_EXTRA_SLOT_IDX || btDestSlot == ADHOC_EXTRA_SLOT_IDX)
	{
		CGStorage* pStorage = pPC->GetStorage(E_STORAGE_TYPE::PC_STORAGE);
		CGItem* pItem = (CGItem*)CGStorage::GetItemAtSlot(pStorage, btSrcSlot);
		if (pItem != NULL)
		{
			//CGItem* pItemAtDestSlot = (CGItem*) CGStorage::GetItemAtSlot(pStorage, btDestSlot);

			STypeID tid(pItem->GetTypeID());

			if (tid.GetFirstGroup() == 3 && tid.GetSecondGroup() == 1 && tid.GetThirdGroup() == 7)
			{
				BYTE btJobType = 0;


				if (tid.GetFourthGroup() == 1) { btJobType = 1; }		//trader
				else if (tid.GetFourthGroup() == 2) { btJobType = 2; }	//robber
				else if (tid.GetFourthGroup() == 3) { btJobType = 3; }	//hunter

				if (btSrcSlot == ADHOC_EXTRA_SLOT_IDX)
					btJobType = 0;

				//Save current (old) job data from _CharTrijob -> _OldTrijob
				g_OldTrijobMgr.UpdateOldTrijobData(pPC->GetDBID());

				char szQuery[256] = { 0 };
				sprintf(szQuery, "UPDATE _CharTrijob SET JobType = %d WHERE CharID = %d",
					btJobType, pPC->GetDBID()
				);

				CShardDBSet* pDbSet = CDbMgr::GetShardDbSet();
				pDbSet->TryExecNonQuery(szQuery);
				LOG_WRITE(LOG_WARNING, "Force update job state to %d", btJobType);

				g_OldTrijobMgr.RestoreOldTrijobDataToCurrentTrijobData(pPC->GetDBID(), btJobType);
				LOG_WRITE(LOG_WARNING, "Restored old trijob data");

				g_OldTrijobMgr.SendJobModeChangeMsg(pPC, btJobType);
				LOG_WRITE(LOG_WARNING, "Sent change job mode req to client");

				//meh temporal, only if no-alias system applied (CharName = Alias)
#if 0
				sprintf(szQuery, "UPDATE _Char SET NickName16 = '%s' WHERE CharName16 = '%s'",
					pPC->GetCharName(),
					pPC->GetCharName()
				);
				pDbSet->TryExecNonQuery(szQuery);
#endif

			}
		}
	}
}