#pragma once
#include "pch.h"
#include <OSHGui/OSHGui.hpp>

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;

class CMsgBoxWithConfirmation : public OSHGui::Form
{
private:
	std::wstring m_strTitle;
	std::wstring m_strDesc;

	void HandleConfirmButtonClick(Control* ctrl);
	void HandleCancelButtonClick(Control* ctrl);
	void HandleFormClosing(Control* ctrl);


protected:
	virtual void OnConfirmClick();
	virtual void OnCancelClick();
	virtual void OnFormClosing();

public:
	CMsgBoxWithConfirmation(std::wstring strTitle, std::wstring strDesc);

	void InitializeComponent();
	void SetupMainForm();

	void SetLocationDependingOnRes();
};

#endif