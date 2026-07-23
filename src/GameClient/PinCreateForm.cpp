#include "pch.h"
#include "PinCreateForm.h"
#include "PinHelper.h"
#include "NetCustoms.h"
#include "PinWideMsgForm.h"
#include "GEffSoundBody.h"
#include "GraphicsMgr.h"


#ifdef ENABLE_GUI_SYSTEM
#define DEFAULT_INPUT_HIGHLIGHT_COLOR Color::FromRGB(40, 40, 40)

CPinCreateForm::CPinCreateForm() : OSHGui::Form()
{
}

void CPinCreateForm::InitializeComponent()
{
	m_bFirstOrSecondInputFocused = false;

	SetName("PinCreateForm");
	SetText(L"Create Secondary Password");

	//Get resources.
	ImagePtr mainFrameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_PIN_CREATE);

#if 1 == 0
	ImagePtr closeBtnNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS);
	ImagePtr closeBtnFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS);
	ImagePtr closeBtnPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_PRESS);
#endif

	ImagePtr btnMediumNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_NOFOCUS);
	ImagePtr btnMediumFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_FOCUS);
	ImagePtr btnMediumPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_PRESS);

	ImagePtr blankCloseBtn = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::TRANSPERENT_BLANK_1PX);


	ImagePtr btnWideFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_FOCUS);
	ImagePtr btnWideNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_NO_FOCUS);


	SetCloseButtonImage(blankCloseBtn, blankCloseBtn, blankCloseBtn);
	//SetCloseButtonImage(closeBtnNoFocus, closeBtnFocus, closeBtnPress);
	SetFormImage(mainFrameImg);
	SetSize(mainFrameImg->GetSize());
	SetLocation(PointI(300, 300));
	this->SetCloseButtonEnabled(false);
	
	Panel* pinPanel = CPinHelper::CreatePinNumberPanel(
		MouseClickEventHandler(std::bind(&CPinCreateForm::Handle_Num00_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinCreateForm::Handle_Num01_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinCreateForm::Handle_Num02_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinCreateForm::Handle_Num03_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinCreateForm::Handle_Num04_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinCreateForm::Handle_Num05_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinCreateForm::Handle_Num06_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinCreateForm::Handle_Num07_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinCreateForm::Handle_Num08_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinCreateForm::Handle_Num09_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinCreateForm::Handle_NumC_Click, this, std::placeholders::_1)),
		MouseClickEventHandler(std::bind(&CPinCreateForm::Handle_NumRemoveLast_Click, this, std::placeholders::_1))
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
	m_btnFirstInput = new Button();
	m_btnFirstInput->SetSize(tbWidth, tbHeight);
	m_btnFirstInput->SetLocation(tbStartPosX, tbStartPosY);
	m_btnFirstInput->SetButtonImage(btnWideFocus, btnWideFocus, btnWideFocus, btnWideFocus);
	m_btnFirstInput->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinCreateForm::Handle_FirstInputBoxClick, this, std::placeholders::_1));

	this->AddControl(m_btnFirstInput);

	m_btnSecondInput = new Button();
	m_btnSecondInput->SetSize(tbWidth, tbHeight);
	m_btnSecondInput->SetLocation(tbStartPosX, (tbStartPosY + tbHeight) + tbVerticalSplitPx);
	m_btnFirstInput->SetButtonImage(btnWideNoFocus, btnWideNoFocus, btnWideNoFocus, btnWideNoFocus);
	m_btnSecondInput->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinCreateForm::Handle_SecondInputBoxClick, this, std::placeholders::_1));

	this->AddControl(m_btnSecondInput);


	m_btnConfirm = new Button();
	m_btnConfirm->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	m_btnConfirm->SetLocation(m_btnSecondInput->GetLocation().X + tbWidth + btnConfirmDistFromTbPx, m_btnSecondInput->GetLocation().Y);
	m_btnConfirm->SetSize(btnMediumNoFocus->GetSize());
	m_btnConfirm->SetText(L"Confirm");
	m_btnConfirm->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinCreateForm::Handle_ConfirmClick, this, std::placeholders::_1));

	this->AddControl(m_btnConfirm);

	
	auto btnCancel = new Button();
	btnCancel->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnCancel->SetSize(btnMediumNoFocus->GetSize());
	btnCancel->SetLocation(340, 235);
	btnCancel->SetText(L"Cancel");
	btnCancel->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinCreateForm::Handle_Cancel_Click, this, std::placeholders::_1));

	this->AddControl(btnCancel);

#if 1 == 0
	auto btnClose = new Button();
	btnClose->SetButtonImage(closeBtnNoFocus, closeBtnFocus, closeBtnPress, closeBtnNoFocus);
	btnClose->SetSize(btnMediumNoFocus->GetSize());
	btnClose->SetLocation(404, -22);
	btnClose->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinCreateForm::Handle_Close_Click, this, std::placeholders::_1));


	this->AddControl(btnClose);
#endif

	//For cleaning input boxes.
	this->GetFormClosingEvent() += FormClosingEventHandler(
		std::bind(&CPinCreateForm::Handle_FormClosing, this, std::placeholders::_1));


	m_btnFirstInputRealContent = L"";
	m_btnSecondInputRealContent = L"";

	m_btnFirstInput->Focus();


}

void CPinCreateForm::SetLocationDependingOnRes()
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


void CPinCreateForm::WritePinNrToFocusedInputBox(int nr)
{
	g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_UI_BTN_A_PATH, 1.0f);

	Button* btnFocused = (!m_bFirstOrSecondInputFocused) ? 
		m_btnFirstInput : m_btnSecondInput;

	std::wstring strOldReal = (btnFocused == m_btnFirstInput) ?
		m_btnFirstInputRealContent : m_btnSecondInputRealContent;

	if (strOldReal.length() >= 8)
		return;

	std::wstringstream ssFake;
	ssFake << btnFocused->GetText();
	ssFake << L"*";

	std::wstringstream ssReal;
	ssReal << strOldReal;
	ssReal << nr;

	std::wstring newPassCharStr = ssFake.str();
	btnFocused->SetText(newPassCharStr);

	if (!m_bFirstOrSecondInputFocused)
		m_btnFirstInputRealContent = ssReal.str();
	else m_btnSecondInputRealContent = ssReal.str();

	/*
	if (strcmp(m_btnFirstInputRealContent.c_str(), m_btnSecondInputRealContent.c_str()) != 0)
		m_btnConfirm->SetEnabled(false);
	else m_btnConfirm->SetEnabled(true);
	*/
}


void CPinCreateForm::Handle_FirstInputBoxClick(Control* ctrl)
{
	m_bFirstOrSecondInputFocused = false;

	ImagePtr btnWideFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_FOCUS);
	ImagePtr btnWideNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_NO_FOCUS);

	m_btnFirstInput->SetButtonImage(btnWideFocus, btnWideFocus, btnWideFocus, btnWideFocus);
	m_btnSecondInput->SetButtonImage(btnWideNoFocus, btnWideNoFocus, btnWideNoFocus, btnWideNoFocus);
}

void CPinCreateForm::Handle_SecondInputBoxClick(Control* ctrl)
{
	m_bFirstOrSecondInputFocused = true;

	ImagePtr btnWideFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_FOCUS);
	ImagePtr btnWideNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_NO_FOCUS);

	m_btnFirstInput->SetButtonImage(btnWideNoFocus, btnWideNoFocus, btnWideNoFocus, btnWideNoFocus);
	m_btnSecondInput->SetButtonImage(btnWideFocus, btnWideFocus, btnWideFocus, btnWideFocus);
}


void CPinCreateForm::Handle_Num00_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(0);
}


void CPinCreateForm::Handle_Num01_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(1);
}

void CPinCreateForm::Handle_Num02_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(2);
}

void CPinCreateForm::Handle_Num03_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(3);
}

void CPinCreateForm::Handle_Num04_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(4);
}

void CPinCreateForm::Handle_Num05_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(5);
}

void CPinCreateForm::Handle_Num06_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(6);
}

void CPinCreateForm::Handle_Num07_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(7);
}

void CPinCreateForm::Handle_Num08_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(8);
}

void CPinCreateForm::Handle_Num09_Click(Control* ctrl)
{
	this->WritePinNrToFocusedInputBox(9);
}

void CPinCreateForm::Handle_NumC_Click(Control* ctrl)
{
	g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_UI_BTN_A_PATH, 1.0f);

	Button* btnFocused = (!m_bFirstOrSecondInputFocused) ? m_btnFirstInput : m_btnSecondInput;
	btnFocused->SetText(L"");

	if (btnFocused == m_btnFirstInput)
		m_btnFirstInputRealContent = L"";
	else m_btnSecondInputRealContent = L"";

}

void CPinCreateForm::Handle_NumRemoveLast_Click(Control* ctrl)
{
	g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_UI_BTN_A_PATH, 1.0f);

	Button* btnFocused = (!m_bFirstOrSecondInputFocused) ?
		m_btnFirstInput : m_btnSecondInput;

	std::wstring strReal = (btnFocused == m_btnFirstInput) ?
		m_btnFirstInputRealContent : m_btnSecondInputRealContent;

	if (strReal.length() == 0)
		return;

	strReal.pop_back();

	if (btnFocused == m_btnFirstInput)
	{
		m_btnFirstInputRealContent = strReal;
		std::wstring strFake = m_btnFirstInput->GetText();
		strFake.pop_back();
		m_btnFirstInput->SetText(strFake);
	}
	else
	{
		m_btnSecondInputRealContent = strReal;
		std::wstring strFake = m_btnSecondInput->GetText();
		strFake.pop_back();
		m_btnSecondInput->SetText(strFake);
	}

}

void CPinCreateForm::Handle_ConfirmClick(Control* ctrl)
{
	printf("[Confirm] FirstInputStr (real) = %s, SecondInputStr (real) = %s\n",
		m_btnFirstInputRealContent.c_str(), m_btnSecondInputRealContent.c_str());

#if 1 == 0
	bool pinsMatch = strcmp(m_btnFirstInputRealContent.c_str(), m_btnSecondInputRealContent.c_str()) == 0;
	bool hasEmptyInput = (m_btnFirstInputRealContent.length() == 0 || m_btnSecondInputRealContent.length() == 0);
	bool sizeTooSmall = (m_btnFirstInputRealContent.length() < 8 || m_btnSecondInputRealContent.length() < 8);

	if (hasEmptyInput)
	{
		auto form = CFormMgr::GetForm<CPinWideMsgForm>(E_FORM_TYPE::PIN_WIDE_MSG);
		form->SetText1("You cannot leave the pin empty. The pin must consist of 6 - 8 digits.");
		form->SetText2("");
		form->SetText3("");

		CFormMgr::ShowPinWideMsgFormDialog();
		return;
	}

	//Pins dont match.
	if (!pinsMatch)
	{
		auto form = CFormMgr::GetForm<CPinWideMsgForm>(E_FORM_TYPE::PIN_WIDE_MSG);
		form->SetText1("Pins you entered do not match or are too short. Please, check your input.");
		form->SetText2("The pin must consist of 6 - 8 digits.");
		form->SetText3("");

		CFormMgr::ShowPinWideMsgFormDialog();
		return;
	}

#endif
	CMsgStreamBuffer* pReq = this->WriteToMsg();
	pReq->Send();

	std::cout << "sent pin creation req to filter" << std::endl;
}

void CPinCreateForm::Handle_Cancel_Click(Control* ctrl)
{
	CFormMgr::ToggleForm(E_FORM_TYPE::PIN_CREATE, false);
}

void CPinCreateForm::Handle_Close_Click(Control* ctrl)
{
	CFormMgr::ToggleForm(E_FORM_TYPE::PIN_CREATE, false);
}

CMsgStreamBuffer* CPinCreateForm::WriteToMsg()
{
	auto msg = new CMsgStreamBuffer(MSGID_CLIENT_TO_FILTER);
	msg->Write<E_FILTER_OR_GS_REQ_MSG_TYPE>(E_FILTER_OR_GS_REQ_MSG_TYPE::PIN_CREATE_REQUEST);

	msg->WriteStringA(std::string(m_btnFirstInputRealContent.begin(), m_btnFirstInputRealContent.end()));
	msg->WriteStringA(std::string(m_btnSecondInputRealContent.begin(), m_btnSecondInputRealContent.end()));

	return msg;
}

void CPinCreateForm::Handle_FormClosing(Control* ctrl)
{
	g_pCGEffSoundBody->PlaySoundOnSelf(SND_EFF_WND_CLOSE_PATH, 1.0f);

	m_btnFirstInput->SetText(L"");
	m_btnSecondInput->SetText(L"");
	m_btnFirstInputRealContent = std::wstring();
	m_btnSecondInputRealContent = std::wstring();

	m_btnFirstInput->Focus();
}

void CPinCreateForm::FocusFirstInput()
{
	m_btnFirstInput->Focus();
	//??
	m_btnFirstInput->SetEnabled(false);
	m_btnFirstInput->SetEnabled(true); 
}

void CPinCreateForm::HighlightDefaultInput()
{
	ImagePtr btnWideFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_FOCUS);
	ImagePtr btnWideNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_WIDE_NO_FOCUS);
	m_btnFirstInput->SetButtonImage(btnWideFocus, btnWideFocus, btnWideFocus, btnWideFocus);
	m_btnSecondInput->SetButtonImage(btnWideNoFocus, btnWideNoFocus, btnWideNoFocus, btnWideNoFocus);
}

#endif