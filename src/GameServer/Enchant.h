#pragma once
#include "pch.h"

class CGObjPC;
class IGObj;
#pragma pack(push, 1)
struct SEnchantItemInfo
{
	int nSlotIndex;
	IGObj* pItem;
	BOOL bIsSet;
};
#pragma pack(pop)

//Size = 68(d)
class CEnchant
{
public:
	//pFirst probably enchancer, todo: check
	REMODEL_DECLARE_VIRTUAL_NOIMPL(WORD, SetItems(BYTE btEnchancerSlotIdx, IGObj* pTargetItem), 0);

	//Result -> 0 = unk, 1 -> destroy item, 2 -> dont destroy item
	REMODEL_DECLARE_VIRTUAL_NOIMPL(WORD, Forge(WORD& wResCode), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(void*, Consume(BOOL bDeleteMaybe), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(char*, __stdcall GetItemCodeName(IGObj* pItem), NULL);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(WORD, CheckIsValidItem(), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(WORD, MattrRelated1(), 0); 
	REMODEL_DECLARE_VIRTUAL_NOIMPL(int, AddLuckProbUp(), 0);
	//Seems like the actual func getting full success rate
	REMODEL_DECLARE_VIRTUAL_NOIMPL(int, SumSuccessRatio(), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(BYTE, CheckItemTypeUnk(), 0); //Checks IsEquip, IsWeapon, IsArmor, IsAccessory, for example.
	REMODEL_DECLARE_VIRTUAL_NOIMPL(WORD, BlessItem(WORD& wResCode), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(WORD, SetEnchantAttrToAttrAssim(IGObj* pItem, BYTE btOptSlot), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(WORD, SetEnchantMagicToAttrAssim(IGObj* pItem, BYTE btOptSlot), 0);
	REMODEL_DECLARE_VIRTUAL_NOIMPL(int, GetItemBoostRelated(), 0);
	
	//Data members
	CGObjPC* pPC;

	//remain 60 (vft + pPC)

};