#pragma once
#include "pch.h"

class IGObj;
class CGObjPC;

#pragma pack(push, 1)
struct SCOSData
{
public:
	REMODEL_DECLARE_VIRTUAL_NOIMPL_DCTOR(SCOSData);
	void* unk;
	int nGameID;
	IGObj* pObject;

#if 0 
	~SCOSData()
	{
		ZeroMemory(this, sizeof(SCOSData));
	}
#endif
};
#pragma pack(pop)

#define __MAP_GID_COSDATA_T			std::map<DWORD, SCOSData*>
#define __MAP_GID_COSDATA_IT		__MAP_GID_COSDATA_T::iterator

//Not yet determined the correct size of this one, but does not matter atm.
#pragma pack(push, 1)
class CGObjPC_COSManager
{
	public:
	//CGObjPC_CosManager VFT -> 0x00AF62A8
	void* pVFT_CGObjPC_COSManager;
	void* pVFT_CPositioner;

	int m_nTotalPetsFollowing;
	int xxx2;
	int xxx3;
	int xxx4;
	int xxx5;
	int xxx6;
	int xxx7;
	int xxx8;

	int xxx9;

	CGObjPC* m_pPC;

	IGObj* m_pRidingPet;

	std::map<int, int> m_firstMap;

	std::map<int, int> m_secondMap;

	__MAP_GID_COSDATA_T m_mapTradeTrans;
	__MAP_GID_COSDATA_T m_mapGrabPets;

public:
	__MAP_GID_COSDATA_T GetCosData() const;
	__MAP_GID_COSDATA_T GetPetData() const; 
	void ClearCosData();
	void ClearPetData();

};
#pragma pack(pop)