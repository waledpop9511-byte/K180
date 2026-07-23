#pragma once
#include "pch.h"

struct SEnchantItemInfo;
class CGObjPC;

class CAlchemyMisc
{
public:
	static SEnchantItemInfo& GetEnchantItemInfo(CGObjPC* pPC, int nIndex);
};