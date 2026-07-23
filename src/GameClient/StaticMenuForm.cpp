#include "pch.h"
#include "StaticMenuForm.h"
#include "GraphicsMgr.h"
#include "MainMenuForm.h"
#include "EventScheduleForm.h"
#include "PinCreateForm.h"
#include "PinEntryForm.h"
#include <ShellAPI.h>
#include "GEffSoundBody.h"
#include "PinChangeForm.h"

#ifdef ENABLE_GUI_SYSTEM

#define DISCORD_URL		 "https://discord.gg/dPEzjR9b5y"
#define FACEBOOK_URL	 "https://www.facebook.com/groups/unitysro"

#define __ENABLE_ALL_STATIC_MENU_ICONS__

CStaticMenuForm::CStaticMenuForm() : OSHGui::Form()
{
}


void CStaticMenuForm::InitializeComponent()
{
#if 1 == 0
	ImagePtr blankImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::TRANSPERENT_BLANK_1PX);

	SetCloseButtonImage(blankImg, blankImg, blankImg);
	SetCloseButtonEnabled(false);

	//SetFormImage(blankImg);
	SetBackColor(Color::Empty());
	SetSize((40 * 3) + 4, 40);
	SetLocation(200, 200);
	SetDragAble(false);
	return;

#endif
#if 0

	//Get resources.
	ImagePtr blankImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::TRANSPERENT_BLANK_1PX);

	SetCloseButtonImage(blankImg, blankImg, blankImg);
	SetCloseButtonEnabled(false);

	//SetFormImage(blankImg);
	SetBackColor(Color::Empty());
	SetSize((40 * 3) + 4, 40);
	SetLocation(200, 200);
	SetDragAble(false);
	
#ifdef __ENABLE_ALL_STATIC_MENU_ICONS__
	ImagePtr discordNoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::DISCORD_ICON_NOFOCUS);
	ImagePtr discordFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::DISCORD_ICON_FOCUS);
	ImagePtr discordPressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::DISCORD_ICON_PRESS);

	ImagePtr facebookNoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FACEBOOK_ICON_NOFOCUS);
	ImagePtr facebookFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FACEBOOK_ICON_FOCUS);
	ImagePtr facebookPressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FACEBOOK_ICON_PRESS);

	ImagePtr mainMenuNoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SYSMENU_MAIN_ICON_NOFOCUS);
	ImagePtr mainMenuFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SYSMENU_MAIN_ICON_FOCUS);
	ImagePtr mainMenuPressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_SYSMENU_MAIN_ICON_PRESS);
#endif


	ImagePtr lockBtnNoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::LOCK_ICON_NO_FOCUS);
	ImagePtr lockBtnFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::LOCK_ICON_FOCUS);
	ImagePtr lockBtnPressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::LOCK_ICON_PRESS);

	auto panel = new Panel();
	
#ifdef __ENABLE_ALL_STATIC_MENU_ICONS__
	panel->SetLocation(PointI(-(40 * 3), -40));
	panel->SetSize((40 * 3) + 4, 40);
#else
	panel->SetLocation(0, -20);
	panel->SetSize((20 * 1) + 4, 20);
	panel->SetBackColor(Color::Empty());
#endif

	auto btnLockAcc = new Button();
	btnLockAcc->SetLocation(PointI((40 * 3) + 6, 1));
	btnLockAcc->SetBackColor(Color::Empty());
	btnLockAcc->SetButtonImage(lockBtnNoFocusImg, lockBtnFocusImg, lockBtnPressImg, lockBtnNoFocusImg);
	btnLockAcc->SetSize(20, 20);
	btnLockAcc->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CStaticMenuForm::HandleCharLockButtonClick, this, std::placeholders::_1));

	panel->AddControl(btnLockAcc);

#ifdef __ENABLE_ALL_STATIC_MENU_ICONS__
	//The icon/button.
	auto btnMainMenu = new Button();
	btnMainMenu->SetLocation(PointI(2, 1)); //2, 1 with fb btn
	btnMainMenu->SetBackColor(Color::Empty());
	btnMainMenu->SetButtonImage(mainMenuNoFocusImg, mainMenuFocusImg, mainMenuPressImg, mainMenuNoFocusImg);
	btnMainMenu->SetSize(40, 40);
	btnMainMenu->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CStaticMenuForm::HandleMainMenuButtonClick, this, std::placeholders::_1)
	);
	panel->AddControl(btnMainMenu);

	
	//The icon/button.
	auto btnDiscord = new Button();
	btnDiscord->SetLocation(PointI(42 + 2, 1));
	btnDiscord->SetBackColor(Color::Empty());
	btnDiscord->SetButtonImage(discordNoFocusImg, discordFocusImg, discordPressImg, discordNoFocusImg);
	btnDiscord->SetSize(40, 40); //40, 40 with fb btn
	btnDiscord->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CStaticMenuForm::HandleDiscordButtonClick, this, std::placeholders::_1)
	);
	panel->AddControl(btnDiscord);

	
	//The icon/button.
	auto btnFacebook = new Button();
	btnFacebook->SetLocation(PointI(44 + 40 + 2, 1));
	btnFacebook->SetBackColor(Color::Empty());
	btnFacebook->SetButtonImage(facebookNoFocusImg, facebookFocusImg, facebookPressImg, facebookNoFocusImg);
	btnFacebook->SetSize(40, 40);
	btnFacebook->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CStaticMenuForm::HandleFacebookButtonClick, this, std::placeholders::_1)
	);
	

	panel->AddControl(btnFacebook);
#endif
	
	this->AddControl(panel);
#endif
}

void CStaticMenuForm::SetLocationDependingOnRes()
{
	//hide
	this->SetLocation(9999, 9999);

	return;
	RECT rect;
	GetWindowRect(CGraphicsMgr::GetActiveWindowHandle(), &rect);

	int width = rect.right - rect.left;
	int height = rect.bottom - rect.top;
	int myWidth = this->GetSize().Width;

	const int minimapWidth = 130;
	const int minimapHeight = 174;

	int minimapBottomPosX = (width - minimapWidth) - 15;
	int minimapBottomPosY = (minimapHeight);

#ifdef __ENABLE_ALL_STATIC_MENU_ICONS__
	//this->SetLocation(minimapBottomPosX + 10, minimapBottomPosY - 36 + 52);
	this->SetLocation(minimapBottomPosX + 5, minimapBottomPosY - 36 + 85);
	//this->SetLocation((width - myWidth - 36) - 2, (height / 2) - (height / 5) + 10);
#endif

	this->SetLocation(minimapBottomPosX + minimapWidth - 25, minimapBottomPosY - 36 + 85);
}

void CStaticMenuForm::HandleMainMenuButtonClick(Control* ctrl)
{
	CFormMgr::ToggleForm(E_FORM_TYPE::MAIN_MENU, true);
	CFormMgr::GetForm<CMainMenuForm>(E_FORM_TYPE::MAIN_MENU)->SetInitialLocationDependingOnRes();
}

void CStaticMenuForm::HandleDiscordButtonClick(Control* ctrl)
{
	ShellExecuteA(NULL, NULL, DISCORD_URL, NULL, NULL, SW_SHOW);
}

void CStaticMenuForm::HandleFacebookButtonClick(Control* ctrl)
{

	/*
	CFormMgr::GetForm<CPinCreateForm>(E_FORM_TYPE::PIN_CREATE);
	CFormMgr::ToggleForm(E_FORM_TYPE::PIN_CREATE, true);
	*/
	ShellExecuteA(NULL, NULL, FACEBOOK_URL, NULL, NULL, SW_SHOW);
}


void CStaticMenuForm::HandleCharLockButtonClick(Control* ctrl)
{
	//g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_WND_OPEN_PATH, 1.0f);


	auto pinCreateForm = CFormMgr::GetForm<CPinCreateForm>(E_FORM_TYPE::PIN_CREATE);
	auto pinChangeForm = CFormMgr::GetForm<CPinChangeForm>(E_FORM_TYPE::PIN_CHANGE);
	auto pinEntryForm = CFormMgr::GetForm<CPinEntryForm>(E_FORM_TYPE::PIN_ENTRY);


	if (pinCreateForm->GetVisible() || pinChangeForm->GetVisible() || pinEntryForm->GetVisible())
	{
		CFormMgr::ToggleForm(E_FORM_TYPE::PIN_CREATE, false);
		CFormMgr::ToggleForm(E_FORM_TYPE::PIN_CHANGE, false);
		CFormMgr::ToggleForm(E_FORM_TYPE::PIN_ENTRY, false);
		return;
	}
	auto pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
	pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::ACCOUNT_LOCK_BTN_CLICK);
	pMsg->Send();
}

#endif