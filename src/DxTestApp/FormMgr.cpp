#include "pch.h"
#include "FormMgr.h"

#include "MainMenuForm.h"
#include "TitleManagerForm.h"
#include "GrantNameInputForm.h"

#include "oshgui/OSHGui.hpp"

std::shared_ptr<CMainMenuForm> CFormMgr::s_mainMenuForm;
std::shared_ptr<CTitleManagerForm> CFormMgr::s_titleMgrForm;
std::shared_ptr<CGrantNameInputForm> CFormMgr::s_grantNameInputForm;

void CFormMgr::Initialize()
{
	s_mainMenuForm = std::make_shared<CMainMenuForm>();
	s_titleMgrForm = std::make_shared<CTitleManagerForm>();
	s_grantNameInputForm = std::make_shared<CGrantNameInputForm>();

	s_mainMenuForm->InitializeComponent();
	s_titleMgrForm->InitializeComponent();
	s_grantNameInputForm->InitializeComponent();
}

std::shared_ptr<CMainMenuForm> CFormMgr::GetMainForm()
{
	return s_mainMenuForm;
}

std::shared_ptr<CTitleManagerForm> CFormMgr::GetTitleManagerForm()
{
	return s_titleMgrForm;
}

std::shared_ptr<CGrantNameInputForm> CFormMgr::GetGrantNameInputForm()
{
	return s_grantNameInputForm;
}

void CFormMgr::ToggleMainForm(bool show)
{
	auto form = GetMainForm();

	if (show)
	{
		form->SetVisible(true);
		form->SetEnabled(true);
		form->Show(form);
	}
	else
	{
		form->Close();
	}
}

void CFormMgr::ToggleTitleMgrForm(bool show)
{
	auto form = GetTitleManagerForm();

	if (show)
	{
		form->SetVisible(true);
		form->SetEnabled(true);
		form->Show(form);
	}
	else
	{
		form->Close();
	}
}

void CFormMgr::ToggleGrantNameInputForm(bool show)
{
	auto form = GetGrantNameInputForm();

	if (show)
	{
		form->SetVisible(true);
		form->SetEnabled(true);
		form->Show(form);
	}
	else
	{
		form->Close();
	}
}

void CFormMgr::CloseAllForms()
{
	//Closing main form from here would cause a overlap since closing event is 
	//fired on Close call.
	ToggleTitleMgrForm(false);
	ToggleGrantNameInputForm(false);
}