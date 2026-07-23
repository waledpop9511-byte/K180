#include "pch.h"
#include "GrantNameInputForm.h"
#include "FormResMgr.h"

#define LBL_HINT_MSG_POS_X 22
#define LBL_HINT_MSG_POS_Y 10

#define LBL_HINT_MSG_TEXT  "Enter a valid Grant Name, consisting of 12 characters."

#define TB_INPUT_BOX_POS_X (LBL_HINT_MSG_POS_X + 5)
#define TB_INPUT_BOX_POS_Y (LBL_HINT_MSG_POS_Y + 20)

#define TB_INPUT_BOX_WIDTH 250
#define TB_INPUT_BOX_HEIGHT 10

#define BTN_CONFIRM_POS_X (TB_INPUT_BOX_POS_X + 50)
#define BTN_CONFIRM_POS_Y (TB_INPUT_BOX_POS_Y + 35)

#define BTN_CANCEL_POS_X  (BTN_CONFIRM_POS_X + 85)
#define BTN_CANCEL_POS_Y  (BTN_CONFIRM_POS_Y)

void CGrantNameInputForm::InitializeComponent()
{
	SetupMainForm();
}

void CGrantNameInputForm::SetupMainForm()
{
	SetText("Grant name");

	//Get resources.
	ImagePtr mainFrameImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::FORM_SMALL_MENU);
	ImagePtr closeBtnNoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS);
	ImagePtr closeBtnFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS);
	ImagePtr confirmBtnImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_NOFOCUS);
	ImagePtr cancelBtnImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_NOFOCUS);

	SetCloseButtonImage(closeBtnNoFocusImg, closeBtnFocusImg, closeBtnNoFocusImg);
	SetFormImage(mainFrameImg);
	SetSize(mainFrameImg->GetSize().Width, mainFrameImg->GetSize().Height);


	//The hint message.
	auto lblHintMsg = new Label();
	lblHintMsg->SetText(LBL_HINT_MSG_TEXT);
	lblHintMsg->SetLocation(LBL_HINT_MSG_POS_X, LBL_HINT_MSG_POS_Y);

	//The input box.
	auto tbInputBox = new TextBox();
	tbInputBox->SetBackColor(Color::Black());
	tbInputBox->SetSize(TB_INPUT_BOX_WIDTH, TB_INPUT_BOX_HEIGHT);
	tbInputBox->SetLocation(TB_INPUT_BOX_POS_X, TB_INPUT_BOX_POS_Y);

	//The confirmation button.
	auto btnConfirm = new Button();
	btnConfirm->SetText("Confirm");
	btnConfirm->SetSize(confirmBtnImg->GetSize().Width, confirmBtnImg->GetSize().Height);
	btnConfirm->SetButtonImage(confirmBtnImg, confirmBtnImg, confirmBtnImg, confirmBtnImg);
	btnConfirm->SetLocation(BTN_CONFIRM_POS_X, BTN_CONFIRM_POS_Y);

	auto btnCancel = new Button();
	btnCancel->SetText("Cancel");
	btnCancel->SetSize(cancelBtnImg->GetSize().Width, cancelBtnImg->GetSize().Height);
	btnCancel->SetButtonImage(cancelBtnImg, cancelBtnImg, cancelBtnImg, cancelBtnImg);
	btnCancel->SetLocation(BTN_CANCEL_POS_X, BTN_CANCEL_POS_Y);

	AddControl(lblHintMsg);
	AddControl(tbInputBox);
	AddControl(btnConfirm);
	AddControl(btnCancel);
}