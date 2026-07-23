#pragma once
#include "pch.h"
#include "MiscDBSet.h"
#include <deque>

class CGItem;
class CAutoCriticalSection;

#define __LST_TIMED_ITEM_PLUS_APPLIED		std::list<long long>
#define __LST_TIMED_ITEM_PLUS_APPLIED_IT	__LST_TIMED_ITEM_PLUS_APPLIED::iterator

class CCustomTimedJobManager
{
private:
	static __DBSET_TIMED_ITEM_PLUS_LST s_lstTimedItemPlus;
	static __LST_TIMED_ITEM_PLUS_APPLIED s_lstTimedItemPlusApplied;

	static void ConsumeTimedItemPlusRecords();
	static bool IsTimedPlusAppliedOnThisItem(CGItem* pItem);

	static DWORD WINAPI ConsumeThreadWorker(LPVOID lpParam);
public:
	static void Setup();
	static void ConsumeAll();
	static void CreateConsumeThread();
};