#pragma once
#include "pch.h"
#include "oshgui/OSHGui.hpp"
#include "FormResMgr.h"
#include "FormMgr.h"

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;

enum class E_MAIN_MENU_FORM_BUTTON
{
	SHOW_TITLE_WINDOW,
};

struct SMainMenuButtonInfo
{
public:
	//TODO: Click event handler.
	std::string Text;
	int Index;
	ImagePtr NoFocusImg;
	ImagePtr FocusImg;
	ImagePtr PressImg;
	ImagePtr DisableImg;

	SMainMenuButtonInfo(int index, const std::string& text) : 
		Index(index), Text(text)
	{
		ImagePtr btnImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SYSMENU_WIDE_NOFOCUS);

		this->NoFocusImg = btnImg;
		this->FocusImg = btnImg;
		this->PressImg = btnImg;
		this->DisableImg = btnImg;
	}
};

#define __MAIN_MENU_BUTTON_TYPE_INFO_MAP	std::map<E_MAIN_MENU_FORM_BUTTON, SMainMenuButtonInfo>
#define __MAIN_MENU_BUTTON_TYPE_INFO_MAP_IT	__MAIN_MENU_BUTTON_TYPE_INFO_MAP::iterator

class CMainMenuForm : public OSHGui::Form
{
private:
	__MAIN_MENU_BUTTON_TYPE_INFO_MAP m_buttonTypeInfoMap;

public:
	CMainMenuForm() : OSHGui::Form::Form()
	{
	}

	void InitializeComponent();

	void SetupMainForm();

	void AddMenuButtons();
	Button* CreateMenuButton(SMainMenuButtonInfo info);

	void OnTitleManagerButtonClick(Control* btn);
	void OnGrantNameManagerButtonClick(Control* btn);
	void OnDynamicRankingButtonClick(Control* btn);
	void OnUniqueHistoryButtonClick(Control* btn);
	void OnEventScheduleButtonClick(Control* btn);
	void OnItemChestButtonClick(Control* btn);
};