#include "pch.h"
#include "GObjPC_COSManager.h"

__MAP_GID_COSDATA_T CGObjPC_COSManager::GetCosData() const
{
	return m_mapTradeTrans;
}

__MAP_GID_COSDATA_T CGObjPC_COSManager::GetPetData() const
{
	return m_mapGrabPets;
}

void CGObjPC_COSManager::ClearCosData()
{
	m_mapTradeTrans.clear();
}

void CGObjPC_COSManager::ClearPetData()
{
	m_mapGrabPets.clear();
}