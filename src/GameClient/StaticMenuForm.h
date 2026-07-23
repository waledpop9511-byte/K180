#pragma once
#include "pch.h"
#include <OSHGui/OSHGui.hpp>
#include "FormResMgr.h"
#include "FormMgr.h"

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;

class CStaticMenuForm : public OSHGui::Form
{
	void HandleMainMenuButtonClick(Control* ctrl);
	void HandleDiscordButtonClick(Control* ctrl);
	void HandleFacebookButtonClick(Control* ctrl);


	void HandleCharLockButtonClick(Control* ctrl);

public:
	CStaticMenuForm();

	void InitializeComponent();
	void SetLocationDependingOnRes();
};

#endif