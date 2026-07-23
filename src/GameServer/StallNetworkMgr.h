#pragma once
#include "pch.h"

class CMsgStreamBuffer;

struct SStallNetItemSaleData
{
	int nSaleID;
	std::string strSellerName;
	BYTE btUnk; //idk...
	WORD wQuantity;
	BYTE btLevel;
	DWORD64 qwPrice;
	DWORD64 qwMaybeTime;


	//Additional, needed for stallnet to operate
	int nSellerCharID;
	BYTE btSellerItemSlotIdx;
	BYTE btSellerStallSlotIdx;
	DWORD64 nUniqueItemID; //used as saleid

};

struct STypeID;
class CGObjPC;

#define __STALL_NET_MGR_ITEM_SALE_DATA_LST		std::list<SStallNetItemSaleData>
#define __STALL_NET_MGR_ITEM_SALE_DATA_LST_IT	__STALL_NET_MGR_ITEM_SALE_DATA_LST::iterator

class CStallNetworkMgr
{
private:
	__STALL_NET_MGR_ITEM_SALE_DATA_LST m_lstSaleData;
	int m_nLastSaleID;

public:
	void Initialize();

	//true -> block, handled
	//false -> ?
	bool HandleMsg(CMsgStreamBuffer* pMsg);

	bool TryGetSaleData(SStallNetItemSaleData& result, int nSaleID);
	void AddSaleData(SStallNetItemSaleData& data);

	void RemoveSaleDataBySellerCharID(int nCharID);

	//todo: pages, categories etc
	__STALL_NET_MGR_ITEM_SALE_DATA_LST GetSales(STypeID tid, BYTE degree);

	void BuyItem(CGObjPC* pBuyer, CGObjPC* pSeller, BYTE btStallSlotIdx, long long qwPrice);
	void CleanupSales();
};

extern CStallNetworkMgr g_StallNetworkMgr;