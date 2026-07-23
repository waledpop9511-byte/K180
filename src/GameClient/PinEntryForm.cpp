#include "pch.h"
#include "PinEntryForm.h"
#include "PinHelper.h"
#include "MsgStreamBuffer.h"
#include "GEffSoundBody.h"
#include "GraphicsMgr.h"
#include "PinChangeForm.h"

#ifdef ENABLE_GUI_SYSTEM

#define DEFAULT_INPUT_HIGHLIGHT_COLOR Color::FromRGB(40, 40, 40)

CPinEntryForm::CPinEntryForm() : OSHGui::Form()
{

}

void CPinEntryForm::InitializeComponent()
{
	SetName("PinEntryForm");
	SetText(L"Enter Secondary Password");

	//Get resources.
	ImagePtr mainFrameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_PIN_ENTRY);

#if 1 == 0
	ImagePtr closeBtnNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS);
	ImagePtr closeBtnFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS);
	ImagePtr closeBtnPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_PRESS);
#endif

	ImagePtr btnMediumNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_NOFOCUS);
	ImagePtr btnMediumFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_FOCUS);
	ImagePtr btnMediumPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_PRESS);
	ImagePtr btnMediumDisabled = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_DISABLED);

	ImagePtr blankCloseBtn = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::TRANSPERENT_BLANK_1PX);


	ImagePtr btnWideNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_NO_FOCUS);
	ImagePtr btnWideFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_FOCUS);

	SetCloseButtonImage(blankCloseBtn, blankCloseBtn, blankCloseBtn);
	//SetCloseButtonImage(closeBtnNoFocus, closeBtnFocus, closeBtnPress);

	SetFormImage(mainFrameImg);
	//this->SetAutoSize(true);
	SetSize((int)mainFrameImg->GetSize().Width, (int)mainFrameImg->GetSize().Height);
	SetLocation(PointI(300, 300));

	this->SetCloseButtonEnabled(false);


	this->GetFormClosingEvent() += FormClosingEventHandler(
		std::bind(&CPinEntryForm::Handle_FormClosing, this, std::placeholders::_1));

	Panel* pinPanel = CPinHelper::CreatePinNumberPanel(
		MouseClickEventHandler(std::bind(&CPinEntryForm::Handle_Num00_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinEntryForm::Handle_Num01_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinEntryForm::Handle_Num02_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinEntryForm::Handle_Num03_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinEntryForm::Handle_Num04_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinEntryForm::Handle_Num05_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinEntryForm::Handle_Num06_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinEntryForm::Handle_Num07_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinEntryForm::Handle_Num08_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinEntryForm::Handle_Num09_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinEntryForm::Handle_NumC_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinEntryForm::Handle_NumRemoveLast_Click, this, std::placeholders::_1))
	);


	pinPanel->SetLocation(PointI(255, 12));
	this->AddControl(pinPanel);


	const int tbWidth = 147;
	const int tbHeight = 26;
	const int tbStartPosX = 14;
	const int tbStartPosY = 16;
	const int tbVerticalSplitPx = 2;
	const int btnConfirmDistFromTbPx = 3;

	//42 68 pos, 147 26 size
	m_btnInput = new Button();
	m_btnInput->SetSize(tbWidth, tbHeight);
	m_btnInput->SetLocation(tbStartPosX, tbStartPosY);
	//Only 1 input box, always focused.
	m_btnInput->SetButtonImage(btnWideFocus, btnWideFocus, btnWideFocus, btnWideFocus);

	//m_btnInput->SetBackColor(Color::Black());
	this->AddControl(m_btnInput);
	 
	m_btnConfirm = new Button();
	m_btnConfirm->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumDisabled);
	m_btnConfirm->SetLocation(m_btnInput->GetLocation().X + tbWidth + btnConfirmDistFromTbPx, m_btnInput->GetLocation().Y);
	m_btnConfirm->SetSize(btnMediumNoFocus->GetSize());
	m_btnConfirm->SetText(L"Xác nhận");
	m_btnConfirm->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinEntryForm::Handle_Confirm_Click, this, std::placeholders::_1));

	this->AddControl(m_btnConfirm);


	m_cbRememberHwid = new CheckBox();
	m_cbRememberHwid->SetLocation(12, 237);
	//m_cbRememberHwid->SetText(L"Ghi nhớ mật khẩu");
	m_cbRememberHwid->SetText(L"test");
	//m_cbRememberHwid->SetText(std::wstring("test"));
	m_cbRememberHwid->SetText(L"Ghi nhớ mật khẩu");

	//TODO: Checked event handlers.
	this->AddControl(m_cbRememberHwid);

	int btnWidth = btnMediumNoFocus->GetSize().Width;

	
	auto btnDisable = new Button();
	btnDisable->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnDisable->SetSize(btnMediumNoFocus->GetSize());
	btnDisable->SetLocation(m_cbRememberHwid->GetSize().Width + m_cbRememberHwid->GetLocation().X + 62, 235);
	btnDisable->SetText(L"Disable");
	btnDisable->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinEntryForm::Handle_DisableClick, this, std::placeholders::_1));
	
	this->AddControl(btnDisable);

	
	auto btnChange = new Button();
	btnChange->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnChange->SetSize(btnMediumNoFocus->GetSize());
	btnChange->SetLocation(btnDisable->GetLocation().X + btnWidth + 4, 235);
	btnChange->SetText(L"Change");
	btnChange->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinEntryForm::Handle_ChangeClick, this, std::placeholders::_1));

	this->AddControl(btnChange);
	
	
	auto btnCancel = new Button();
	btnCancel->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnCancel->SetSize(btnMediumNoFocus->GetSize());
	btnCancel->SetLocation(btnChange->GetLocation().X + btnWidth + 4, 235);
	btnCancel->SetText(L"Hủy bỏ");
	btnCancel->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinEntryForm::Handle_CancelClick, this, std::placeholders::_1));

	this->AddControl(btnCancel);

	m_btnInput->SetText(L"");
	m_strRealInput = L"";
}

void CPinEntryForm::SetLocationDependingOnRes()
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

void CPinEntryForm::Handle_Num00_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(0);
}


void CPinEntryForm::Handle_Num01_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(1);
}

void CPinEntryForm::Handle_Num02_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(2);
}

void CPinEntryForm::Handle_Num03_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(3);
}

void CPinEntryForm::Handle_Num04_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(4);
}

void CPinEntryForm::Handle_Num05_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(5);
}

void CPinEntryForm::Handle_Num06_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(6);
}

void CPinEntryForm::Handle_Num07_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(7);
}

void CPinEntryForm::Handle_Num08_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(8);
}

void CPinEntryForm::Handle_Num09_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(9);
}


void CPinEntryForm::Handle_NumC_Click(Control* ctrl)
{
	g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_UI_BTN_A_PATH, 1.0f);

	m_btnInput->SetText(L"");
	m_strRealInput = L"";
}

void CPinEntryForm::Handle_NumRemoveLast_Click(Control* ctrl)
{
	g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_UI_BTN_A_PATH, 1.0f);

	if (m_strRealInput.length() == 0)
		return;

	m_strRealInput.pop_back();

	std::wstring strFake = m_btnInput->GetText();
	strFake.pop_back();
	m_btnInput->SetText(strFake);
}

void CPinEntryForm::Handle_Confirm_Click(Control* ctrl)
{
	//ctrl->SetBackColor(DEFAULT_INPUT_HIGHLIGHT_COLOR);
	this->WriteToMsg();
}

void CPinEntryForm::Handle_CloseClick(Control* ctrl)
{
	g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_WND_CLOSE_PATH, 1.0f);
	CFormMgr::ToggleForm(E_FORM_TYPE::PIN_ENTRY, false);
}

void CPinEntryForm::Handle_DisableClick(Control* ctrl)
{
	std::cout << "Should disable..." << std::endl;

	auto pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
	pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::ACCOUNT_LOCK_DISABLE);
	pMsg->WriteStringA(std::string(m_strRealInput.begin(), m_strRealInput.end()));
	pMsg->Send();
}

void CPinEntryForm::Handle_ChangeClick(Control* ctrl)
{
	g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_WND_CLOSE_PATH, 1.0f);
	CFormMgr::ToggleForm(E_FORM_TYPE::PIN_ENTRY, false);
	CFormMgr::ToggleForm(E_FORM_TYPE::PIN_CHANGE, true);
	CFormMgr::GetForm<CPinChangeForm>(E_FORM_TYPE::PIN_CHANGE)->SetLocationDependingOnRes();
	CFormMgr::GetForm<CPinChangeForm>(E_FORM_TYPE::PIN_CHANGE)->HighlightDefaultInput();

	//CFormMgr::ToggleForm(E_FORM_TYPE::MAIN_MENU, true);
}

void CPinEntryForm::Handle_CancelClick(Control* ctrl)
{
	g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_WND_CLOSE_PATH, 1.0f);
	CFormMgr::ToggleForm(E_FORM_TYPE::PIN_ENTRY, false);
}

void CPinEntryForm::WritePinNrToFocusedInputBox(int nr)
{
	g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_UI_BTN_A_PATH, 1.0f);

	if (m_strRealInput.length() >= 8)
		return;

	std::wstringstream ssFake;
	ssFake << m_btnInput->GetText();
	ssFake << "*";

	std::wstringstream ssReal;
	ssReal << m_strRealInput;
	ssReal << nr;

	std::wstring newPassCharStr = ssFake.str();
	m_btnInput->SetText(newPassCharStr);

	m_strRealInput = ssReal.str();
}

void CPinEntryForm::WriteToMsg()
{
	CMsgStreamBuffer* pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
	pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::PIN_ENTER_REQUEST);
	pMsg->WriteStringA(std::string(m_strRealInput.begin(), m_strRealInput.end()));
	pMsg->Write<bool>(m_cbRememberHwid->GetChecked());
	pMsg->Send();
}

void CPinEntryForm::Handle_FormClosing(Control* ctrl)
{
	g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_WND_CLOSE_PATH, 1.0f);

	m_btnInput->SetText(L"");
	m_strRealInput = std::wstring();
	m_cbRememberHwid->SetChecked(false);
}

void CPinEntryForm::SetState(bool locked)
{
	m_btnConfirm->SetText(L"Unlock");
	m_btnConfirm->SetEnabled(locked);

}

void CPinEntryForm::HighlightDefaultInput()
{
	//In this form, only 1 input so always highlighted

}

#endif