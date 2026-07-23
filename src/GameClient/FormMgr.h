#pragma once
#include "pch.h"
#include <OSHGui/OSHGui.hpp>

#ifdef ENABLE_GUI_SYSTEM

class CMainMenuForm;
class CTitleManagerForm;
class CGrantNameInputForm;
class CUniqueHistoryForm;
class CDynamicRankingForm;
class CFortressGuildRankForm;
class CFortressPlayerRankForm;
class CUniqueDmgForm;
class CStaticMenuForm;
class CPinEntryForm;
class CPinChangeForm;
class CPinErrorForm;
class CPinCreateForm;
class CExitGameQuestionForm;
class CPinWideMsgForm;
class CItemChestForm;
class CUniqueDmgNewForm;
class CDummyForm;
class CEventScheduleForm;

enum class E_FORM_TYPE
{
	NONE,
	MAIN_MENU,
	TITLE_MANAGER,
	GRANT_NAME_INPUT,
	UNIQUE_HISTORY,
	DYNAMIC_RANKING,
	FORTRESS_GUILD_RANK_INFO,
	FORTRESS_PLAYER_RANK_INFO,
	UNIQUE_DAMAGE,
	STATIC_MENU,
	PIN_ENTRY,
	PIN_CHANGE,
	PIN_ERROR,
	PIN_CREATE,
	EXIT_GAME_QUESTION,
	PIN_WIDE_MSG,
	ITEM_CHEST,
	EVENT_SCHEDULE,
	DUMMY_FORM,
	EV_TIMER_SMALL,
	TELEPORT_CONFIRM_BOX
};

class CFormMgr
{
private:
	static std::map<E_FORM_TYPE, std::shared_ptr<OSHGui::Form>> s_mapForms;

	static void ToggleForm(std::shared_ptr<OSHGui::Form> form, bool show);
public:
	static void Setup();

	template<typename T>
	static std::shared_ptr<T> GetForm(E_FORM_TYPE type)
	{
		std::shared_ptr<T> res = std::static_pointer_cast<T>(s_mapForms[type]);
		return res;
	}

	static void ShowPinWideMsgFormDialog();
	static void ToggleForm(E_FORM_TYPE type, bool show);

	static void SetFormLocationsDependingOnRes();
	static bool GetHasFocusedWindow();
	static bool GetHasFocusedTextBox();
	
	static void CloseAllForms();
	static void CloseAllFormsExceptMenu();
	static void CloseAllFormsExceptStaticMenu();

	static bool GetIsNonMenuWndOpen();


	//a hack to remove focus from other forms. fucking oshgui.
	static void FocusDummyForm();

	static E_FORM_TYPE GetFocusedFormType();

};

#endif