#pragma once
#include "pch.h"
#include "../SilkCommonLib/AutoCriticalSection.h"

class CGObjPC;
class CPcInstanceState;

#define __IDM_CGOBJPC_STATE_PAIR			std::pair<CGObjPC*, CPcInstanceState*>
#define __IDM_CGOBJPC_STATE_PAIR_LST		std::list<__IDM_CGOBJPC_STATE_PAIR>
#define __IDM_CGOBJPC_STATE_PAIR_LST_IT		__IDM_CGOBJPC_STATE_PAIR_LST::iterator

class CInstanceDataManager
{
private:
	CAutoCriticalSection* m_pACS;
	__IDM_CGOBJPC_STATE_PAIR_LST m_lstPcStates;
public:
	static void Setup();

	CInstanceDataManager();
	~CInstanceDataManager();

	void AddPC(CGObjPC* pPC);
	void RemovePC(CGObjPC* pPC);
	CPcInstanceState* GetStateForPC(CGObjPC* pPC);
};

extern CInstanceDataManager* g_pIDM;