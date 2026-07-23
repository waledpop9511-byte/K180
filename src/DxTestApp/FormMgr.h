#pragma once
#include "pch.h"


class CMainMenuForm;
class CTitleManagerForm;
class CGrantNameInputForm;

class CFormMgr
{
private:
	static std::shared_ptr<CMainMenuForm> s_mainMenuForm;
	static std::shared_ptr<CTitleManagerForm> s_titleMgrForm;
	static std::shared_ptr<CGrantNameInputForm> s_grantNameInputForm;

public:

	static void Initialize();

	static std::shared_ptr<CMainMenuForm> GetMainForm();
	static std::shared_ptr<CTitleManagerForm> GetTitleManagerForm();
	static std::shared_ptr<CGrantNameInputForm> GetGrantNameInputForm();

	static void ToggleMainForm(bool show);
	static void ToggleTitleMgrForm(bool show);
	static void ToggleGrantNameInputForm(bool show);
	static void CloseAllForms();
};