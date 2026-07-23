#include "pch.h"
#include "DummyForm.h"
#include "FormMgr.h"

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