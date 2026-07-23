#include "pch.h"
#include "FormMgr.h"

#include "DummyForm.h"
#include "MainMenuForm.h"
#include "TitleManagerForm.h"
#include "GrantNameInputForm.h"
#include "UniqueHistoryForm.h"
#include "DynamicRankingForm.h"
#include "FortressGuildRankForm.h"
#include "FortressPlayerRankForm.h"
#include "UniqueDmgForm.h"
#include "StaticMenuForm.h"
#include "PinEntryForm.h"
#include "PinChangeForm.h"
#include "PinCreateForm.h"
#include "ExitGameQuestionForm.h"
#include "PinWideMsgForm.h"
#include "ItemChestForm.h"
#include "EventScheduleForm.h"
#include "TimerWndSmall.h"
#include "TeleportConfirmMsgBox.h"

#include "oshgui/OSHGui.hpp"

#ifdef ENABLE_GUI_SYSTEM

std::map<E_FORM_TYPE, std::shared_ptr<OSHGui::Form>> CFormMgr::s_mapForms;

void CFormMgr::Setup()
{
	auto pDummyForm = std::make_shared<CDummyForm>();
	auto pMainMenuForm = std::make_shared<CMainMenuForm>();
	auto pTitleMgrForm = std::make_shared<CTitleManagerForm>();
	auto pGrantNameInputForm = std::make_shared<CGrantNameInputForm>();
	auto pUniqueHistoryForm = std::make_shared<CUniqueHistoryForm>();
	auto pDynamicRankingForm = std::make_shared<CDynamicRankingForm>();
	auto pFortressGuildRankingForm = std::make_shared<CFortressGuildRankForm>();
	auto pFortressPlayerRankingForm = std::make_shared<CFortressPlayerRankForm>();
	auto pUniqueDmgForm = std::make_shared<CUniqueDmgForm>();
	auto pStaticMenuForm = std::make_shared<CStaticMenuForm>();
	auto pPinEntryForm = std::make_shared<CPinEntryForm>();
	auto pPinChangeForm = std::make_shared<CPinChangeForm>();
	auto pPinCreateForm = std::make_shared<CPinCreateForm>();
	auto pExitGameQuestionForm = std::make_shared<CExitGameQuestionForm>();
	auto pPinWideMsgForm = std::make_shared<CPinWideMsgForm>();
	auto pItemChestForm = std::make_shared<CItemChestForm>();
	auto pEventScheduleForm = std::make_shared<CEventScheduleForm>();
	auto pEvTimerSmallForm = std::make_shared<CTimerWndSmall>();
	auto pTpConfirmForm = std::make_shared<CTeleportConfirmMsgBox>();

	pDummyForm->InitializeComponent();
	pMainMenuForm->InitializeComponent();
	pTitleMgrForm->InitializeComponent();
	pGrantNameInputForm->InitializeComponent();
	pUniqueHistoryForm->InitializeComponent();
	pDynamicRankingForm->InitializeComponent();
	pFortressGuildRankingForm->InitializeComponent();
	pFortressPlayerRankingForm->InitializeComponent();
	pUniqueDmgForm->InitializeComponent();
	pStaticMenuForm->InitializeComponent();
	pPinEntryForm->InitializeComponent();
	pPinChangeForm->InitializeComponent();
	pPinCreateForm->InitializeComponent();
	pExitGameQuestionForm->InitializeComponent();
	pPinWideMsgForm->InitializeComponent();
	pItemChestForm->InitializeComponent();
	pEventScheduleForm->InitializeComponent();
	pEvTimerSmallForm->InitializeComponent();
	pTpConfirmForm->InitializeComponent();

	//Secondary password system


	s_mapForms[E_FORM_TYPE::DUMMY_FORM] = pDummyForm;
	s_mapForms[E_FORM_TYPE::MAIN_MENU] = pMainMenuForm;
	s_mapForms[E_FORM_TYPE::TITLE_MANAGER] = pTitleMgrForm;
	s_mapForms[E_FORM_TYPE::GRANT_NAME_INPUT] = pGrantNameInputForm;
	s_mapForms[E_FORM_TYPE::UNIQUE_HISTORY] = pUniqueHistoryForm;
	s_mapForms[E_FORM_TYPE::DYNAMIC_RANKING] = pDynamicRankingForm;
	s_mapForms[E_FORM_TYPE::FORTRESS_GUILD_RANK_INFO] = pFortressGuildRankingForm;
	s_mapForms[E_FORM_TYPE::FORTRESS_PLAYER_RANK_INFO] = pFortressPlayerRankingForm;
	s_mapForms[E_FORM_TYPE::UNIQUE_DAMAGE] = pUniqueDmgForm;
	s_mapForms[E_FORM_TYPE::STATIC_MENU] = pStaticMenuForm;
	s_mapForms[E_FORM_TYPE::PIN_ENTRY] = pPinEntryForm;
	s_mapForms[E_FORM_TYPE::PIN_CHANGE] = pPinChangeForm;
	s_mapForms[E_FORM_TYPE::PIN_CREATE] = pPinCreateForm;
	s_mapForms[E_FORM_TYPE::EXIT_GAME_QUESTION] = pExitGameQuestionForm;
	s_mapForms[E_FORM_TYPE::PIN_WIDE_MSG] = pPinWideMsgForm;
	s_mapForms[E_FORM_TYPE::ITEM_CHEST] = pItemChestForm;
	s_mapForms[E_FORM_TYPE::EVENT_SCHEDULE] = pEventScheduleForm;
	s_mapForms[E_FORM_TYPE::EV_TIMER_SMALL] = pEvTimerSmallForm;
	s_mapForms[E_FORM_TYPE::TELEPORT_CONFIRM_BOX] = pTpConfirmForm;
}

void CFormMgr::ShowPinWideMsgFormDialog()
{
	auto form = CFormMgr::GetForm<CPinWideMsgForm>(E_FORM_TYPE::PIN_WIDE_MSG);
	form->ShowDialog(form);
}

void CFormMgr::ToggleForm(E_FORM_TYPE type, bool show)
{
	try
	{
		auto dummy = CFormMgr::GetForm<CDummyForm>(E_FORM_TYPE::DUMMY_FORM);
		dummy->Focus();

		std::shared_ptr<OSHGui::Form> form = CFormMgr::GetForm<OSHGui::Form>(type);
		CFormMgr::ToggleForm(form, show);
	}
	catch (...)
	{

	}
}

void CFormMgr::CloseAllForms()
{
	try
	{
		//Closing main form from here would cause a overlap since closing event is 
		//fired on Close call.
		ToggleForm(E_FORM_TYPE::TITLE_MANAGER, false);
		ToggleForm(E_FORM_TYPE::GRANT_NAME_INPUT, false);
		ToggleForm(E_FORM_TYPE::DYNAMIC_RANKING, false);
		ToggleForm(E_FORM_TYPE::MAIN_MENU, false);
		ToggleForm(E_FORM_TYPE::FORTRESS_GUILD_RANK_INFO, false);
		ToggleForm(E_FORM_TYPE::FORTRESS_PLAYER_RANK_INFO, false);
		ToggleForm(E_FORM_TYPE::UNIQUE_DAMAGE, false);
		ToggleForm(E_FORM_TYPE::UNIQUE_HISTORY, false);
		ToggleForm(E_FORM_TYPE::STATIC_MENU, false);
		ToggleForm(E_FORM_TYPE::PIN_ENTRY, false);
		ToggleForm(E_FORM_TYPE::PIN_CHANGE, false);
		ToggleForm(E_FORM_TYPE::PIN_CREATE, false);
		ToggleForm(E_FORM_TYPE::EXIT_GAME_QUESTION, false);
		ToggleForm(E_FORM_TYPE::PIN_WIDE_MSG, false);
		ToggleForm(E_FORM_TYPE::ITEM_CHEST, false);
		ToggleForm(E_FORM_TYPE::EVENT_SCHEDULE, false);
		ToggleForm(E_FORM_TYPE::EV_TIMER_SMALL, false);
		ToggleForm(E_FORM_TYPE::TELEPORT_CONFIRM_BOX, false);
	}
	catch (...)
	{

	}
}

void CFormMgr::CloseAllFormsExceptMenu()
{
	try
	{
		ToggleForm(E_FORM_TYPE::TITLE_MANAGER, false);
		ToggleForm(E_FORM_TYPE::GRANT_NAME_INPUT, false);
		ToggleForm(E_FORM_TYPE::DYNAMIC_RANKING, false);
		ToggleForm(E_FORM_TYPE::FORTRESS_GUILD_RANK_INFO, false);
		ToggleForm(E_FORM_TYPE::FORTRESS_PLAYER_RANK_INFO, false);
		ToggleForm(E_FORM_TYPE::UNIQUE_DAMAGE, false);
		ToggleForm(E_FORM_TYPE::UNIQUE_HISTORY, false);
		ToggleForm(E_FORM_TYPE::PIN_ENTRY, false);
		ToggleForm(E_FORM_TYPE::PIN_CHANGE, false);
		ToggleForm(E_FORM_TYPE::PIN_CREATE, false);
		ToggleForm(E_FORM_TYPE::EXIT_GAME_QUESTION, false);
		ToggleForm(E_FORM_TYPE::PIN_WIDE_MSG, false);
		ToggleForm(E_FORM_TYPE::ITEM_CHEST, false);
		ToggleForm(E_FORM_TYPE::EVENT_SCHEDULE, false);
		ToggleForm(E_FORM_TYPE::EV_TIMER_SMALL, false);
		ToggleForm(E_FORM_TYPE::TELEPORT_CONFIRM_BOX, false);
	}
	catch (...)
	{

	}
}


void CFormMgr::CloseAllFormsExceptStaticMenu()
{
	try
	{
		ToggleForm(E_FORM_TYPE::TITLE_MANAGER, false);
		ToggleForm(E_FORM_TYPE::GRANT_NAME_INPUT, false);
		ToggleForm(E_FORM_TYPE::DYNAMIC_RANKING, false);
		ToggleForm(E_FORM_TYPE::MAIN_MENU, false);
		ToggleForm(E_FORM_TYPE::FORTRESS_GUILD_RANK_INFO, false);
		ToggleForm(E_FORM_TYPE::FORTRESS_PLAYER_RANK_INFO, false);
		ToggleForm(E_FORM_TYPE::UNIQUE_DAMAGE, false);
		ToggleForm(E_FORM_TYPE::UNIQUE_HISTORY, false);
		ToggleForm(E_FORM_TYPE::PIN_ENTRY, false);
		ToggleForm(E_FORM_TYPE::PIN_CHANGE, false);
		ToggleForm(E_FORM_TYPE::PIN_CREATE, false);
		ToggleForm(E_FORM_TYPE::EXIT_GAME_QUESTION, false);
		ToggleForm(E_FORM_TYPE::PIN_WIDE_MSG, false);
		ToggleForm(E_FORM_TYPE::ITEM_CHEST, false);
		ToggleForm(E_FORM_TYPE::EVENT_SCHEDULE, false);
		ToggleForm(E_FORM_TYPE::EV_TIMER_SMALL, false);
		ToggleForm(E_FORM_TYPE::TELEPORT_CONFIRM_BOX, false);
	}
	catch (...)
	{

	}
}

bool CFormMgr::GetIsNonMenuWndOpen()
{
	bool bHasNonMenuFormOpen = false;

	for (auto& formTypeFormPair : s_mapForms)
	{
		if (formTypeFormPair.first == E_FORM_TYPE::STATIC_MENU ||
			formTypeFormPair.first == E_FORM_TYPE::MAIN_MENU)
			continue;

		if (formTypeFormPair.second->GetVisible())
		{
			bHasNonMenuFormOpen = true;
			break;
		}
	}

	return bHasNonMenuFormOpen;
}

bool CFormMgr::GetHasFocusedWindow()
{
	bool bHasFocusedForm = false;

	for (auto& formTypeFormPair : s_mapForms)
	{
		if (!std::is_same<CDummyForm, decltype(formTypeFormPair.second)>())
		{
			if (formTypeFormPair.second->GetIsFocused())
			{
				bHasFocusedForm = true;
				break;
			}
		}
	}

	return bHasFocusedForm;
}

void CFormMgr::SetFormLocationsDependingOnRes()
{
	if (!Application::HasBeenInitialized())
	{
		std::cout << "Trying to set form locations before oshgui  init" << std::endl;
		return;
	}

	//Fortress kill rankings.
	CFormMgr::GetForm<CFortressGuildRankForm>(E_FORM_TYPE::FORTRESS_GUILD_RANK_INFO)->SetLocationDependingOnRes();
	CFormMgr::GetForm<CFortressPlayerRankForm>(E_FORM_TYPE::FORTRESS_PLAYER_RANK_INFO)->SetLocationDependingOnRes();

	//Damage meter.
	CFormMgr::GetForm<CUniqueDmgForm>(E_FORM_TYPE::UNIQUE_DAMAGE)->SetLocationDependingOnRes();

	//Static menu.
	CFormMgr::GetForm<CStaticMenuForm>(E_FORM_TYPE::STATIC_MENU)->SetLocationDependingOnRes();

	//PIN system.
	CFormMgr::GetForm<CPinEntryForm>(E_FORM_TYPE::PIN_ENTRY)->SetLocationDependingOnRes();
	CFormMgr::GetForm<CPinChangeForm>(E_FORM_TYPE::PIN_CHANGE)->SetLocationDependingOnRes();
	CFormMgr::GetForm<CPinCreateForm>(E_FORM_TYPE::PIN_CREATE)->SetLocationDependingOnRes();
	CFormMgr::GetForm<CPinCreateForm>(E_FORM_TYPE::PIN_WIDE_MSG)->SetLocationDependingOnRes();

	CFormMgr::GetForm<CItemChestForm>(E_FORM_TYPE::ITEM_CHEST)->SetLocationDependingOnRes();

	CFormMgr::GetForm<CTimerWndSmall>(E_FORM_TYPE::EV_TIMER_SMALL)->SetLocationDependingOnRes();
	CFormMgr::GetForm<CTeleportConfirmMsgBox>(E_FORM_TYPE::TELEPORT_CONFIRM_BOX)->SetLocationDependingOnRes();
}

bool CFormMgr::GetHasFocusedTextBox()
{
	if (CFormMgr::GetForm<CGrantNameInputForm>(E_FORM_TYPE::GRANT_NAME_INPUT)->GetIsTextBoxFocused())
	{
		printf("has focused\n");
		return true;
	}
		
	return false;
}

//a hack to remove focus from other forms. fucking oshgui.
void CFormMgr::FocusDummyForm()
{
	CFormMgr::GetForm<CDummyForm>(E_FORM_TYPE::DUMMY_FORM)->Focus();
}

void CFormMgr::ToggleForm(std::shared_ptr<OSHGui::Form> form, bool show)
{
	form->SetVisible(show);
	form->SetEnabled(show);
	form->SetIsFocused(false);

	if (show)
		form->Show(form);
	else form->Close();
}

E_FORM_TYPE CFormMgr::GetFocusedFormType()
{
	auto eRes = E_FORM_TYPE::NONE;

	for (auto& form : s_mapForms)
	{
		//printf("Form %d -> visible = %d, focused = %d\n", form.first, form.second->GetVisible(), form.second->GetIsFocused());

		if (form.first == E_FORM_TYPE::STATIC_MENU || form.first == E_FORM_TYPE::MAIN_MENU)
			continue;

		printf("form %d isvisible %d isinside %d\n", form.first, form.second->GetVisible(), form.second->GetIsInside());

		if (form.second->GetVisible())
		{
			eRes = form.first;
			break;
		}
	}

	return eRes;
}

#endif