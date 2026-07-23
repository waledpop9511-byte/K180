#pragma once
#include "pch.h"

struct SFlagWorldRoom
{

};

#pragma pack(push, 1)
//original one
class CFlagWorldManager
{
public:
	std::list<SFlagWorldRoom*> lstRooms;
};
#pragma pack(pop)

class CMyFlagWorldMgr
{
public:
	void Initialize();
};

extern CMyFlagWorldMgr g_MyFlagWorldMgr;
//original one
extern CFlagWorldManager* g_FlagWorldMgr;