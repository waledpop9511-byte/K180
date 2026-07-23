#pragma once
#include "pch.h"

class CDbConnection;
class CMiscDBSet;
class CDbTriggerActionDBSet;

class CDbMgr
{
private:
	static CDbConnection* s_pAddonDbConnection;
	static CMiscDBSet* s_pMiscDbSet;
	static CDbTriggerActionDBSet* s_pDbTriggerActionDbSet;

public:
	static bool Initialize();
	static CDbConnection* GetAddonDbConnection();
	static CMiscDBSet* GetMiscDbSet();
	static CDbTriggerActionDBSet* GetDbTriggerActionDbSet();
};