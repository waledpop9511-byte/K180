#include "pch.h"
#include "PinWideMsgForm.h"

#ifdef ENABLE_GUI_SYSTEM

CPinWideMsgForm::CPinWideMsgForm() : OSHGui::Form()
{

}

void CPinWideMsgForm::InitializeComponent()
{
	SetName("PinWideMsg");

	//Get resources.
	ImagePtr mainFrameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_PIN_MSG_WIDE);
	ImagePtr blankCloseBtnImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::TRANSPERENT_BLANK_1PX);

	ImagePtr btnMediumNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_NOFOCUS);
	ImagePtr btnMediumFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_FOCUS);
	ImagePtr btnMediumPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_PRESS);

	this->SetFormImage(mainFrameImg);
	this->SetCloseButtonEnabled(false);
	this->SetCloseButtonImage(blankCloseBtnImg, blankCloseBtnImg, blankCloseBtnImg);
	this->SetSize(mainFrameImg->GetSize());

	m_lblText1 = new Label();
	m_lblText1->SetLocation(135, 25);
	m_lblText1->SetText(L"Dummy");
	this->AddControl(m_lblText1);

	m_lblText2 = new Label();
	m_lblText2->SetLocation(135, 45);
	m_lblText2->SetText(L"Dummy");
	this->AddControl(m_lblText2);

	m_lblText3 = new Label();
	m_lblText3->SetLocation(135, 65);
	m_lblText3->SetText(L"Dummy");
	this->AddControl(m_lblText3);


	auto btnConfirm = new Button();
	btnConfirm->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnConfirm->SetLocation(275, 79);
	btnConfirm->SetText(L"Confirm");
	btnConfirm->SetSize(btnMediumNoFocus->GetSize());
	btnConfirm->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CPinWideMsgForm::Handle_Confirm_Click, this, std::placeholders::_1));

	this->AddControl(btnConfirm);
}

void CPinWideMsgForm::SetLocationDependingOnRes()
{

}

void CPinWideMsgForm::SetText1(std::wstring text)
{
	m_lblText1->SetText(text);
}

void CPinWideMsgForm::SetText2(std::wstring text)
{
	m_lblText2->SetText(text);
}

void CPinWideMsgForm::SetText3(std::wstring text)
{
	m_lblText3->SetText(text);
}

void CPinWideMsgForm::Handle_Confirm_Click(Control* ctrl)
{
	CFormMgr::ToggleForm(E_FORM_TYPE::PIN_WIDE_MSG, false);
}

#endif