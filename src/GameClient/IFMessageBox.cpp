#include "pch.h"
#include "IFMessageBox.h"
#include "MemoryUtility.h"

CIFStatic* CIFMessageBox::GetTitleStatic() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x7C8, CIFStatic*);
}

CIFEdit* CIFMessageBox::GetEdit() const
{
	return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x8F8, CIFEdit*);
}