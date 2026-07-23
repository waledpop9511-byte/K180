#include "pch.h"
#include "GrantNameInputForm.h"
#include "FormResMgr.h"

#include "MsgStreamBuffer.h"
#include "NetCustoms.h"

#ifdef ENABLE_GUI_SYSTEM

#define LBL_HINT_MSG_POS_X 22
#define LBL_HINT_MSG_POS_Y 10

#define LBL_HINT_MSG_TEXT  L"Enter a valid Grant Name, consisting of 12 characters."

#define TB_INPUT_BOX_POS_X (LBL_HINT_MSG_POS_X + 5)
#define TB_INPUT_BOX_POS_Y (LBL_HINT_MSG_POS_Y + 20)

#define TB_INPUT_BOX_WIDTH 250
#define TB_INPUT_BOX_HEIGHT 10

#define BTN_CONFIRM_POS_X (TB_INPUT_BOX_POS_X + 50)
#define BTN_CONFIRM_POS_Y (TB_INPUT_BOX_POS_Y + 35)

#define BTN_CANCEL_POS_X  (BTN_CONFIRM_POS_X + 85)
#define BTN_CANCEL_POS_Y  (BTN_CONFIRM_POS_Y)

#define MAX_NAME_LEN			12

CGrantNameInputForm::CGrantNameInputForm() : OSHGui::Form()
{

}

void CGrantNameInputForm::InitializeComponent()
{
	SetupMainForm();
}

void CGrantNameInputForm::SetupMainForm()
{
	SetText(L"Grant name");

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
	lblHintMsg->SetText(LBL_HINT_MSG_TEXT);
	lblHintMsg->SetLocation(LBL_HINT_MSG_POS_X, LBL_HINT_MSG_POS_Y);

	//The input box.
	m_tbInput = new TextBox();
	m_tbInput->SetBackColor(Color::Black());
	m_tbInput->SetSize(TB_INPUT_BOX_WIDTH, TB_INPUT_BOX_HEIGHT);
	m_tbInput->SetLocation(TB_INPUT_BOX_POS_X, TB_INPUT_BOX_POS_Y);
	m_tbInput->GetTextChangedEvent() += TextChangedEventHandler(
		std::bind(&CGrantNameInputForm::HandleInputTextChanged, this, std::placeholders::_1));

	//The confirmation button.
	auto btnConfirm = new Button();
	btnConfirm->SetText(L"Confirm");
	btnConfirm->SetSize(btnMediumNoFocus->GetSize().Width, btnMediumNoFocus->GetSize().Height);
	btnConfirm->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnConfirm->SetLocation(BTN_CONFIRM_POS_X, BTN_CONFIRM_POS_Y);
	btnConfirm->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CGrantNameInputForm::HandleConfirmButtonClick, this, std::placeholders::_1)
	);

	auto btnCancel = new Button();
	btnCancel->SetText(L"Cancel");
	btnCancel->SetSize(btnMediumNoFocus->GetSize().Width, btnMediumNoFocus->GetSize().Height);
	btnCancel->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnCancel->SetLocation(BTN_CANCEL_POS_X, BTN_CANCEL_POS_Y);
	btnCancel->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CGrantNameInputForm::HandleCancelButtonClick, this, std::placeholders::_1)
	);

	this->GetFormClosingEvent() += FormClosingEventHandler(
		std::bind(&CGrantNameInputForm::HandleFormClosing, this, std::placeholders::_1));

	AddControl(lblHintMsg);
	AddControl(m_tbInput);
	AddControl(btnConfirm);
	AddControl(btnCancel);
}

bool CGrantNameInputForm::GetIsTextBoxFocused() const
{
	return m_tbInput->GetIsFocused();
}

void CGrantNameInputForm::HandleConfirmButtonClick(Control* ctrl)
{
	printf("%s entered\n", __FUNCTION__);


	std::wstring tmp = m_tbInput->GetText();

	this->SendNameChangeReqMsg(std::string(tmp.begin(), tmp.end()));
	m_tbInput->SetText(L"");
	this->Close();
}

void CGrantNameInputForm::HandleCancelButtonClick(Control* ctrl)
{
	printf("%s entered\n", __FUNCTION__);
	m_tbInput->SetText(L"");
	this->Close();
}

void CGrantNameInputForm::HandleInputTextChanged(Control* ctrl)
{
	printf("%s entered\n", __FUNCTION__);
	std::wstring str = m_tbInput->GetText();


	if (str.length() > MAX_NAME_LEN)
	{
		str.pop_back();
		m_tbInput->SetText(str);
	}
}

void CGrantNameInputForm::HandleFormClosing(Control* ctrl)
{
	printf("%s entered\n", __FUNCTION__);

	m_tbInput->SetText(L"");
}


void CGrantNameInputForm::SendNameChangeReqMsg(const std::string& name)
{
	auto pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
	pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::CHANGE_GRANT_NAME);
	pMsg->WriteStringA(name);
	pMsg->Send();
}

#endif