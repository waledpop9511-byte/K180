#pragma once
#include "pch.h"
#include <OSHGui/OSHGui.hpp>
#include "FormResMgr.h"
#include "FormMgr.h"

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;

class CExitGameQuestionForm : public OSHGui::Form
{
	void Handle_Yes_Button_Click(Control* ctrl);
	void Handle_No_Button_Click(Control* ctrl);
public:
	CExitGameQuestionForm();
	void InitializeComponent();
};

#endif