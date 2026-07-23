#include "pch.h"
#include "HwidManager.h"
#include <sstream>
#include "RegistryManager.h"
#include "MsgStreamBuffer.h"
#include "NetCustoms.h"
#include "VMProtectSDK.h"
#include "ProtectionMgr.h"

#include "MD5.h"
#pragma comment(lib, "VMProtectSDK32.lib")

std::random_device CHwidManager::s_rndDevice;
std::mt19937 CHwidManager::s_rndMt;


//extern
SHwidCharData g_stHwidCharData;

#define HWID_LEN_FIXTURE_SIZE		58
#define HWID_REG_SUB_KEY_NAME		L"SOFTWARE\\Microsoft\\.NETFramework"
#define HWID_REG_VALUE_NAME			L"DbgLdrSetDataFX"
#define HWID_STR_MAX_LEN			1024


#define HWID_SEED_1					518711858
#define HWID_SEED_2					961875990
#define HWID_SEED_3					782053655

const int nDllVer = 100;

void CHwidManager::Initialize()
{
	s_rndMt = std::mt19937(s_rndDevice());
	ZeroMemory(&g_stHwidCharData, sizeof(SHwidCharData));
}

BYTE CHwidManager::GetRandomByte(BYTE btMin, BYTE btMax)
{
	std::uniform_real_distribution<double> rngDist(btMin, btMax);
	return (BYTE)rngDist(s_rndMt);
}

bool CHwidManager::Exec()
{
	std::srand(GetTickCount());

	//Get buffer required to store VMProtect generated HWID.
	int nSize = VMProtectGetCurrentHWID(NULL, 0);
	char* szHwidBuf = new char[nSize];
	//Read the actual VMProtect generated HWID into buffer.
	VMProtectGetCurrentHWID(szHwidBuf, nSize);

	std::string strTmpHwid(szHwidBuf);

	for (int i = 0; i < HWID_LEN_FIXTURE_SIZE - nSize; i++)
		strTmpHwid.append("1");

	auto pRegMgr = new CRegistryManager();

	std::wstring wstrRegSubKeyNameDec = VMProtectDecryptStringW(HWID_REG_SUB_KEY_NAME);
	std::wstring wstrRegValueNameDec = VMProtectDecryptStringW(HWID_REG_VALUE_NAME);

	wchar_t wszCurSavedHwidBuf[HWID_STR_MAX_LEN];
	ZeroMemory(&wszCurSavedHwidBuf, HWID_STR_MAX_LEN * 2);

	std::wstring wstrHwidDec = VMProtectDecryptStringW(std::wstring(strTmpHwid.begin(), strTmpHwid.end()).c_str());

	bool bRead = pRegMgr->Read(HKEY_LOCAL_MACHINE, wstrRegSubKeyNameDec, wstrRegValueNameDec, wszCurSavedHwidBuf, HWID_STR_MAX_LEN);

	if (bRead)
	{
		std::wstring tmpw(wszCurSavedHwidBuf);
		strTmpHwid = std::string(tmpw.begin(), tmpw.end());
		wstrHwidDec = tmpw;
	}

	//If reading saved HWID string failed, we need to write it.
	if (!bRead || wcslen(wszCurSavedHwidBuf) == 0)
	{
		wchar_t* pwszHwid = const_cast<wchar_t*>(wstrHwidDec.c_str());
		LPVOID lpHwid = reinterpret_cast<LPVOID>(pwszHwid);

		bool bWritten = pRegMgr->Write(
			HKEY_LOCAL_MACHINE, wstrRegSubKeyNameDec, wstrRegValueNameDec, REG_SZ,
			lpHwid, (wcslen(pwszHwid) * sizeof(wchar_t)) + sizeof(wchar_t) //logical length * sizeof(elem) + sizeof(null terminator char)
		);


		if (!bWritten)
		{
			std::string wstrErrText = VMProtectDecryptStringA("Error occoured while initializing the client. Please run the game or bots as Administrator.");
			std::string wstrErrCaption = VMProtectDecryptStringA("Error");
			MessageBoxA(0, wstrErrText.c_str(), wstrErrCaption.c_str(), MB_OK);

			delete pRegMgr;
			return false;
		}
	}

	delete pRegMgr;


	
	auto pMsg = new CMsgStreamBuffer(std::stoi(VMProtectDecryptStringA("20489")));
	pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::HWID_INFO);

	/*
	int nSeed1 = HWID_SEED_1;
	int nSeed2 = HWID_SEED_2;
	int nSeed3 = HWID_SEED_3;
	*/

	int nSeed1 = HWID_SEED_1;

	int nFakeLen = strTmpHwid.length() + 17383;
	pMsg->Write<WORD>(nFakeLen);

	for (int i = 0; i < strTmpHwid.length(); i++)
	{
		//TODO: Write hwid here
		pMsg->Write<WORD>(wstrHwidDec[i]);
		nSeed1 += (wstrHwidDec[i] * 2);
	}


	//Append char data / md5 
	std::stringstream ssDynHwidInfo;
	ssDynHwidInfo
		//<< std::to_string(g_stHwidCharData.dwServerTime)
		<< std::to_string(g_stHwidCharData.dwRefObjID)
		<< std::to_string(g_stHwidCharData.btScale)
		<< std::to_string(g_stHwidCharData.btCurLevel)
		<< std::to_string(g_stHwidCharData.btMaxLevel)
		<< std::to_string(g_stHwidCharData.qwExpOffset)
		<< std::to_string(g_stHwidCharData.dwSExpOffset)
		<< std::to_string(g_stHwidCharData.qwGold)
		<< std::to_string(g_stHwidCharData.dwSkillPoint)
		<< std::to_string(g_stHwidCharData.wRemainStatPoint)
		<< std::to_string(g_stHwidCharData.btRemainHwanCount)
		<< std::to_string(g_stHwidCharData.dwGatheredExpPoint);
		//<< std::to_string(g_stHwidCharData.dwHealth)
		//<< std::to_string(g_stHwidCharData.dwMana)
		//<< std::to_string(g_stHwidCharData.btAutoInvestExp)
		//<< std::to_string(g_stHwidCharData.btDailyPK)
		//<< std::to_string(g_stHwidCharData.wTotalPK)
		//<< std::to_string(g_stHwidCharData.dwPkPenaltyPoint);
		//<< std::to_string(g_stHwidCharData.btHwanLevel);
		//<< std::to_string(g_stHwidCharData.btFreePvpMode)
		//<< std::to_string(g_stHwidCharData.btInvSize)
		//<< std::to_string(g_stHwidCharData.btInvItemCount);

	std::string strDynInfoHash = md5(ssDynHwidInfo.str().c_str());
	pMsg->WriteStringA(strDynInfoHash);

	//External tool detection
	bool bIsExternalTool = CProtectionMgr::CheckIsPlayerUsingExternalTool();

	pMsg->Write<bool>(bIsExternalTool);

	std::stringstream ssExtTool;
	
	ssExtTool
		<< std::to_string(bIsExternalTool)
		<< std::to_string((int)tolower(ssDynHwidInfo.str().c_str()[14]));

	//printf("my str for ext tool %s\n", ssExtTool.str().c_str());

	std::string strExtToolHash = md5(ssExtTool.str().c_str());
	pMsg->WriteStringA(strExtToolHash);


	//printf("my hash for ext tool = %s\n", strExtToolHash.c_str());

	for (int i = 0; i < 36; i++)
		pMsg->Write<BYTE>(GetRandomByte(0, 254));

	

	pMsg->Write<int>(nDllVer);

	for (int i = 0; i < 36; i++)
		pMsg->Write<BYTE>(GetRandomByte(0, 254));
		
	pMsg->Send();
	
	//printf("hwid packet sent\n");
	return true;
}