#pragma once
#include "pch.h"


#define g_pGuildManager (*(CGuildManager**)0xD6A994)

class CGuild;

class CGuildManager
{
public:
	CGuild* GetGuild(int nGuildID) const;
};