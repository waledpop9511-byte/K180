#include "pch.h"
#include "DummyForm.h"
#include "FormMgr.h"

#ifdef ENABLE_GUI_SYSTEM

CDummyForm::CDummyForm() : OSHGui::Form()
{

}

void CDummyForm::InitializeComponent()
{

}

void CDummyForm::MakeNonInteractable()
{
	//this->SetEnabled(false);
	this->SetVisible(false);
	this->SetBounds(0, 0, 0, 0);

	//CFormMgr::ToggleMainForm(true);
}

#endif