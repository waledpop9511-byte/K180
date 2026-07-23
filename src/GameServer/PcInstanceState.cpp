#include "pch.h"
#include "PcInstanceState.h"

CPcInstanceState::CPcInstanceState()
{
	for (int i = 0; i < E_PC_INSTANCE_STATE_INT::COUNT; i++)
		m_arrInts[i] = 0;

	for (int i = 0; i < E_PC_INSTANCE_STATE_BOOL::COUNT; i++)
		m_arrBools[i] = false;

	for (int i = 0; i < E_PC_INSTANCE_STATE_STRING::COUNT; i++)
		m_arrStrings[i] = std::string();

	m_pAutoPotManager = NULL;
}

CPcInstanceState::~CPcInstanceState()
{
	//Don't forget to clean stuff up if using stl container types for ex
	if (m_pAutoPotManager != NULL)
	{
		delete m_pAutoPotManager;
		m_pAutoPotManager = NULL;
	}
}

int CPcInstanceState::GetInt(E_PC_INSTANCE_STATE_INT::Enum eType)
{
	return m_arrInts[eType];
}

void CPcInstanceState::SetInt(E_PC_INSTANCE_STATE_INT::Enum eType, int nValue)
{
	m_arrInts[eType] = nValue;
}

bool CPcInstanceState::GetBool(E_PC_INSTANCE_STATE_BOOL::Enum eType)
{
	return m_arrBools[eType];
}

void CPcInstanceState::SetBool(E_PC_INSTANCE_STATE_BOOL::Enum eType, bool bValue)
{
	m_arrBools[eType] = bValue;
}

void CPcInstanceState::SetString(E_PC_INSTANCE_STATE_STRING::Enum eType, std::string strValue)
{
	m_arrStrings[eType] = strValue;
}

const std::string& CPcInstanceState::GetString(E_PC_INSTANCE_STATE_STRING::Enum eType)
{
	return m_arrStrings[eType];
}

void CPcInstanceState::SetAutoPotManager(CAutoPotManager* pManager)
{
	m_pAutoPotManager = pManager;
}

CAutoPotManager* CPcInstanceState::GetAutoPotManager() const
{
	return m_pAutoPotManager;
}