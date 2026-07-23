#pragma once
#include "pch.h"
#include "n_string.h"
class CIFMessageBox;
class CIFEdit;

class CIFStall
{
private:
	typedef int(__thiscall* FN_SET_NAME_INSIDE)(CIFStall* pSelf, w_string_last& str, int unk1);
	static FN_SET_NAME_INSIDE s_pfnSetNameInside;

	static int __fastcall MySetNameInside(CIFStall* pSelf, void* /* dummy edx */, w_string_last& str, int unk1);
	static std::wstring s_strLastName;
	static bool s_bIsCreateLocked;

public:
	static void Initialize();

	static CIFStall* GetInstance();
	CIFMessageBox* GetMessageBox() const;
	CIFEdit* GetEdit() const;
	int GetOwnerGameID() const;

	void SetNameInsideStall(const wchar_t* pwszText);

	void SetMessage(const wchar_t* pwszText);

	static std::wstring GetLastName();
	static void SetIsCreateLocked(bool locked);
	static bool GetIsCreateLocked();

};