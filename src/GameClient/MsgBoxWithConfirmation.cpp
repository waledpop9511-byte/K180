#include "pch.h"
#include "MsgBoxWithConfirmation.h"
#include "FormResMgr.h"
#include "MsgStreamBuffer.h"
#include "NetCustoms.h"
#include "GraphicsMgr.h"

#ifdef ENABLE_GUI_SYSTEM

#define LBL_HINT_MSG_POS_X 22
#define LBL_HINT_MSG_POS_Y 10

#define TB_INPUT_BOX_POS_X (LBL_HINT_MSG_POS_X + 5)
#define TB_INPUT_BOX_POS_Y (LBL_HINT_MSG_POS_Y + 20)

#define TB_INPUT_BOX_WIDTH 250
#define TB_INPUT_BOX_HEIGHT 10

#define BTN_CONFIRM_POS_X (TB_INPUT_BOX_POS_X + 50)
#define BTN_CONFIRM_POS_Y (TB_INPUT_BOX_POS_Y + 35)

#define BTN_CANCEL_POS_X  (BTN_CONFIRM_POS_X + 85)
#define BTN_CANCEL_POS_Y  (BTN_CONFIRM_POS_Y)

CMsgBoxWithConfirmation::CMsgBoxWithConfirmation(std::wstring strTitle, std::wstring strDesc) : OSHGui::Form()
{
	m_strTitle = strTitle;
	m_strDesc = strDesc;
}

void CMsgBoxWithConfirmation::InitializeComponent()
{
	SetupMainForm();
}

void CMsgBoxWithConfirmation::SetupMainForm()
{
	this->SetText(m_strTitle);

	//Get resources.
	ImagePtr mainFrameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_SMALL_MENU);
	ImagePtr closeBtnNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS);
	ImagePtr closeBtnFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS);
	ImagePtr closeBtnPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_PRESS);

	ImagePtr btnMediumNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_NOFOCUS);
	ImagePtr btnMediumFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_FOCUS);
	ImagePtr btnMediumPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_PRESS);

	this->SetCloseButtonImage(closeBtnNoFocus, closeBtnFocus, closeBtnPress);
	this->SetFormImage(mainFrameImg);
	this->SetSize(mainFrameImg->GetSize().Width, mainFrameImg->GetSize().Height);
	this->SetLocation(PointI(300, 300));

	//The hint message.
	auto lblHintMsg = new Label();
	lblHintMsg->SetText(m_strDesc);
	lblHintMsg->SetLocation(LBL_HINT_MSG_POS_X, LBL_HINT_MSG_POS_Y);


	//The confirmation button.
	auto btnConfirm = new Button();
	btnConfirm->SetText(L"Confirm");
	btnConfirm->SetSize(btnMediumNoFocus->GetSize().Width, btnMediumNoFocus->GetSize().Height);
	btnConfirm->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnConfirm->SetLocation(BTN_CONFIRM_POS_X, BTN_CONFIRM_POS_Y);
	btnConfirm->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CMsgBoxWithConfirmation::HandleConfirmButtonClick, this, std::placeholders::_1)
	);

	auto btnCancel = new Button();
	btnCancel->SetText(L"Cancel");
	btnCancel->SetSize(btnMediumNoFocus->GetSize().Width, btnMediumNoFocus->GetSize().Height);
	btnCancel->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnCancel->SetLocation(BTN_CANCEL_POS_X, BTN_CANCEL_POS_Y);
	btnCancel->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CMsgBoxWithConfirmation::HandleCancelButtonClick, this, std::placeholders::_1)
	);

	this->GetFormClosingEvent() += FormClosingEventHandler(
		std::bind(&CMsgBoxWithConfirmation::HandleFormClosing, this, std::placeholders::_1));

	AddControl(lblHintMsg);
	AddControl(btnConfirm);
	AddControl(btnCancel);
}

void CMsgBoxWithConfirmation::HandleConfirmButtonClick(Control* ctrl)
{
	this->OnConfirmClick();

	printf("%s entered\n", __FUNCTION__);
	this->Close();
}

void CMsgBoxWithConfirmation::HandleCancelButtonClick(Control* ctrl)
{
	this->OnCancelClick();

	printf("%s entered\n", __FUNCTION__);
	this->Close();
}


void CMsgBoxWithConfirmation::HandleFormClosing(Control* ctrl)
{
	this->OnFormClosing();
	printf("%s entered\n", __FUNCTION__);

}


void CMsgBoxWithConfirmation::OnConfirmClick() {}
void CMsgBoxWithConfirmation::OnCancelClick() {}
void CMsgBoxWithConfirmation::OnFormClosing() {}

void CMsgBoxWithConfirmation::SetLocationDependingOnRes()
{
	POINT stMousePos;
	GetCursorPos(&stMousePos);
	ScreenToClient(CGraphicsMgr::GetActiveWindowHandle(), &stMousePos);

	auto stScreenSize = CGraphicsMgr::GetClientWindowSize();

	//width / 2 - (form size / 2) ?
	int nNewPosX = (stScreenSize.first / 2) - (this->GetSize().Width / 2);
	int nNewPosY = (stScreenSize.second / 2) - (this->GetSize().Height / 2);

	this->SetLocation(nNewPosX, nNewPosY);
}
#endif