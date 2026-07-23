#pragma once
#include "pch.h"

class IFileManager;

enum class E_PACK_FILE_TYPE
{
	MEDIA = 0,
};

class CPackFileMgr
{
private:
	using FN_GET_FILE_MGR = IFileManager * (__stdcall*)();
	using FN_OPEN_FILE = HANDLE(__thiscall*)(IFileManager*, const char* szFileName, DWORD dwAccess, int unk);
	using FN_CLOSE_FILE = void(__thiscall*)(IFileManager*, HANDLE hFile);
	using FN_GET_FILE_SIZE = size_t(__thiscall*)(IFileManager*, HANDLE hFile, LPDWORD lpdwFileSizeHigh);
	using FN_READ_FILE = BOOL(__thiscall*)(IFileManager*, HANDLE hFile, char* lpBuffer, int nNumberOfBytesToRead, unsigned long* lpulNumberOfBytesRead);

	static std::map<E_PACK_FILE_TYPE, FN_GET_FILE_MGR> s_mapFnGetFileMgr;
	static std::map<E_PACK_FILE_TYPE, FN_OPEN_FILE> s_mapFnOpenFile;
	static std::map<E_PACK_FILE_TYPE, FN_CLOSE_FILE> s_mapFnCloseFile;
	static std::map<E_PACK_FILE_TYPE, FN_GET_FILE_SIZE> s_mapFnGetFileSize;
	static std::map<E_PACK_FILE_TYPE, FN_READ_FILE> s_mapFnReadFile;
public:
	static void Setup();
	static void SetupFileManagers();

	static IFileManager* GetFileManager(E_PACK_FILE_TYPE type);
	static int GetFileSize(E_PACK_FILE_TYPE type, std::string fileName);
	static int ReadFile(E_PACK_FILE_TYPE type, std::string szFileName, char* lpBuffer);
};