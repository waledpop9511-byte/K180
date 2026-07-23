#pragma once
#include "pch.h"

class CIFStatic;
class CIFEdit;

class CIFMessageBox
{
public:
	CIFStatic* GetTitleStatic() const;
	CIFEdit* GetEdit() const;
};