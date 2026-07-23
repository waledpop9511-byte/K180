#pragma once
#include "pch.h"
#include "o_wstring.h"
#include "MemoryUtility.h"

#include <discord/discord.h>

enum class E_DISCORD_GAME_STATE
{
	LOADING = 0,
	FINISH = 1,
	SERVER_SELECTION = 2,
	CHARACTER_SELECTION = 3,
	IN_GAME = 4
};




class CDiscordManager
{
private:
	static E_DISCORD_GAME_STATE seGameState;
	static time_t stTimeStamp;

	static DWORD WINAPI UpdateThreadWorker(LPVOID lpParam);


public:
	static discord::Core* spCore;
	static discord::User stUser;



	static void Setup();
	static void UpdateGameState(E_DISCORD_GAME_STATE eNewState);
};