#pragma once
#include "pch.h"

class CGItem;
class CGObjPC;

//size 0x20
#pragma pack(push, 1)
struct SFleaMarketSlot
{
public:
	char pad_0000[8]; //0x0000
	WORD wSellerInvSlotIdx; //0x0008
	WORD wQuantity; //0x000A
	char pad_000C[4]; //0x000C
	DWORD64 qwPrice; //0x0010
	CGItem* pItem; //0x0018
	DWORD nStoreBuyPrice; //0x001C
	 //Size: 0x0020

public:
	bool IsUsed() const
	{
		return this->GetSellerInvSlotIndex() != 255;
	}

	DWORD64 GetPrice() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x10, DWORD64);
	}

	CGItem* GetItem() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x18, CGItem*);
	}

	DWORD GetStoreBuyPrice() const //not sure
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x1C, DWORD);
	}

	WORD GetQuantity() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0xA, WORD);
	}

	WORD GetSellerInvSlotIndex() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x8, WORD);
	}

	void Dump()
	{
		LOG_WRITE(LOG_WARNING, "IsUsed %s Price %llu Item = 0x%x, Store price = %d, Quantity %d, Seller inv slot %d",
			this->IsUsed() ? "yes" : "no", this->GetPrice(), this->GetItem(), this->GetStoreBuyPrice(), this->GetQuantity(), this->GetSellerInvSlotIndex()
		);
	}
};
#pragma pack(pop)

class CFleaMarket
{
public:
	char pad[0x50];
	SFleaMarketSlot arrSlots[10];

	int GetOwnerGID() const;
	bool IsOpen() const;
};