#include "pch.h"
#include "PinChangeForm.h"
#include "PinHelper.h"
#include "MsgStreamBuffer.h"
#include "GEffSoundBody.h"
#include "GraphicsMgr.h"

#ifdef ENABLE_GUI_SYSTEM

#define DEFAULT_INPUT_HIGHLIGHT_COLOR Color::FromRGB(40, 40, 40)
CPinChangeForm::CPinChangeForm() : OSHGui::Form()
{

}

void CPinChangeForm::InitializeComponent()
{
	SetName("PinChangeForm");
	SetText(L"Change Secondary Password");

	//Get resources.
	ImagePtr mainFrameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_PIN_CHANGE);

	ImagePtr btnMediumNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_NOFOCUS);
	ImagePtr btnMediumFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_FOCUS);
	ImagePtr btnMediumPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_PRESS);

	ImagePtr blankCloseBtn = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::TRANSPERENT_BLANK_1PX);
#if 1 == 0
	ImagePtr closeBtnNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS);
	ImagePtr closeBtnFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS);
	ImagePtr closeBtnPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_PRESS);
#endif

	ImagePtr btnWideFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_FOCUS);
	ImagePtr btnWideNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_NO_FOCUS);


	SetCloseButtonImage(blankCloseBtn, blankCloseBtn, blankCloseBtn);
	//SetCloseButtonImage(closeBtnNoFocus, closeBtnFocus, closeBtnPress);
	SetCloseButtonEnabled(false);

	SetFormImage(mainFrameImg);
	SetSize(mainFrameImg->GetSize());
	SetLocation(PointI(300, 300));

	Panel* pinPanel = CPinHelper::CreatePinNumberPanel(
		MouseClickEventHandler(std::bind(&CPinChangeForm::Handle_Num00_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinChangeForm::Handle_Num01_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinChangeForm::Handle_Num02_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinChangeForm::Handle_Num03_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinChangeForm::Handle_Num04_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinChangeForm::Handle_Num05_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinChangeForm::Handle_Num06_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinChangeForm::Handle_Num07_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinChangeForm::Handle_Num08_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinChangeForm::Handle_Num09_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinChangeForm::Handle_NumC_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinChangeForm::Handle_NumRemoveLast_Click, this, std::placeholders::_1))
	);


	pinPanel->SetLocation(PointI(255, 12));
	this->AddControl(pinPanel);



	const int tbWidth = 147;
	const int tbHeight = 26;
	const int tbStartPosX = 14;
	const int tbStartPosY = 16;
	const int tbVerticalSplitPx = 2;
	const int btnDistFromTb = 3;

	//42 68 pos, 147 26 size
	m_btnFirstInput = new Button();
	m_btnFirstInput->SetSize(tbWidth, tbHeight);
	m_btnFirstInput->SetLocation(tbStartPosX, tbStartPosY);
	m_btnFirstInput->SetButtonImage(btnWideFocus, btnWideFocus, btnWideFocus, btnWideFocus);
	m_btnFirstInput->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinChangeForm::Handle_FirstInputButton_Click, this, std::placeholders::_1));
	this->AddControl(m_btnFirstInput);

	m_btnSecondInput = new Button();
	m_btnSecondInput->SetSize(tbWidth, tbHeight);
	m_btnSecondInput->SetLocation(tbStartPosX, (tbStartPosY + tbHeight) + tbVerticalSplitPx);
	m_btnSecondInput->SetButtonImage(btnWideNoFocus, btnWideNoFocus, btnWideNoFocus, btnWideNoFocus);
	m_btnSecondInput->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinChangeForm::Handle_SecondInputButton_Click, this, std::placeholders::_1));

	this->AddControl(m_btnSecondInput);

	m_btnThirdInput = new Button();
	m_btnThirdInput->SetSize(tbWidth, tbHeight);
	m_btnThirdInput->SetLocation(tbStartPosX, (tbStartPosY + (tbHeight * 2) + (tbVerticalSplitPx * 2)));
	m_btnThirdInput->SetButtonImage(btnWideNoFocus, btnWideNoFocus, btnWideNoFocus, btnWideNoFocus);
	m_btnThirdInput->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinChangeForm::Handle_ThirdInputButton_Click, this, std::placeholders::_1));

	this->AddControl(m_btnThirdInput);

	/*
	auto btnConfirmOld = new Button();
	btnConfirmOld->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnConfirmOld->SetLocation(m_btnFirstInput->GetLocation().X + tbWidth + btnDistFromTb, m_btnFirstInput->GetLocation().Y  + tbVerticalSplitPx);
	btnConfirmOld->SetSize(btnMediumNoFocus->GetSize());
	btnConfirmOld->SetText(L"Confirm");
	btnConfirmOld->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinChangeForm::Handle_ConfirmOldPin_Click, this, std::placeholders::_1));

	this->AddControl(btnConfirmOld);
	*/

	auto btnConfirmNew = new Button();
	btnConfirmNew->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnConfirmNew->SetLocation(m_btnThirdInput->GetLocation().X + tbWidth + btnDistFromTb, m_btnThirdInput->GetLocation().Y + tbVerticalSplitPx);
	btnConfirmNew->SetSize(btnMediumNoFocus->GetSize());
	btnConfirmNew->SetText(L"Confirm");
	btnConfirmNew->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinChangeForm::Handle_ConfirmNewPin_Click, this, std::placeholders::_1));

	this->AddControl(btnConfirmNew);

	auto btnCancel = new Button();
	btnCancel->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnCancel->SetSize(btnMediumNoFocus->GetSize());
	btnCancel->SetLocation(340, 235);
	btnCancel->SetText(L"Cancel");
	btnCancel->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinChangeForm::Handle_Cancel_Click, this, std::placeholders::_1));

	this->AddControl(btnCancel);

	m_nFocusedInputIndex = 0;
	m_strFirstInputReal = L"";
	m_strSecondInputReal = L"";
	m_strThirdInputReal = L"";

	this->GetFormClosingEvent() += FormClosingEventHandler(
		std::bind(&CPinChangeForm::HandleOnFormClosing, this, std::placeholders::_1));

}

void CPinChangeForm::SetLocationDependingOnRes()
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

void CPinChangeForm::WritePinNrToFocusedInputBox(int nr)
{
	g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_UI_BTN_A_PATH, 1.0f);

	std::wstring realInput = L"";

	if (m_nFocusedInputIndex == 0)
		realInput = m_strFirstInputReal;
	if (m_nFocusedInputIndex == 1)
		realInput = m_strSecondInputReal;
	if (m_nFocusedInputIndex == 2)
		realInput = m_strThirdInputReal;



	//Test.
	Button* btn = GetLastFocusedInputButton();

	if (realInput.length() >= 8)
		return;


	std::wstringstream ssFake;
	ssFake << btn->GetText();
	ssFake << "*";

	std::wstringstream ssReal;
	ssReal << realInput;
	ssReal << nr;

	std::wstring newPassCharStr = ssFake.str();
	btn->SetText(newPassCharStr);


	if (m_nFocusedInputIndex == 0)
		m_strFirstInputReal = ssReal.str();
	if (m_nFocusedInputIndex == 1)
		m_strSecondInputReal = ssReal.str();
	if (m_nFocusedInputIndex == 2)
		m_strThirdInputReal = ssReal.str();
}

void CPinChangeForm::Handle_FirstInputButton_Click(Control* ctrl)
{
	m_nFocusedInputIndex = 0;

	ImagePtr btnWideFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_FOCUS);
	ImagePtr btnWideNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_NO_FOCUS);

	m_btnFirstInput->SetButtonImage(btnWideFocus, btnWideFocus, btnWideFocus, btnWideFocus);
	m_btnSecondInput->SetButtonImage(btnWideNoFocus, btnWideNoFocus, btnWideNoFocus, btnWideNoFocus);
	m_btnThirdInput->SetButtonImage(btnWideNoFocus, btnWideNoFocus, btnWideNoFocus, btnWideNoFocus);

}

void CPinChangeForm::Handle_SecondInputButton_Click(Control* ctrl)
{
	m_nFocusedInputIndex = 1;

	ImagePtr btnWideFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_FOCUS);
	ImagePtr btnWideNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_NO_FOCUS);

	m_btnFirstInput->SetButtonImage(btnWideNoFocus, btnWideNoFocus, btnWideNoFocus, btnWideNoFocus);
	m_btnSecondInput->SetButtonImage(btnWideFocus, btnWideFocus, btnWideFocus, btnWideFocus);
	m_btnThirdInput->SetButtonImage(btnWideNoFocus, btnWideNoFocus, btnWideNoFocus, btnWideNoFocus);
}

void CPinChangeForm::Handle_ThirdInputButton_Click(Control* ctrl)
{
	m_nFocusedInputIndex = 2;

	ImagePtr btnWideFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_FOCUS);
	ImagePtr btnWideNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_NO_FOCUS);

	m_btnFirstInput->SetButtonImage(btnWideNoFocus, btnWideNoFocus, btnWideNoFocus, btnWideNoFocus);
	m_btnSecondInput->SetButtonImage(btnWideNoFocus, btnWideNoFocus, btnWideNoFocus, btnWideNoFocus);
	m_btnThirdInput->SetButtonImage(btnWideFocus, btnWideFocus, btnWideFocus, btnWideFocus);
}


void CPinChangeForm::Handle_Num00_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(0);
}


void CPinChangeForm::Handle_Num01_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(1);
}

void CPinChangeForm::Handle_Num02_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(2);
}

void CPinChangeForm::Handle_Num03_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(3);
}

void CPinChangeForm::Handle_Num04_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(4);
}

void CPinChangeForm::Handle_Num05_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(5);
}

void CPinChangeForm::Handle_Num06_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(6);
}

void CPinChangeForm::Handle_Num07_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(7);
}

void CPinChangeForm::Handle_Num08_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(8);
}

void CPinChangeForm::Handle_Num09_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(9);
}

void CPinChangeForm::Handle_NumC_Click(Control* ctrl)
{
	g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_UI_BTN_A_PATH, 1.0f);

	Button* btn = GetLastFocusedInputButton();

	if (m_nFocusedInputIndex == 0)
		m_strFirstInputReal = L"";
	if (m_nFocusedInputIndex == 1)
		m_strSecondInputReal = L"";
	if (m_nFocusedInputIndex == 2)
		m_strThirdInputReal = L"";

	btn->SetText(L"");
}

void CPinChangeForm::Handle_NumRemoveLast_Click(Control* ctrl)
{
	g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_UI_BTN_A_PATH, 1.0f);

	std::wstring realInput = L"";
	
	if (m_nFocusedInputIndex == 0)
		realInput = m_strFirstInputReal;
	if (m_nFocusedInputIndex == 1)
		realInput = m_strSecondInputReal;
	if (m_nFocusedInputIndex == 2)
		realInput = m_strThirdInputReal;

	//Test.
	Button* btn = GetLastFocusedInputButton();
	if (btn->GetText().length() == 0)
		return;

	std::wstring fakeStr = btn->GetText();

	fakeStr.pop_back();
	realInput.pop_back();


	if (m_nFocusedInputIndex == 0)
		m_strFirstInputReal = realInput;
	if (m_nFocusedInputIndex == 1)
		m_strSecondInputReal = realInput;
	if (m_nFocusedInputIndex == 2)
		m_strThirdInputReal = realInput;
		
	btn->SetText(fakeStr);
}

void CPinChangeForm::Handle_Close_Click(Control* ctrl)
{
}

void CPinChangeForm::Handle_ConfirmOldPin_Click(Control* ctrl)
{
	printf("first = %s second = %s third = %s\n",
		m_strFirstInputReal.c_str(),
		m_strSecondInputReal.c_str(),
		m_strThirdInputReal.c_str());
}

void CPinChangeForm::Handle_ConfirmNewPin_Click(Control* ctrl)
{
	this->WriteToMsg();
}

void CPinChangeForm::Handle_Cancel_Click(Control* ctrl)
{
	CFormMgr::ToggleForm(E_FORM_TYPE::PIN_CHANGE, false);
}

Button* CPinChangeForm::GetLastFocusedInputButton()
{
	if (m_nFocusedInputIndex == 0)
		return m_btnFirstInput;
	if (m_nFocusedInputIndex == 1)
		return m_btnSecondInput;
	if (m_nFocusedInputIndex == 2)
		return m_btnThirdInput;
	return 0;
}

void CPinChangeForm::WriteToMsg()
{
	CMsgStreamBuffer* pMsg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
	pMsg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::PIN_CHANGE_REQUEST);
	pMsg->WriteStringA(std::string(m_strFirstInputReal.begin(), m_strFirstInputReal.end()));
	pMsg->WriteStringA(std::string(m_strSecondInputReal.begin(), m_strSecondInputReal.end()));
	pMsg->WriteStringA(std::string(m_strThirdInputReal.begin(), m_strThirdInputReal.end()));
	pMsg->Send();	
}

void CPinChangeForm::HandleOnFormClosing(Control* ctrl)
{
	g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_WND_CLOSE_PATH, 1.0f);

	m_btnFirstInput->SetText(L"");
	m_btnSecondInput->SetText(L"");
	m_btnThirdInput->SetText(L"");

	m_strFirstInputReal = std::wstring();
	m_strSecondInputReal = std::wstring();
	m_strThirdInputReal = std::wstring();

	m_btnFirstInput->Focus();
}

void CPinChangeForm::HighlightDefaultInput()
{
	ImagePtr btnWideFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_FOCUS);
	ImagePtr btnWideNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_NO_FOCUS);

	m_btnFirstInput->SetButtonImage(btnWideFocus, btnWideFocus, btnWideFocus, btnWideFocus);
	m_btnSecondInput->SetButtonImage(btnWideNoFocus, btnWideNoFocus, btnWideNoFocus, btnWideNoFocus);
	m_btnThirdInput->SetButtonImage(btnWideNoFocus, btnWideNoFocus, btnWideNoFocus, btnWideNoFocus);
}

#endif

