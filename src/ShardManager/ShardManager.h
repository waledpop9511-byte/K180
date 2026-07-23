#pragma once
#include "pch.h"

struct SServerCord;

#define __LST_SERVERCORDS		std::list<SServerCord*>
#define __LST_SERVERCORDS_IT	__LST_SERVERCORDS::iterator

class CShardManager
{
public:
	static void Setup();
	static bool TryGetServerCords(__LST_SERVERCORDS& result);
	static bool IsAllGameServerCordActive();
};