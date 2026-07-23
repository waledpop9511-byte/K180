#pragma once
#include "pch.h"
#include "n_string.h"
#include <mutex>



#define __RDM_REGION_LST							std::list<WORD>
#define __RDM_REGION_LST_IT							__RDM_REGION_LST::iterator

//02.01.2021 update - custom char icons (left side)
#define __RDM_CHAR_ICON_PATH_DATA_MAP					std::unordered_map<std::string, void*>
#define __RDM_CHAR_ICON_PATH_DATA_MAP_IT				__RDM_CHAR_ICON_PATH_DATA_MAP::iterator

#define __RDM_ITEM_ASK_BEFORE_USE_LST					std::list<int>
#define __RDM_ITEM_ASK_BEFORE_USE_LST_IT				__RDM_ITEM_ASK_BEFORE_USE_LST::iterator

struct SStallInfoRecord
{
public:
	int nGID;
	std::wstring strName;
	std::wstring strMessage;

	SStallInfoRecord()
	{

	}
	SStallInfoRecord(int gid, std::wstring name, std::wstring msg)
	{
		this->nGID = gid;
		this->strName = name;
		this->strMessage = msg;
	}
};


struct SPartyMatchInfoRecord
{
public:
	int nID;
	std::wstring strTitle;

	SPartyMatchInfoRecord()
	{

	}

	SPartyMatchInfoRecord(int id, std::wstring title)
	{
		this->nID = id;
		this->strTitle = title;
	}
};


#define __RDM_STALL_INFO_LST					std::list<SStallInfoRecord>
#define __RDM_STALL_INFO_LST_IT					__RDM_STALL_INFO_LST::iterator
#define __RDM_PARTY_MATCH_INFO_LST				std::list<SPartyMatchInfoRecord>
#define __RDM_PARTY_MATCH_INFO_LST_IT			__RDM_PARTY_MATCH_INFO_LST::iterator

class CRefDataManager
{
private:
	typedef void* (__cdecl* FN_LOAD_TEXTURE)(const n_string& path);

	static __RDM_REGION_LST s_lstHideClothRegions;
	static __RDM_REGION_LST s_lstPartyPvpRegions;
	static __RDM_REGION_LST s_lstHideMapRegions;

	static __RDM_CHAR_ICON_PATH_DATA_MAP s_mapCharIconPathData;
	static __RDM_ITEM_ASK_BEFORE_USE_LST s_lstItemAskBeforeUseIDs;

	static FN_LOAD_TEXTURE s_pfnLoadTexture;
	static __RDM_STALL_INFO_LST s_lstStallInfo;
	static __RDM_PARTY_MATCH_INFO_LST s_lstPartyMatchInfo;

	static CRITICAL_SECTION s_cs;
	static std::mutex s_mutex;

public:
	static void Setup();

	static void AddHideClothRegion(WORD wRegion);
	static __RDM_REGION_LST& GetHideClothRegions();
	static bool IsHideClothRegion(WORD wRegionID);
	static void ClearHideClothRegions();

	static void AddPartyPvpRegion(WORD wRegion);
	static __RDM_REGION_LST& GetPartyPvpRegions();
	static bool IsPartyPvpRegion(WORD wRegionID);
	static void ClearPartyPvpRegions();

	static void AddHideMapRegion(WORD wRegionID);
	static __RDM_REGION_LST& GetHideMapRegions();
	static bool IsHideMapRegion(WORD wRegionID);
	static void ClearHideMapRegions();


	static void* LoadTexture(n_string path);
	static void* GetCharIconByPath(std::string path);


	static void AddOrUpdateStallName(int nGID, std::wstring name);
	static void AddOrUpdateStallMsg(int nGID, std::wstring msg);
	static void AddOrUpdateStallInfo(int nGID, std::wstring name, std::wstring msg);

	static bool TryGetStallInfoRecord(SStallInfoRecord& stResult, int nGID);
	static void ClearStallInfo();


	static void AddOrUpdatePartyTitle(int nID, std::wstring title);
	static bool TryGetPartyMatchInfoRecord(SPartyMatchInfoRecord& stResult, int nID);
	static void ClearPartyMatchInfo();

	static void AddItemAskBeforeUseID(int nRefItemID);
	static bool IsAskItemBeforeUseID(int nRefItemID);
	static void ClearAskItemBeforeUseRecords();
};