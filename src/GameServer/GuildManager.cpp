#include "pch.h"
#include "GuildManager.h"

CGuild* CGuildManager::GetGuild(int nGuildID) const
{
	return reinterpret_cast<CGuild* (__thiscall*)(CGuildManager*, int)>(0x00411600)(g_pGuildManager, nGuildID);
}