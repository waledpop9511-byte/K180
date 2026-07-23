#include "pch.h"
#include "RefDataManager.h"

#define FN_LOAD_TEXTURE_OFFSET			0x005008F0

__RDM_REGION_LST CRefDataManager::s_lstHideClothRegions;
__RDM_REGION_LST CRefDataManager::s_lstPartyPvpRegions;
__RDM_CHAR_ICON_PATH_DATA_MAP CRefDataManager::s_mapCharIconPathData;
__RDM_REGION_LST CRefDataManager::s_lstHideMapRegions;
__RDM_STALL_INFO_LST CRefDataManager::s_lstStallInfo;
__RDM_PARTY_MATCH_INFO_LST CRefDataManager::s_lstPartyMatchInfo;
__RDM_ITEM_ASK_BEFORE_USE_LST CRefDataManager::s_lstItemAskBeforeUseIDs;

CRITICAL_SECTION CRefDataManager::s_cs;
CRefDataManager::FN_LOAD_TEXTURE CRefDataManager::s_pfnLoadTexture;
std::mutex CRefDataManager::s_mutex;

void CRefDataManager::Setup()
{
	s_pfnLoadTexture = reinterpret_cast<FN_LOAD_TEXTURE>(FN_LOAD_TEXTURE_OFFSET);
	InitializeCriticalSection(&s_cs);
}

void CRefDataManager::AddHideClothRegion(WORD wRegion)
{
	if (std::find(s_lstHideClothRegions.begin(), s_lstHideClothRegions.end(), wRegion) != s_lstHideClothRegions.end())
		return;

	s_lstHideClothRegions.push_back(wRegion);
}

__RDM_REGION_LST& CRefDataManager::GetHideClothRegions()
{
	return s_lstHideClothRegions;
}

bool CRefDataManager::IsHideClothRegion(WORD wRegionID)
{
	return std::find(s_lstHideClothRegions.begin(), s_lstHideClothRegions.end(), wRegionID) != s_lstHideClothRegions.end();
}

void CRefDataManager::ClearHideClothRegions()
{
	s_lstHideClothRegions.clear();
}

void CRefDataManager::AddPartyPvpRegion(WORD wRegion)
{
	if (std::find(s_lstPartyPvpRegions.begin(), s_lstPartyPvpRegions.end(), wRegion) != s_lstPartyPvpRegions.end())
		return;

	s_lstPartyPvpRegions.push_back(wRegion);
}

__RDM_REGION_LST& CRefDataManager::GetPartyPvpRegions()
{
	return s_lstPartyPvpRegions;
}

bool CRefDataManager::IsPartyPvpRegion(WORD wRegionID)
{
	return std::find(s_lstPartyPvpRegions.begin(), s_lstPartyPvpRegions.end(), wRegionID) != s_lstPartyPvpRegions.end();
}

void CRefDataManager::ClearPartyPvpRegions()
{
	s_lstPartyPvpRegions.clear();
}


void CRefDataManager::AddHideMapRegion(WORD wRegionID)
{
	if (std::find(s_lstHideMapRegions.begin(), s_lstHideMapRegions.end(), wRegionID) != s_lstHideMapRegions.end())
		return;

	s_lstHideMapRegions.push_back(wRegionID);
}

__RDM_REGION_LST& CRefDataManager::GetHideMapRegions()
{
	return s_lstHideMapRegions;
}

bool CRefDataManager::IsHideMapRegion(WORD wRegionID)
{
	return std::find(s_lstHideMapRegions.begin(), s_lstHideMapRegions.end(), wRegionID) != s_lstHideMapRegions.end();
}

void CRefDataManager::ClearHideMapRegions()
{
	s_lstHideMapRegions.clear();
}

void* CRefDataManager::LoadTexture(n_string path)
{
	return s_pfnLoadTexture(path);
}

void* CRefDataManager::GetCharIconByPath(std::string path)
{
	 __RDM_CHAR_ICON_PATH_DATA_MAP_IT it = std::find_if(s_mapCharIconPathData.begin(), s_mapCharIconPathData.end(),
		[&path](const auto& pair)
		{
			return strcmp(pair.first.c_str(), path.c_str()) == 0;
		});
	 
	 //First time to attempt getting this icon.
	 if (it == s_mapCharIconPathData.end())
	 {
		 auto tmp_path = n_string(path.c_str());

		 void* pTextureData = s_pfnLoadTexture(tmp_path);

		 if (pTextureData == nullptr)
			 return nullptr;

		 s_mapCharIconPathData.emplace(path, pTextureData);
		// printf("%s - first-time texture load (emplace)\n", __FUNCTION__);
		 return pTextureData;
	 }
	 
	 //Icon already loaded.
	 return it->second;
}


void CRefDataManager::AddOrUpdateStallName(int nGID, std::wstring name)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	bool bReplaced = false;
	for (auto& it : s_lstStallInfo)
	{
		if (it.nGID == nGID)
		{
			it.strName = name;
			bReplaced = true;
		}
	}

	if (!bReplaced)
		s_lstStallInfo.push_back(SStallInfoRecord(nGID, name, std::wstring(L"")));
}

void CRefDataManager::AddOrUpdateStallMsg(int nGID, std::wstring msg)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	bool bReplaced = false;
	for (auto& it : s_lstStallInfo)
	{
		if (it.nGID == nGID)
		{
			it.strMessage = msg;
			bReplaced = true;
		}
	}

	if (!bReplaced)
		s_lstStallInfo.push_back(SStallInfoRecord(nGID, std::wstring(L""), msg));
}

void CRefDataManager::AddOrUpdateStallInfo(int nGID, std::wstring name, std::wstring msg)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	bool bReplaced = false;
	for (auto& it : s_lstStallInfo)
	{
		if (it.nGID == nGID)
		{
			it.strName = name;
			it.strMessage = msg;
			bReplaced = true;
		}
	}

	if (!bReplaced)
		s_lstStallInfo.push_back(SStallInfoRecord(nGID, name, msg));
}

bool CRefDataManager::TryGetStallInfoRecord(SStallInfoRecord& stResult, int nGID)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	__RDM_STALL_INFO_LST_IT it = std::find_if(s_lstStallInfo.begin(), s_lstStallInfo.end(), 
		[&nGID](const SStallInfoRecord& stRecord)
		{
			if (stRecord.nGID == nGID)
				return true;
			return false;
		});

	if (it != s_lstStallInfo.end())
	{
		stResult = SStallInfoRecord(nGID, std::wstring(it->strName), std::wstring(it->strMessage));
		return true;
	}

	return false;
}

void CRefDataManager::ClearStallInfo()
{
	std::lock_guard<std::mutex> lock(s_mutex);
	s_lstStallInfo.clear();
}

void CRefDataManager::AddOrUpdatePartyTitle(int nID, std::wstring title)
{
	std::lock_guard<std::mutex> lock(s_mutex);

	bool bReplaced = false;
	for (auto& it : s_lstPartyMatchInfo)
	{
		if (it.nID == nID)
		{
			it.strTitle = title;
			bReplaced = true;
		}
	}

	if (!bReplaced)
		s_lstPartyMatchInfo.push_back(SPartyMatchInfoRecord(nID, title));
}

bool CRefDataManager::TryGetPartyMatchInfoRecord(SPartyMatchInfoRecord& stResult, int nID)
{
	std::lock_guard<std::mutex> lock(s_mutex);

	__RDM_PARTY_MATCH_INFO_LST_IT it = std::find_if(
		s_lstPartyMatchInfo.begin(), s_lstPartyMatchInfo.end(),
		[&nID](const SPartyMatchInfoRecord& stRecord)
		{
			return stRecord.nID == nID;
		});

	if (it != s_lstPartyMatchInfo.end())
	{
		stResult = SPartyMatchInfoRecord(nID, std::wstring(it->strTitle));
		return true;
	}

	return false;
}

void CRefDataManager::ClearPartyMatchInfo()
{
	std::lock_guard<std::mutex> lock(s_mutex);
	s_lstPartyMatchInfo.clear();
}

void CRefDataManager::AddItemAskBeforeUseID(int nRefItemID)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	auto it = std::find(s_lstItemAskBeforeUseIDs.begin(), s_lstItemAskBeforeUseIDs.end(), nRefItemID);
	if (it == s_lstItemAskBeforeUseIDs.end())
		s_lstItemAskBeforeUseIDs.push_back(nRefItemID);
}

bool CRefDataManager::IsAskItemBeforeUseID(int nRefItemID)
{
	std::lock_guard<std::mutex> lock(s_mutex);
	auto it = std::find(s_lstItemAskBeforeUseIDs.begin(), s_lstItemAskBeforeUseIDs.end(), nRefItemID);
	return it != s_lstItemAskBeforeUseIDs.end();
}

void CRefDataManager::ClearAskItemBeforeUseRecords()
{
	std::lock_guard<std::mutex> lock(s_mutex);
	s_lstItemAskBeforeUseIDs.clear();
}