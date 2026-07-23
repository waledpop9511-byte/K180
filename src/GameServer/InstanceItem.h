#pragma once
#include "pch.h"

#pragma pack(push, 1)
union SItemMagParam
{
	unsigned long long lParam;

	struct
	{
		int nParamType;
		int nParamValue;
	};
};
#pragma pack(pop)

class CRefObjItem;

class CInstanceItem
{
public:
	long long GetItemID64();
	BYTE GetPlus();
	void SetPlus(BYTE btValue);

	BYTE GetMagParamCount() const;
	void SetMagParamCount(BYTE btValue);
	SItemMagParam* GetMagParams() const;
	bool CanAddMagParam() const;
	bool AddMagParam(int nType, int nValue);
	void ResetMagParams();

	CRefObjItem* GetRefObj() const;
};