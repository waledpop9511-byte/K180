#pragma once
#include "pch.h"
#include "IGObj.h"

class CInstanceItem;

//actually CGObj or smth
//CGitemEquip, CGExpendable etc
class CGItem : public IGObj
{
private:
	typedef int(__thiscall* FN_GET_STACK_COUNT)(CGItem* pItem);
	typedef void(__thiscall* FN_SET_STACK_COUNT)(CGItem* pItem, int nCount);

	static FN_GET_STACK_COUNT s_pfnGetStackCount;
	static FN_SET_STACK_COUNT s_pfnSetStackCount;
public:
	static void Setup();
	int GetStackCount();
	void SetStackCount(int nCount);
	int GetDurability();
	void SetDurability(int nValue);

	CInstanceItem* GetInstance() const;

	void WriteItemDataToMsg(void* pStreamBufferUnk, int eType);
	void WriteItemDataToMsg_COSSummoner(void* pStreamBufferUnk, int eType);
	void RefreshItemStats();


	int GetItemDegree();

	void AppendItemDataToMsg(CMsgStreamBuffer* pDestMsg);
};
