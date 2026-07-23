#include "pch.h"
#include "Library.h"
#include "../SilkCommonLib/MemoryUtility.h"
#include "../SilkCommonLib/RemodelUtility.h"
#include "VMProtectSDK.h"
#include <Shlwapi.h>
#include <list>
#pragma comment(lib, "shlwapi.lib")

//#define ENABLE_DEBUG_CONSOLE /** Enable when use for MPack Injected only **/
#define __ENABLE_NEW_PK2_UPDATE_15_01_2023__

class IFileManager;

typedef HMODULE(__stdcall* FN_LOADLIBRARYA)(const char* szLibName);
typedef int(__stdcall* FN_GFXDllCreateObject)(int mode, IFileManager** ppObject, int version);
typedef BOOL(__thiscall* FN_READ_FILE)(IFileManager* pSelf, HANDLE hFile, char* lpBuffer, int nNumberOfBytesToRead, unsigned long* lpNumberOfBytesRead);
typedef BOOL(__thiscall* FN_WRITE_FILE)(IFileManager* pSelf, HANDLE hFile, const char* lpBuffer, int nNumberOfBytesToWrite, unsigned long* lpNumberOfBytesWritten);
typedef int(__thiscall* FN_FILE_NAME_FROM_HANDLE)(IFileManager* pSelf, HANDLE hFile, char* dest, size_t count);

#define __LST_NON_ENC_FILE_NAMES			std::list<const char*>
#define __LST_NON_ENC_FILE_NAMES_IT			__LST_NON_ENC_FILE_NAMES::iterator
#define __LST_ENC_TXT_FILE_NAMES			std::list<const char*>
#define __LST_ENC_TXT_FILE_NAMES_IT			__LST_ENC_TXT_FILE_NAMES::iterator
#define __LST_NON_ENC_FOLDER_NAMES			std::list<const char*>
#define __LST_NON_ENC_FOLDER_NAMES_IT		__LST_NON_ENC_FOLDER_NAMES::iterator

__LST_NON_ENC_FILE_NAMES lstNonEncFileNames;
__LST_ENC_TXT_FILE_NAMES lstEncTxtFileNames;
__LST_NON_ENC_FOLDER_NAMES lstNonEncFolderNames;

FN_LOADLIBRARYA pfnLoadLibraryA = NULL;
FN_READ_FILE pfnGFXLib_CPFileManager_ReadFile = NULL;
FN_WRITE_FILE pfnGFXLib_CPFileManager_WriteFile = NULL;
FN_FILE_NAME_FROM_HANDLE pfnCGFXLib_CPFileManager_FileNameFromHandle = NULL;

//Must be unique per server
BYTE btXorKey = 0x51;

void hexdump(void* ptr, int buflen) {
	unsigned char* buf = (unsigned char*)ptr;
	int i, j;
	for (i = 0; i < buflen; i += 16) {
		printf("%06x: ", i);
		for (j = 0; j < 16; j++)
			if (i + j < buflen)
				printf("%02x ", buf[i + j]);
			else
				printf("   ");
		printf(" ");
		for (j = 0; j < 16; j++)
			if (i + j < buflen)
				printf("%c", isprint(buf[i + j]) ? buf[i + j] : '.');
		printf("\n");
	}
}


bool IsFileEnc(IFileManager* pFM, HANDLE hFile)
{
	bool bIsEncrypted = true;
	char szFileNameBuf[512] = { 0 };
	pfnCGFXLib_CPFileManager_FileNameFromHandle(pFM, hFile, &szFileNameBuf[0], 512);

	__LST_NON_ENC_FOLDER_NAMES_IT itExclFolder = lstNonEncFolderNames.begin();

	std::string strFullPath(szFileNameBuf);
	for (; itExclFolder != lstNonEncFolderNames.end(); itExclFolder++)
	{
		//search folder name..
		std::string dummy(*itExclFolder);
		if (strFullPath.rfind(dummy, 0) == 0)
			return bIsEncrypted = false;
	}

	char* szExt = PathFindExtensionA(szFileNameBuf);

	__LST_NON_ENC_FILE_NAMES_IT it = lstNonEncFileNames.begin();
	for (; it != lstNonEncFileNames.end(); it++)
	{
		if (strcmp(*it, szFileNameBuf) == 0)
		{
			bIsEncrypted = false;
			break;
		}
	}

	if (szExt != NULL && szExt[0] != '\0')
	{
		if (strcmp(szExt, ".txt") == 0 || strcmp(szExt, ".TXT") == 0 || strcmp(szExt, ".T") == 0 || strcmp(szExt, ".t") == 0)
		{
#ifdef __ENABLE_NEW_PK2_UPDATE_15_01_2023__

			bool bForceEnc = false;

			__LST_ENC_TXT_FILE_NAMES_IT it = lstEncTxtFileNames.begin();
			for (; it != lstEncTxtFileNames.end(); it++)
			{
				if (strcmp(*it, szFileNameBuf) == 0)
				{
					bForceEnc = true;
					break;
				}
			}

#endif
			//printf("txt -> %s\n", szFileNameBuf);
			bIsEncrypted = false;
#ifdef __ENABLE_NEW_PK2_UPDATE_15_01_2023__
			if (bForceEnc)
				bIsEncrypted = true;
#endif
		}

	}

#ifdef ENABLE_DEBUG_CONSOLE
	printf("FileName %s, encrypted = %s\n", szFileNameBuf, bIsEncrypted ? "yes" : "no");
#endif

	return bIsEncrypted;
}

//TODO: Add basically any enc u want here
void DecryptBuffer(char* lpBuffer, int nLen)
{
	//VMProtectBeginUltra(__FUNCTION__);

	for (int i = 0; i < nLen; i++)
		lpBuffer[i] = (lpBuffer[i] ^ btXorKey);

	//VMProtectEnd();
}

//TODO: Add basically any enc u want here
void EncryptBuffer(const char* lpSrc, char* lpDest, int nLen)
{
	//VMProtectBeginUltra(__FUNCTION__);

	for (int i = 0; i < nLen; i++)
		lpDest[i] = (btXorKey ^ lpSrc[i]);

	//VMProtectEnd();
}

BOOL __fastcall MyGFXLib_CPFileManager_ReadFile(IFileManager* pSelf, void* /* dummy edx */, HANDLE hFile, char* lpBuffer, int nNumberOfBytesToRead, unsigned long* lpNumberOfBytesRead)
{
	//VMProtectBeginUltra(__FUNCTION__);

	BOOL bResult = pfnGFXLib_CPFileManager_ReadFile(pSelf, hFile, lpBuffer, nNumberOfBytesToRead, lpNumberOfBytesRead);
	if (IsFileEnc(pSelf, hFile))
		DecryptBuffer(lpBuffer, *lpNumberOfBytesRead);

	//VMProtectEnd();

	return bResult;
}

BOOL __fastcall MyGFXLib_CPFileManager_WriteFile(IFileManager* pSelf, void* /* dummy edx */, HANDLE hFile, const char* lpBuffer, int nNumberOfBytesToWrite, unsigned long* lpNumberOfBytesWritten)
{
	//VMProtectBeginUltra(__FUNCTION__);

	BOOL bResult = FALSE;

	if (IsFileEnc(pSelf, hFile))
	{
		char* lpNewBuffer = new char[nNumberOfBytesToWrite];
		EncryptBuffer(lpBuffer, lpNewBuffer, nNumberOfBytesToWrite);

		bResult = pfnGFXLib_CPFileManager_WriteFile(pSelf, hFile, lpNewBuffer, nNumberOfBytesToWrite, lpNumberOfBytesWritten);
		delete[] lpNewBuffer;
	}
	else
	{
		bResult = pfnGFXLib_CPFileManager_WriteFile(pSelf, hFile, lpBuffer, nNumberOfBytesToWrite, lpNumberOfBytesWritten);
	}
	//VMProtectEnd();

	return bResult;
}

HMODULE __stdcall MyOnLoadLibraryA(const char* szLibName)
{
	VMProtectBeginUltra(__FUNCTION__);

	HMODULE hModule = pfnLoadLibraryA(szLibName);

	std::string path(szLibName);
	std::string base_filename = path.substr(path.find_last_of("/\\") + 1);

	if (strcmp(base_filename.c_str(), "GFXFileManager.dll") == 0)
	{
		FN_GFXDllCreateObject pfnGFXDllCreateObject = reinterpret_cast<FN_GFXDllCreateObject>(GetProcAddress(hModule, "GFXDllCreateObject"));

		IFileManager** ppDummyFM = new IFileManager * [2];
		pfnGFXDllCreateObject(1, ppDummyFM, 0x1007);

		pfnGFXLib_CPFileManager_ReadFile = REMODEL_GET_VIRTUAL_FN_BY_IDX(*ppDummyFM, FN_READ_FILE, 18);
		pfnGFXLib_CPFileManager_WriteFile = REMODEL_GET_VIRTUAL_FN_BY_IDX(*ppDummyFM, FN_WRITE_FILE, 19);
		pfnCGFXLib_CPFileManager_FileNameFromHandle = REMODEL_GET_VIRTUAL_FN_BY_IDX(*ppDummyFM, FN_FILE_NAME_FROM_HANDLE, 34);

		DetourTransactionBegin();
		DetourAttach(&(PVOID&)pfnGFXLib_CPFileManager_ReadFile, MyGFXLib_CPFileManager_ReadFile);
		DetourAttach(&(PVOID&)pfnGFXLib_CPFileManager_WriteFile, MyGFXLib_CPFileManager_WriteFile);

		DetourTransactionCommit();
	}

	VMProtectEnd();

	return hModule;
}

void CLibrary::Initialize()
{
	VMProtectBeginUltra("CLibrary_Initialize");

#ifdef ENABLE_DEBUG_CONSOLE
	AllocConsole();
	freopen("CONOUT$", "w", stdout);

	std::cout << "======================================" << std::endl;
	std::cout << "SR_GFXClientMod library v1.0.0" << std::endl;
	std::cout << "Lenh Ho Xung, 2022" << std::endl;
	std::cout << "Fanpage: https://www.facebook.com/GameConDuongToLuaOnline | Discord: DIOR#7919" << std::endl;
	std::cout << "======================================" << std::endl;

	printf("Compile time: %s | %s\n", __DATE__, __TIME__);

	std::cout << "======================================" << std::endl;

	printf("GFXClientMod Initializing... \n");
#endif

#ifndef __ENABLE_NEW_PK2_UPDATE_15_01_2023__
	//[SBot 1.0.38, Media.pk2]
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\textdataname.txt");

	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\characterdata.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\characterdata_5000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\characterdata_10000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\characterdata_15000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\characterdata_20000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\characterdata_25000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\characterdata_30000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\characterdata_35000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\characterdata_40000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\characterdata_45000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\characterdata_50000.txt");

	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldataenc.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_5000enc.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_10000enc.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_15000enc.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_20000enc.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_25000enc.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_30000enc.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_35000enc.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_40000enc.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_45000enc.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_50000enc.txt");

	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\itemdata.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\itemdata_5000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\itemdata_10000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\itemdata_15000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\itemdata_20000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\itemdata_25000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\itemdata_30000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\itemdata_35000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\itemdata_40000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\itemdata_45000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\itemdata_50000.txt");

	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\magicoption.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\textuisystem.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refshopgroup.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refmappingshopgroup.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refmappingshopwithtab.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refshoptab.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refscrapofpackageitem.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\npcpos.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\leveldata.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\teleportbuilding.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\teleportlink.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\teleportdata.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refskillbyitemoptleveldata.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refeventrewarditems.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refshopgoods.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refabilitybyitemoptleveldata.txt");

	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_5000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_10000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_15000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_20000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_25000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_30000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_35000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_40000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_45000.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_50000.txt");

	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refextraabilitybyequipitemoptlevel.txt");

	//[MBot, only names missing from list above]
	lstNonEncFileNames.push_back("DIVISIONINFO.TXT");
	lstNonEncFileNames.push_back("divisioninfo.txt");
	lstNonEncFileNames.push_back("GATEPORT.TXT");
	lstNonEncFileNames.push_back("gateport.txt");
	lstNonEncFileNames.push_back("SV.T");
	lstNonEncFileNames.push_back("sv.t");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refsetitemgroup.txt");

	//[phBot, not yet complete list (coz data & other stuff)]
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\gamedataconfig.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\tradeconflict_joblevel.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\textdata_object.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\textdata_equip&skill.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\textquest.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\textquest_otherstring.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\textquest_speech&name.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\textquest_queststring.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\questcontentsdata.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\questdata.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refquestreward.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refquestrefwarditems.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\worldmapguidedata.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\quest.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\textevent.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refoptionalteleport.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refeventrewarditems.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\shopdata.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\stoptabdata.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\shopitemdata.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\textzonename.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\regioninfo.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\refregion.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\gameworlddatastabil.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skillmasterydata.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skillgroup.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skilldata_r.txt");
	lstNonEncFileNames.push_back("server_dep\\silkroad\\textdata\\skillgroup.txt");

#endif

#ifdef __ENABLE_NEW_PK2_UPDATE_15_01_2023__
	//====================================================================
	//Files of [.txt] files to *encrypt*
	lstEncTxtFileNames.push_back("server_dep\\silkroad\\textdata\\gameworlddata.txt");
	lstEncTxtFileNames.push_back("server_dep\\silkroad\\textdata\\gameworldconfigdata.txt");
	lstEncTxtFileNames.push_back("server_dep\\silkroad\\textdata\\refqusetreward.txt");
	lstEncTxtFileNames.push_back("server_dep\\silkroad\\textdata\\refquestrewarditems.txt");
	lstEncTxtFileNames.push_back("server_dep\\silkroad\\textdata\\skilleffect.txt");
#endif
	//====================================================================

	HMODULE hKernel32 = GetModuleHandleA("Kernel32.dll");
	pfnLoadLibraryA = reinterpret_cast<FN_LOADLIBRARYA>(GetProcAddress(hKernel32, "LoadLibraryA"));

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)pfnLoadLibraryA, MyOnLoadLibraryA);
	DetourTransactionCommit();

	VMProtectEnd();
}