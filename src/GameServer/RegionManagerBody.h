#pragma once
#include "pch.h"

class CRTNavCellQuad;

#define g_pCRegionManagerBody *(CRegionManagerBody**)(0x00CC387C)

//size unk atm
#pragma pack(push, 1)
struct RMB_SPosInfoForObjSpawn
{
	CRTNavCellQuad* pNavCell;
	void* pUnk1;

	WORD wRegionID;
	BYTE btUnk2;
	BYTE btUnk3;

	float fPosX;
	float fPosY;
	float fPosZ;

public:
	RMB_SPosInfoForObjSpawn()
	{
		this->pNavCell = NULL;
		this->pUnk1 = NULL;
		this->wRegionID = 0;
		this->btUnk2 = 0;
		this->btUnk3 = 0;

		this->fPosX = 0.00f;
		this->fPosY = 0.00f;
		this->fPosZ = 0.00f;
	}

	RMB_SPosInfoForObjSpawn(WORD wRegionID, float fPosX, float fPosY, float fPosZ)
	{
		this->pNavCell = NULL;
		this->pUnk1 = NULL;
		this->wRegionID = wRegionID;
		this->btUnk2 = 0;
		this->btUnk3 = 0;

		this->fPosX = fPosX;
		this->fPosY = fPosY;
		this->fPosZ = fPosZ;
	}
};
#pragma pack(pop)

class CRegionManagerBody
{
public:
	static void Setup();
	static BOOL MakeNavCellFromPos(RMB_SPosInfoForObjSpawn* pPos);
};