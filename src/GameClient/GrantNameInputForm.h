#pragma once
#include "pch.h"
#include <OSHGui/OSHGui.hpp>

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;

class CGrantNameInputForm : public OSHGui::Form
{
private:
	TextBox* m_tbInput;


	void HandleConfirmButtonClick(Control* ctrl);
	void HandleCancelButtonClick(Control* ctrl);
	void HandleInputTextChanged(Control* ctrl);
	void HandleFormClosing(Control* ctrl);
	void SendNameChangeReqMsg(const std::string& name);

public:
	CGrantNameInputForm();

	void InitializeComponent();
	void SetupMainForm();

	bool GetIsTextBoxFocused() const;
};

#endif