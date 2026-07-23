#include "pch.h"
#include "MainMenuForm.h"
#include "FormMgr.h"
#include "TitleManagerForm.h"

//Test
#include "GrantNameInputForm.h"
#include "ItemChestForm.h"
#include "GraphicsMgr.h"

#ifdef ENABLE_GUI_SYSTEM

CMainMenuForm::CMainMenuForm() : OSHGui::Form()
{
}

void CMainMenuForm::InitializeComponent()
{
	SetupMainForm();
	AddMenuButtons();
}

void CMainMenuForm::SetupMainForm()
{
	SetText(L"Main Menu");

	//Get resources.
	ImagePtr mainFrameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_MAIN_MENU);

	ImagePtr closeBtnNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS);
	ImagePtr closeBtnFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS);
	ImagePtr closeBtnPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_PRESS);

	SetCloseButtonImage(closeBtnNoFocus, closeBtnFocus, closeBtnPress);
	SetFormImage(CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_MAIN_MENU));
	SetSize(mainFrameImg->GetSize().Width, mainFrameImg->GetSize().Height);
	SetLocation(PointI(300, 300));
}

void CMainMenuForm::AddMenuButtons()
{
	ImagePtr itemChestBtnImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SYSMENU_ITEM_CHEST);
	ImagePtr titleMgrBtnImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SYSMENU_TITLE);
	ImagePtr uniqueHistoryBtnImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SYSMENU_UNIQUE_HISTORY);
	ImagePtr dynamicRankBtnImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SYSMENU_DYNAMIC_RANKING);

	this->AddRow(1, itemChestBtnImg, L"Item Chest",
		MouseClickEventHandler(std::bind(&CMainMenuForm::OnItemChestButtonClick, this, std::placeholders::_1))
	);

	this->AddRow(2, titleMgrBtnImg, L"Title Manager",
		MouseClickEventHandler(std::bind(&CMainMenuForm::OnTitleManagerButtonClick, this, std::placeholders::_1))
	);

	this->AddRow(3, uniqueHistoryBtnImg, L"Unique History",
		MouseClickEventHandler(std::bind(&CMainMenuForm::OnUniqueHistoryButtonClick, this, std::placeholders::_1))
	);

	this->AddRow(4, dynamicRankBtnImg, L"Dynamic Ranking",
		MouseClickEventHandler(std::bind(&CMainMenuForm::OnDynamicRankingButtonClick, this, std::placeholders::_1))
	);
}


void CMainMenuForm::OnTitleManagerButtonClick(Control* btn)
{
	CFormMgr::CloseAllFormsExceptMenu();

	CFormMgr::ToggleForm(E_FORM_TYPE::TITLE_MANAGER, true);
}

void CMainMenuForm::OnItemChestButtonClick(Control* btn)
{
	CFormMgr::CloseAllFormsExceptMenu();

	CFormMgr::GetForm<CItemChestForm>(E_FORM_TYPE::ITEM_CHEST)->SendItemListReqMsg();
	CFormMgr::ToggleForm(E_FORM_TYPE::ITEM_CHEST, true);
}

void CMainMenuForm::OnDynamicRankingButtonClick(Control* btn)
{
	CFormMgr::CloseAllFormsExceptMenu();

	CFormMgr::ToggleForm(E_FORM_TYPE::DYNAMIC_RANKING, true);
}

void CMainMenuForm::OnUniqueHistoryButtonClick(Control* btn)
{
	CFormMgr::CloseAllFormsExceptMenu();

	//TODO: Request the unique history data.
	CFormMgr::ToggleForm(E_FORM_TYPE::UNIQUE_HISTORY, true);
}

void CMainMenuForm::OnEventScheduleButtonClick(Control* btn)
{
	CFormMgr::CloseAllFormsExceptMenu();

	//MessageBoxA(0, "Event schedule form triggered.", "Info", MB_OK);
	CFormMgr::ToggleForm(E_FORM_TYPE::FORTRESS_GUILD_RANK_INFO, true);
	CFormMgr::ToggleForm(E_FORM_TYPE::FORTRESS_PLAYER_RANK_INFO, true);
}

void CMainMenuForm::AddRow(int rowID, ImagePtr buttonImg, std::wstring text, MouseClickEventHandler clickHandler)
{
	const int panelWidth = 126;
	const int panelHeight = 32;

	const int panelStartPosX = 9;
	const int panelStartPosY = -56;


	auto panel = new Panel();
	panel->SetLocation(PointI(panelStartPosX, (panelHeight + (rowID * panelHeight)) + panelStartPosY));
	panel->SetSize(SizeI(panelWidth, panelHeight));
	panel->SetBackColor(Color::Empty());


	//The icon/button.
	auto btnIcon = new Button();
	btnIcon->SetLocation(PointI(2, 1));
	btnIcon->SetBackColor(Color::Empty());
	btnIcon->SetButtonImage(buttonImg, buttonImg, buttonImg, buttonImg);
	btnIcon->SetSize(26, 26);
	btnIcon->GetMouseClickEvent() += clickHandler;
	panel->AddControl(btnIcon);

	auto lblText = new Label();
	lblText->SetLocation(PointI(40, 8));
	lblText->SetSize(SizeI(60, 14));
	lblText->SetBackColor(Color::Empty());
	lblText->SetText(text.c_str());
	lblText->SetAutoSize(false);
	panel->AddControl(lblText);

	this->AddControl(panel);
}

void CMainMenuForm::SetInitialLocationDependingOnRes()
{
	RECT rect;
	GetWindowRect(CGraphicsMgr::GetActiveWindowHandle(), &rect);

	int width = rect.right - rect.left;
	int height = rect.bottom - rect.top;
	int myWidth = this->GetSize().Width;

	const int minimapWidth = 130;
	const int minimapHeight = 174;

	int minimapBottomPosX = (width - minimapWidth) - 15;
	int minimapBottomPosY = (minimapHeight);

	//this->SetLocation(minimapBottomPosX + 10, minimapBottomPosY - 36 + 52);
	this->SetLocation(minimapBottomPosX - this->GetSize().Width - 10, minimapBottomPosY - 36 + 85);
	//this->SetLocation((width - myWidth - 36) - 2, (height / 2) - (height / 5) + 10);
}

#endif