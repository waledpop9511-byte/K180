#include "pch.h"
#include "TitleManagerForm.h"

void CTitleManagerForm::InitializeComponent()
{
	SetupMainForm();
}

void CTitleManagerForm::SetupMainForm()
{
	SetText("Title manager");

	//Get resources.
	ImagePtr mainFrameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_TITLE_MANAGER);
	ImagePtr closeBtnNoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS);
	ImagePtr closeBtnFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS);

	SetCloseButtonImage(closeBtnNoFocusImg, closeBtnFocusImg, closeBtnNoFocusImg);
	SetFormImage(mainFrameImg);
	SetSize(mainFrameImg->GetSize().Width, mainFrameImg->GetSize().Height);
}