#include "pch.h"
#include "FormMgr.h"
#include "FormResMgr.h"
#include "ExitGameQuestionForm.h"

#ifdef ENABLE_GUI_SYSTEM

CExitGameQuestionForm::CExitGameQuestionForm() : OSHGui::Form()
{

}

void CExitGameQuestionForm::InitializeComponent()
{
	//Get resources.
	ImagePtr mainFrameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_EXIT_GAME_QUESTION);
	ImagePtr closeBtnNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS);
	ImagePtr closeBtnFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS);
	ImagePtr closeBtnPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_PRESS);

	ImagePtr btnMediumNoFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_NOFOCUS);
	ImagePtr btnMediumFocus = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_FOCUS);
	ImagePtr btnMediumPress = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_PRESS);

	this->SetCloseButtonEnabled(false);

	SetCloseButtonImage(closeBtnNoFocus, closeBtnFocus, closeBtnPress);
	SetFormImage(CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_EXIT_GAME_QUESTION));
	SetSize(mainFrameImg->GetSize().Width, mainFrameImg->GetSize().Height);
	SetLocation(PointI(300, 300));

	Label* lblMsg = new Label();
	lblMsg->SetLocation(100, 25);
	lblMsg->SetText(L"Do you want to exit the game?");
	
	this->AddControl(lblMsg);

	auto btnYes = new Button();
	btnYes->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnYes->SetLocation(100, 50);
	btnYes->SetSize(btnMediumNoFocus->GetSize());
	btnYes->SetText(L"Yes");
	btnYes->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CExitGameQuestionForm::Handle_Yes_Button_Click, this, std::placeholders::_1));

	this->AddControl(btnYes);

	auto btnNo = new Button();
	btnNo->SetButtonImage(btnMediumNoFocus, btnMediumFocus, btnMediumPress, btnMediumNoFocus);
	btnNo->SetLocation(btnYes->GetLocation().X + btnYes->GetSize().Width + 4, btnYes->GetLocation().Y);
	btnNo->SetSize(btnMediumNoFocus->GetSize());
	btnNo->SetText(L"No");
	btnNo->GetMouseClickEvent() += MouseClickEventHandler(
		std::bind(&CExitGameQuestionForm::Handle_No_Button_Click, this, std::placeholders::_1));

	this->AddControl(btnNo);


	//TODO: Click event handlers.
}

void CExitGameQuestionForm::Handle_Yes_Button_Click(Control* ctrl)
{
	ExitProcess(0);
}

void CExitGameQuestionForm::Handle_No_Button_Click(Control* ctrl)
{
	CFormMgr::ToggleForm(E_FORM_TYPE::EXIT_GAME_QUESTION, false);
}

#endif