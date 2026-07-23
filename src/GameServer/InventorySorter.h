#pragma once
#include "pch.h"
#include "IGObj.h"

class CGObjPC;
class CGStorage;

#ifdef __ENABLE_OLD_SORT_SYS_ADD_DEL_ITEM__

#define __INVENTORY_SORTER_ITEM_REF_ID_SLOT_MAP				std::map<int, int>
#define __INVENTORY_SORTER_ITEM_REF_ID_SLOT_MAP_IT			__INVENTORY_SORTER_ITEM_REF_ID_SLOT_MAP::iterator

#define __INVENTORY_SORTER_ITEM_REF_ID_MAX_STACK_MAP		std::map<int, int>
#define __INVENTORY_SORTER_ITEM_REF_ID_MAX_STACK_MAP_IT		__INVENTORY_SORTER_ITEM_REF_ID_MAX_STACK_MAP::iterator

#define __INVENTORY_SORTER_ITEM_REF_ID_CODENAME_MAP			std::map<int, std::string>
#define __INVENTORY_SORTER_ITEM_REF_ID_CODENAME_MAP_IT		__INVENTORY_SORTER_ITEM_REF_ID_CODENAME_MAP::iterator

#endif

#define __INVENTORY_SORTER_ITEM_REF_ID_LST					std::list<int>
#define __INVENTORY_SORTER_ITEM_REF_ID_LST_IT				__INVENTORY_SORTER_ITEM_REF_ID_LST::iterator

#define __INVENTORY_SORTER_ITEM_SLOT_LST					std::list<int>
#define __INVENTORY_SORTER_ITEM_SLOT_LST_IT					__INVENTORY_SORTER_ITEM_SLOT_LST::iterator

class CInventorySorter
{
private:
	CGObjPC* m_pPC;
	E_STORAGE_TYPE::Enum m_eStorageType;

#ifdef __ENABLE_OLD_SORT_SYS_ADD_DEL_ITEM__
	__INVENTORY_SORTER_ITEM_REF_ID_SLOT_MAP m_mapSortableItemTargetSlot;
#endif
	__INVENTORY_SORTER_ITEM_REF_ID_LST m_lstSortableItemRefIDs;

	bool SortPcOrChestStorage(CGStorage* pStorage);

public:
	CInventorySorter(CGObjPC* pPC, E_STORAGE_TYPE::Enum eStorageType);
	~CInventorySorter();

	bool BuildSortableItemsMap();
	bool Sort();
	int FindSlotBelowMaxStack(int nRefItemID, int& nStackRemain);

	__INVENTORY_SORTER_ITEM_SLOT_LST GetSameItemSlotIndexes(int nRefItemID);
	bool GetStorageStartEndSlot(int& nStartSlot, int& nEndSlot);
};