#pragma once
#include "pch.h"
#include "IGObj.h"
#include "../SilkCommonLib/RemodelUtility.h"

class CGObjChar : public IGObj
{
public:
	REMODEL_DECLARE_VIRTUAL_NOIMPL_DCTOR(CGObjChar);



	//CGObjChar (move later)
	bool RefreshHealthMana();
	void SetHealth(int nHealth);
};