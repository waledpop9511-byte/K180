#include "pch.h"
#include "MainMenuForm.h"
#include "FormMgr.h"
#include "TitleManagerForm.h"

//Test
#include "GrantNameInputForm.h"

void CMainMenuForm::InitializeComponent()
{
	SetupMainForm();
	AddMenuButtons();
}

void CMainMenuForm::SetupMainForm()
{
	SetText("Main menu");

	//Get resources.
	ImagePtr mainFrameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_MAIN_MENU);
	ImagePtr closeBtnNoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS);
	ImagePtr closeBtnFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS);

	SetCloseButtonImage(closeBtnNoFocusImg, closeBtnFocusImg, closeBtnNoFocusImg);
	SetFormImage(CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_MAIN_MENU));
	SetSize(mainFrameImg->GetSize().Width, mainFrameImg->GetSize().Height);
}

void CMainMenuForm::AddMenuButtons()
{
	ImagePtr sysMenuBtnImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SYSMENU_WIDE_NOFOCUS);

	//==============================================================
	//Title manager menu.
	SMainMenuButtonInfo titleMenuBtnInfo(1, "Title manager");
	Button* pTitleMenuBtn = CreateMenuButton(titleMenuBtnInfo);
	pTitleMenuBtn->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CMainMenuForm::OnTitleManagerButtonClick, this, std::placeholders::_1)
	);

	//==============================================================
	//Grant name menu.
	SMainMenuButtonInfo grantNameMenuBtnInfo(2, "Grant name");
	Button* pGrantNameMenuBtn = CreateMenuButton(grantNameMenuBtnInfo);
	pGrantNameMenuBtn->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CMainMenuForm::OnGrantNameManagerButtonClick, this, std::placeholders::_1)
	);


	//==============================================================
	//Dynamic ranking.
	SMainMenuButtonInfo dynamicRankingMenuBtnInfo(3, "Dynamic ranking");
	Button* pDynamicRankingBtn = CreateMenuButton(dynamicRankingMenuBtnInfo);
	pDynamicRankingBtn->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CMainMenuForm::OnDynamicRankingButtonClick, this, std::placeholders::_1)
	);


	//==============================================================
	//Unique history.
	SMainMenuButtonInfo uniqueHistoryMenuBtnInfo(4, "Unique history");
	Button* pUniqueHistoryBtn = CreateMenuButton(uniqueHistoryMenuBtnInfo);
	pUniqueHistoryBtn->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CMainMenuForm::OnUniqueHistoryButtonClick, this, std::placeholders::_1)
	);

	//==============================================================
	//Event schedule.
	SMainMenuButtonInfo eventScheduleMenuBtnInfo(5, "Event schedule");
	Button* pEventScheduleBtn = CreateMenuButton(eventScheduleMenuBtnInfo);
	pEventScheduleBtn->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CMainMenuForm::OnEventScheduleButtonClick, this, std::placeholders::_1)
	);

	//==============================================================
	//Item chest.
	SMainMenuButtonInfo itemChestBtnInfo(6, "Item chest");
	Button* pItemChestBtn = CreateMenuButton(itemChestBtnInfo);
	pItemChestBtn->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CMainMenuForm::OnItemChestButtonClick, this, std::placeholders::_1)
	);

	//Register controls.
	AddControl(pTitleMenuBtn);
	AddControl(pGrantNameMenuBtn);
	AddControl(pDynamicRankingBtn);
	AddControl(pUniqueHistoryBtn);
	AddControl(pEventScheduleBtn);
	AddControl(pItemChestBtn);
}

Button* CMainMenuForm::CreateMenuButton(SMainMenuButtonInfo info)
{
	auto btn = new Button();
	btn->SetButtonImage(info.NoFocusImg, info.FocusImg, info.PressImg, info.DisableImg);
	btn->SetText(info.Text);
	btn->SetSize(info.NoFocusImg->GetSize());

	const int startPosX = 32;
	const int startPosY = 16;
	const int verticalShift = 10;

	int posX = startPosX;
	int posY = ((startPosY + verticalShift) * info.Index);

	PointI pos(posX, posY);
	btn->SetLocation(pos);

	return btn;
}

void CMainMenuForm::OnTitleManagerButtonClick(Control* btn)
{
	//MessageBoxA(0, "Title manager form triggered.", "Info", MB_OK);

	CFormMgr::ToggleTitleMgrForm(true);
}

void CMainMenuForm::OnGrantNameManagerButtonClick(Control* btn)
{
	CFormMgr::ToggleGrantNameInputForm(true);
}

void CMainMenuForm::OnDynamicRankingButtonClick(Control* btn)
{
	MessageBoxA(0, "Dynamic ranking form triggered.", "Info", MB_OK);
}

void CMainMenuForm::OnUniqueHistoryButtonClick(Control* btn)
{
	MessageBoxA(0, "Unique history form triggered.", "Info", MB_OK);
}

void CMainMenuForm::OnEventScheduleButtonClick(Control* btn)
{
	MessageBoxA(0, "Event schedule form triggered.", "Info", MB_OK);
}

void CMainMenuForm::OnItemChestButtonClick(Control* btn)
{
	MessageBoxA(0, "Item chest form triggered.", "Info", MB_OK);
}