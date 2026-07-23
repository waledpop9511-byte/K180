#pragma once
#include "pch.h"
#include "RefObjBaseData.h"

class CRefObjCommon : public RefObjBaseData
{
public:
	int unk1;		//0x04
	int nRefObjID;  //0x08
	int unk2;		//0xC
	std::string strCodeName; //0x10
};