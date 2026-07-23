#pragma once
#include "pch.h"


class CMsgStreamBuffer;
class CGObjPC;
struct SInstantCharIconDbRecord;

class CNetMsgBuilder
{
public:
	static CMsgStreamBuffer* BuildChatItemLinkMsg(CGObjPC* pItemOwner, CMsgStreamBuffer* pItemInfoReq, CMsgStreamBuffer* pChatUpdateMsg);
	static CMsgStreamBuffer* BuildItemUpdate_StoragePC_SlotsInvActionReq(BYTE btSourceSlot, BYTE btTargetSlot, WORD wQuantity);
	static CMsgStreamBuffer* BuildItemUpdate_StorageChest_SlotsInvActionReq(BYTE btSourceSlot, BYTE btTargetSlot, WORD wQuantity, int nNpcGID);
	static CMsgStreamBuffer* BuildItemUpdate_CosInventory_SlotsInvActionReq(BYTE btSourceSlot, BYTE btTargetSlot, WORD wQuantity, int nCosGID);
	static CMsgStreamBuffer* BuildSetClothesMsg(CGObjPC* pPC, std::string strCharName, BYTE btClothID);
	static CMsgStreamBuffer* BuildSetIconMsg(CGObjPC* pPC, SInstantCharIconDbRecord stRecord);

	static void SendTopMsg(CGObjPC* pPC, std::wstring msg, BYTE eType);
	static void SendBottomMsg(CGObjPC* pPC, std::wstring msg);
	static void SendSysMsg(CGObjPC* pPC, std::wstring msg, DWORD dwColor, int nFontSize);

};