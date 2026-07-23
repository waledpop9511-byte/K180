#include "pch.h"
#include "InstanceDataManager.h"
#include "PcInstanceState.h"

CInstanceDataManager* g_pIDM = NULL;


void CInstanceDataManager::Setup()
{
	g_pIDM = new CInstanceDataManager();
}

CInstanceDataManager::CInstanceDataManager()
{
	m_pACS = new CAutoCriticalSection();
}

CInstanceDataManager::~CInstanceDataManager()
{
}


void CInstanceDataManager::AddPC(CGObjPC* pPC)
{
	CPcInstanceState* pState = new CPcInstanceState();

	m_pACS->Enter();
	m_lstPcStates.push_back(std::make_pair(pPC, pState));
	m_pACS->Leave();
}


void CInstanceDataManager::RemovePC(CGObjPC* pPC)
{
	m_pACS->Enter();

	//it for erase
	__IDM_CGOBJPC_STATE_PAIR_LST_IT it = m_lstPcStates.begin();
	while (it != m_lstPcStates.end())
	{
		if (it->first == pPC)
			break;
		++it;
	}

	if (it != m_lstPcStates.end())
	{
		delete it->second;
		m_lstPcStates.erase(it);
	}

	m_pACS->Leave();
}

CPcInstanceState* CInstanceDataManager::GetStateForPC(CGObjPC* pPC)
{
	CPcInstanceState* pRes = NULL;

	m_pACS->Enter();

	__IDM_CGOBJPC_STATE_PAIR_LST_IT it = m_lstPcStates.begin();

	while (it != m_lstPcStates.end())
	{
		if (it->first == pPC)
		{
			pRes = it->second;
			break;
		}
		++it;
	}

	m_pACS->Leave();

	return pRes;
}