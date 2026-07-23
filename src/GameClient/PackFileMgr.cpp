#include "pch.h"
#include "PackFileMgr.h"
#include "RemodelUtility.h"


#define FN_GET_MEDIA_FILE_MGR_OFFSET	0x004F9C70

std::map<E_PACK_FILE_TYPE, CPackFileMgr::FN_GET_FILE_MGR> CPackFileMgr::s_mapFnGetFileMgr;
std::map<E_PACK_FILE_TYPE, CPackFileMgr::FN_OPEN_FILE> CPackFileMgr::s_mapFnOpenFile;
std::map<E_PACK_FILE_TYPE, CPackFileMgr::FN_CLOSE_FILE> CPackFileMgr::s_mapFnCloseFile;
std::map<E_PACK_FILE_TYPE, CPackFileMgr::FN_GET_FILE_SIZE> CPackFileMgr::s_mapFnGetFileSize;
std::map<E_PACK_FILE_TYPE, CPackFileMgr::FN_READ_FILE> CPackFileMgr::s_mapFnReadFile;


void CPackFileMgr::Setup()
{
	s_mapFnGetFileMgr[E_PACK_FILE_TYPE::MEDIA] = reinterpret_cast<FN_GET_FILE_MGR>(FN_GET_MEDIA_FILE_MGR_OFFSET);
}

void CPackFileMgr::SetupFileManagers()
{
	for (auto& fm : s_mapFnGetFileMgr)
	{
		IFileManager* pFM = NULL;
		while (pFM == NULL)
		{
			pFM = s_mapFnGetFileMgr[fm.first]();
			Sleep(30);
		}
		s_mapFnOpenFile[fm.first] = REMODEL_GET_VIRTUAL_FN(pFM, FN_OPEN_FILE, 0x2C);
		s_mapFnCloseFile[fm.first] = REMODEL_GET_VIRTUAL_FN(pFM, FN_CLOSE_FILE, 0x44);
		s_mapFnGetFileSize[fm.first] = REMODEL_GET_VIRTUAL_FN(pFM, FN_GET_FILE_SIZE, 0x8C);
		s_mapFnReadFile[fm.first] = REMODEL_GET_VIRTUAL_FN(pFM, FN_READ_FILE, 0x48);
	}
}

IFileManager* CPackFileMgr::GetFileManager(E_PACK_FILE_TYPE type)
{
	return s_mapFnGetFileMgr[type]();
}

int CPackFileMgr::GetFileSize(E_PACK_FILE_TYPE type, std::string fileName)
{
	IFileManager* pFM = CPackFileMgr::GetFileManager(type);

	if (pFM == NULL)
		return -1;

	HANDLE hFile = s_mapFnOpenFile[type](pFM, fileName.c_str(), GENERIC_READ, 0);

	if (hFile == INVALID_HANDLE_VALUE)
		return -1;

	DWORD dwFileSizeHigh = 0;
	DWORD dwFileSize = s_mapFnGetFileSize[type](pFM, hFile, &dwFileSizeHigh);

	s_mapFnCloseFile[type](pFM, hFile);

	return dwFileSize;
}

int CPackFileMgr::ReadFile(E_PACK_FILE_TYPE type, std::string fileName, char* lpBuffer)
{
	IFileManager* pFM = CPackFileMgr::GetFileManager(type);

	//Get the size so we know how many bytes we want to read.
	int nSize = CPackFileMgr::GetFileSize(type, fileName.c_str());

	//Open the file.
	HANDLE hFile = s_mapFnOpenFile[type](pFM, fileName.c_str(), GENERIC_READ, 0);

	//Read file contents.
	unsigned long ulNumberOfBytesRead = 0;
	BOOL res = s_mapFnReadFile[type](pFM, hFile, lpBuffer, nSize, &ulNumberOfBytesRead);

	//Close the file now.
	s_mapFnCloseFile[type](pFM, hFile);
	return res;
}