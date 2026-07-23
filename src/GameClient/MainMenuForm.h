#pragma once
#include "pch.h"
#include <OSHGui/OSHGui.hpp>
#include "FormResMgr.h"
#include "FormMgr.h"

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;

class CMainMenuForm : public OSHGui::Form
{
private:
	void SetupMainForm();
	void AddMenuButtons();

	void OnTitleManagerButtonClick(Control* btn);
	void OnItemChestButtonClick(Control* btn);
	void OnDynamicRankingButtonClick(Control* btn);
	void OnUniqueHistoryButtonClick(Control* btn);
	void OnEventScheduleButtonClick(Control* btn);


	void AddRow(int rowID, ImagePtr buttonImg, std::wstring text, MouseClickEventHandler clickHandler);

public:
	CMainMenuForm();

	void InitializeComponent();
	void SetInitialLocationDependingOnRes();

};

#endif