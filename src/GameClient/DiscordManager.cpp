#include "pch.h"
#include <thread>
#include "DiscordManager.h"
#include <discord/discord.h>
#include <sstream>
#include "BasicPlayerInfo.h"
#include "TextStringManager.h"
#include "o_wstring.h"
#pragma comment(lib, "discord_game_sdk.lib")

#define CLIENT_ID						911256146424250399
#define UPDATE_INTERVAL_MS				1000
#define CORE_CREATE_ATTEMPT_INTERVAL_MS	10000
#define SERVER_URL						"unitysro.net"
#define STR_LOADING_GAME				"Loading"
#define STR_SELECTING_SERVER			"Selecting Server"
#define STR_SELECTING_CHARACTER			"Selecting Character"
#define STR_PLAYING						"Playing"

discord::Core* CDiscordManager::spCore;
discord::User CDiscordManager::stUser;
E_DISCORD_GAME_STATE CDiscordManager::seGameState;
time_t CDiscordManager::stTimeStamp;

void CDiscordManager::Setup()
{
	return;

	CDiscordManager::spCore = nullptr;
	CDiscordManager::seGameState = E_DISCORD_GAME_STATE::LOADING;

	HANDLE hThread = CreateThread(NULL, 0, CDiscordManager::UpdateThreadWorker, NULL, 0, NULL);
	SetThreadPriority(hThread, THREAD_PRIORITY_BELOW_NORMAL);
	//printf("%s - Discord update thread created\n", __FUNCTION__);
}


DWORD WINAPI CDiscordManager::UpdateThreadWorker(LPVOID lpParam)
{
	discord::ClientId clientId(CLIENT_ID);


	do
	{
		discord::Result res = discord::Core::Create(clientId, DiscordCreateFlags_NoRequireDiscord, &CDiscordManager::spCore);
		if(CDiscordManager::spCore == nullptr)
		{
			//printf("%s - failed to create discord core\n", __FUNCTION__);
			std::this_thread::sleep_for(std::chrono::milliseconds(CORE_CREATE_ATTEMPT_INTERVAL_MS));
		}

	} while (CDiscordManager::spCore == nullptr);

	CDiscordManager::spCore->SetLogHook(discord::LogLevel::Debug, [](discord::LogLevel level, const char* szMsg)
		{
			printf("%s - %s\n", __FUNCTION__, szMsg);
		});

	CDiscordManager::spCore->UserManager().OnCurrentUserUpdate.Connect(
		[]()
		{
			auto res = CDiscordManager::spCore->UserManager().GetCurrentUser(&CDiscordManager::stUser);

			if (res == discord::Result::Ok)
			{
				//printf("%s - connected, username %s\n", __FUNCTION__, CDiscordManager::stUser.GetUsername());

				CDiscordManager::UpdateGameState(E_DISCORD_GAME_STATE::LOADING);
			}
		});

	while (true)
	{
		CDiscordManager::spCore->RunCallbacks();
		std::this_thread::sleep_for(std::chrono::milliseconds(UPDATE_INTERVAL_MS));
	}

	return 0;
}

void CDiscordManager::UpdateGameState(E_DISCORD_GAME_STATE eNewGameState)
{
	return;

	printf("UpdateGameState, spCore = 0x%x\n", CDiscordManager::spCore);

	if (CDiscordManager::spCore == nullptr)
		return;

	discord::Activity activity = { };

	activity.SetType(discord::ActivityType::Playing);
	activity.GetAssets().SetSmallImage("logo_small");
	activity.GetAssets().SetSmallText(SERVER_URL);
	activity.GetAssets().SetLargeText(SERVER_URL);


	switch (eNewGameState)
	{
	case E_DISCORD_GAME_STATE::LOADING:
		activity.SetState(STR_LOADING_GAME);
		activity.GetAssets().SetLargeImage("logo");
		activity.GetAssets().SetLargeText(SERVER_URL);

		break;

	case E_DISCORD_GAME_STATE::SERVER_SELECTION:
		activity.SetState(STR_SELECTING_SERVER);
		activity.GetAssets().SetLargeImage("logo");
		activity.GetAssets().SetLargeText(SERVER_URL);
		break;

	case E_DISCORD_GAME_STATE::CHARACTER_SELECTION:
		activity.SetState(STR_SELECTING_CHARACTER);
		activity.GetAssets().SetLargeImage("logo");
		activity.GetAssets().SetLargeText(SERVER_URL);
		break;
	case E_DISCORD_GAME_STATE::IN_GAME:
		activity.SetState(STR_PLAYING);
		activity.GetAssets().SetLargeImage("logo");
		activity.GetAssets().SetLargeText(SERVER_URL);

		
		CBasicPlayerInfo::Update();

		std::stringstream ss;
		ss 
			<< std::string(CBasicPlayerInfo::strName.begin(), CBasicPlayerInfo::strName.end()).c_str() 
			<< " Lv. " << (int)CBasicPlayerInfo::btLevel;
	
		std::string tmpGuildName(CBasicPlayerInfo::strGuildName.begin(), CBasicPlayerInfo::strGuildName.end());

		if (CBasicPlayerInfo::strGuildName.length() > 0)
			ss << " [" << std::string(CBasicPlayerInfo::strGuildName.begin(), CBasicPlayerInfo::strGuildName.end()).c_str() << "]";

		activity.SetDetails(ss.str().c_str());

		std::stringstream statess;
		statess << std::string(CBasicPlayerInfo::strJobType.begin(), CBasicPlayerInfo::strJobType.end());

		//===================================================================================================
		if (CBasicPlayerInfo::btJobType == 4) //if player is on job his region info should be hidden.
		{
			int nRegionID = CBasicPlayerInfo::shRegionID;
			std::stringstream tmpss;
			tmpss << nRegionID;

			std::string tmpA(tmpss.str().c_str());
			std::wstring strRegionIdW(tmpA.begin(), tmpA.end());

			auto strRegionName = g_pTextStrMgr->GetStringByName(o_wstring(strRegionIdW.c_str()));
			std::wstring strTmpRegionName(strRegionName.c_str());

			statess << " [" << std::string(strTmpRegionName.begin(), strTmpRegionName.end()) << "]";
		}

		//===================================================================================================

		std::string strFinalState(statess.str().c_str());

		activity.SetState(strFinalState.c_str());
		activity.GetTimestamps().SetStart(CDiscordManager::stTimeStamp);

		break;
	}

	CDiscordManager::spCore->ActivityManager().UpdateActivity(activity, [](discord::Result result)
		{
			if (result != discord::Result::Ok)
			{
				printf("%s - failed to update activity\n", __FUNCTION__);
			}
		});

	printf("Activity updated\n");

	if (CDiscordManager::seGameState != E_DISCORD_GAME_STATE::IN_GAME && eNewGameState == E_DISCORD_GAME_STATE::IN_GAME)
	{
		CDiscordManager::stTimeStamp = time(nullptr);
	}
	CDiscordManager::seGameState = eNewGameState;

	
}