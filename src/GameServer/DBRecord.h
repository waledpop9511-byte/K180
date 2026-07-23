#pragma once
#include "pch.h"

class CGfxRuntimeClass;
//..DECLARE_BLABLA stolen from afx ofc... jmx ty
class CDBRecord
{
public:
	virtual CGfxRuntimeClass* GetRuntimeClass() const;
	virtual ~CDBRecord();

	//REMODEL_DECLARE_VIRTUAL_NOIMPL(const char*, GetTableName(), NULL);
};