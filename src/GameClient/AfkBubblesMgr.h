#pragma once
#include "pch.h"

class CMsgStreamBuffer;

class CAfkBubblesMgr
{
	static std::list<int> s_lstAfkGIDs;


public:
	static void Initialize();
	static void HandleMsg(CMsgStreamBuffer* pMsg);
	static void SetBubblesEffect(int nGID, bool bEnabled);
};