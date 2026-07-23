#include "pch.h"
#include "FormResMgr.h"
#include "PackFileMgr.h"
#include <Shlwapi.h>
#pragma comment(lib, "shlwapi.lib")

#ifdef ENABLE_GUI_SYSTEM

__GUI_ELEM_TYPE_PATH_MAP CFormResMgr::s_mapElemTypePath;
__GUI_ELEM_TYPE_IMG_PTR_MAP CFormResMgr::s_mapElemTypeImgPtr;

using namespace OSHGui;
using namespace OSHGui::Drawing;
using namespace OSHGui::Misc;


void CFormResMgr::Setup()
{
	//Close form button.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\btn_close_nofocus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS] = CFormResMgr::BuildFullPath("ui\\btn_close_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_CLOSE_PRESS] = CFormResMgr::BuildFullPath("ui\\btn_close_press.ddj");

	//Sys menu.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SYSMENU_WIDE_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\btn_sysmenu_wide_nofocus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_MAIN_MENU] = CFormResMgr::BuildFullPath("ui\\sysmenu_main.ddj");

	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SYSMENU_GRANT_NAME] = CFormResMgr::BuildFullPath("ui\\sysmenu_grant_name_icon.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SYSMENU_TITLE] = CFormResMgr::BuildFullPath("ui\\sysmenu_titles_icon.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SYSMENU_UNIQUE_HISTORY] = CFormResMgr::BuildFullPath("ui\\sysmenu_unique_history_icon.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SYSMENU_DYNAMIC_RANKING] = CFormResMgr::BuildFullPath("ui\\sysmenu_dynamic_ranking_icon.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SYSMENU_ITEM_CHEST] = CFormResMgr::BuildFullPath("ui\\sysmenu_item_chest_icon.ddj");

	//Discord (social) icons.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::DISCORD_ICON_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\discord_icon_nofocus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::DISCORD_ICON_FOCUS] = CFormResMgr::BuildFullPath("ui\\discord_icon_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::DISCORD_ICON_PRESS] = CFormResMgr::BuildFullPath("ui\\discord_icon_press.ddj");

	//Facebook (social) icons.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FACEBOOK_ICON_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\facebook_icon_nofocus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FACEBOOK_ICON_FOCUS] = CFormResMgr::BuildFullPath("ui\\facebook_icon_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FACEBOOK_ICON_PRESS] = CFormResMgr::BuildFullPath("ui\\facebook_icon_press.ddj");

	//Title manager.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_TITLE_MANAGER] = CFormResMgr::BuildFullPath("ui\\title_mgr_main_frame.ddj");

	s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_SMALL_MENU] = CFormResMgr::BuildFullPath("ui\\wnd_small_with_frame.ddj");

	s_mapElemTypePath[E_GUI_ELEM_TYPE::TEXTBOX_BACKGROUND_IMG] = CFormResMgr::BuildFullPath("ui\\img_input_box_background.ddj");

	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_MEDIUM_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\btn_medium_nofocus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_MEDIUM_FOCUS] = CFormResMgr::BuildFullPath("ui\\btn_medium_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_MEDIUM_PRESS] = CFormResMgr::BuildFullPath("ui\\btn_medium_press.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_MEDIUM_DISABLED] = CFormResMgr::BuildFullPath("ui\\btn_medium_disabled.ddj");

	//Unique history form.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_UNIQUE_HISTORY] = CFormResMgr::BuildFullPath("ui\\unique_history_frame.ddj");

	// < button.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SMALL_LEFT_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\btn_small_left_nofocus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SMALL_LEFT_FOCUS] = CFormResMgr::BuildFullPath("ui\\btn_small_left_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SMALL_LEFT_PRESS] = CFormResMgr::BuildFullPath("ui\\btn_small_left_press.ddj");

	// > button.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SMALL_RIGHT_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\btn_small_right_nofocus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SMALL_RIGHT_FOCUS] = CFormResMgr::BuildFullPath("ui\\btn_small_right_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SMALL_RIGHT_PRESS] = CFormResMgr::BuildFullPath("ui\\btn_small_right_press.ddj");

	//Tab page btn.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_TAB_PAGE_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\btn_tab_page_nofocus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_TAB_PAGE_FOCUS] = CFormResMgr::BuildFullPath("ui\\btn_tab_page_focus.ddj");

	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_TAB_PAGE_SMALL_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\btn_tab_page_small_nofocus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_TAB_PAGE_SMALL_FOCUS] = CFormResMgr::BuildFullPath("ui\\btn_tab_page_small_focus.ddj");

	//Dynamic ranking window.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_DYNAMIC_RANKING] = CFormResMgr::BuildFullPath("ui\\ranking_main_frame.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PANEL_DYNAMIC_RANKING_UNIQUES] = CFormResMgr::BuildFullPath("ui\\unique_ranking_main_panel.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PANEL_DYNAMIC_RANKING_JOB] = CFormResMgr::BuildFullPath("ui\\job_ranking_main_panel.ddj");

	//Fortress ranking windows.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_FORTRESS_GUILD_RANKING] = CFormResMgr::BuildFullPath("ui\\fort_guild_kill_rank_frame.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_FORTRESS_PLAYER_RANKING] = CFormResMgr::BuildFullPath("ui\\fort_player_kill_rank_frame.ddj");

	s_mapElemTypePath[E_GUI_ELEM_TYPE::TRANSPERENT_BLANK_1PX] = CFormResMgr::BuildFullPath("ui\\transperent_blank_1px.ddj");

	//Unique damage.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_UNIQUE_DPS] = CFormResMgr::BuildFullPath("ui\\unique_dps_frame.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::UNIQUE_ICON] = CFormResMgr::BuildFullPath("ui\\unique_icon.ddj");

	//Main menu..
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SYSMENU_MAIN_ICON_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\main_menu_icon_nofocus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SYSMENU_MAIN_ICON_FOCUS] = CFormResMgr::BuildFullPath("ui\\main_menu_icon_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SYSMENU_MAIN_ICON_PRESS] = CFormResMgr::BuildFullPath("ui\\main_menu_icon_press.ddj");

	//Pin system.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_PIN_ENTRY] = CFormResMgr::BuildFullPath("ui\\pin\\pin_entry_main_frame.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_PIN_CHANGE] = CFormResMgr::BuildFullPath("ui\\pin\\pin_change_main_frame.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_PIN_MSG_WIDE] = CFormResMgr::BuildFullPath("ui\\pin\\pin_wide_msg.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_PIN_CREATE] = CFormResMgr::BuildFullPath("ui\\pin\\pin_create_main_frame.ddj");

	//Pin system - number 0.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_00_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_00.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_00_FOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_00_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_00_PRESS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_00_press.ddj");

	//Pin system - number 1.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_01_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_01.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_01_FOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_01_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_01_PRESS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_01_press.ddj");

	//Pin system - number 2.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_02_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_02.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_02_FOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_02_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_02_PRESS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_02_press.ddj");

	//Pin system - number 3.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_03_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_03.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_03_FOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_03_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_03_PRESS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_03_press.ddj");

	//Pin system - number 4.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_04_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_04.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_04_FOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_04_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_04_PRESS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_04_press.ddj");

	//Pin system - number 5.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_05_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_05.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_05_FOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_05_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_05_PRESS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_05_press.ddj");

	//Pin system - number 6.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_06_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_06.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_06_FOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_06_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_06_PRESS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_06_press.ddj");

	//Pin system - number 7.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_07_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_07.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_07_FOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_07_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_07_PRESS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_07_press.ddj");

	//Pin system - number 8.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_08_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_08.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_08_FOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_08_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_08_PRESS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_08_press.ddj");

	//Pin system - number 9.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_09_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_09.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_09_FOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_09_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_09_PRESS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_09_press.ddj");

	//Pin system - C.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_C_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_c.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_C_FOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_c_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_C_PRESS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_c_press.ddj");

	//Pin System - < button.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_REMOVE_LAST_NOFOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_x.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_REMOVE_LAST_FOCUS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_x_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::PIN_NUM_REMOVE_LAST_PRESS] = CFormResMgr::BuildFullPath("ui\\pin\\sec_num_x_press.ddj");

	//Exit game question form.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_EXIT_GAME_QUESTION] = CFormResMgr::BuildFullPath("ui\\exit_game_question_main_frame.ddj");

	//13.01.2022 - item chest form.
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SMALL_NO_FOCUS] = CFormResMgr::BuildFullPath("ui\\btn_small_nofocus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SMALL_FOCUS] = CFormResMgr::BuildFullPath("ui\\btn_small_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SMALL_PRESS] = CFormResMgr::BuildFullPath("ui\\btn_small_press.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_SMALL_DISABLED] = CFormResMgr::BuildFullPath("ui\\btn_small_disable.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_ITEM_CHEST] = CFormResMgr::BuildFullPath("ui\\item_chest_frame.ddj");

	s_mapElemTypePath[E_GUI_ELEM_TYPE::NEW_UNIQUE_DMG_INFO_WND_BG] = CFormResMgr::BuildFullPath("ui\\dps_meter_bg.ddj");
	
	s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_EVENT_SCHEDULE] = CFormResMgr::BuildFullPath("ui\\event_schedule_form.ddj");


	s_mapElemTypePath[E_GUI_ELEM_TYPE::LOCK_ICON_NO_FOCUS] = CFormResMgr::BuildFullPath("ui\\lock_icon_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::LOCK_ICON_FOCUS] = CFormResMgr::BuildFullPath("ui\\\lock_icon_no_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::LOCK_ICON_PRESS] = CFormResMgr::BuildFullPath("ui\\lock_icon_press.ddj");

	//Wide (input box)
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_WIDE_NO_FOCUS] = CFormResMgr::BuildFullPath("ui\\btn_wide_no_focus.ddj");
	s_mapElemTypePath[E_GUI_ELEM_TYPE::BUTTON_WIDE_FOCUS] = CFormResMgr::BuildFullPath("ui\\btn_wide_focus.ddj");

	//s_mapElemTypePath[E_GUI_ELEM_TYPE::FORM_EVENT_TIMER_SMALL] = CFormResMgr::BuildFullPath("ui\\form_ev_timer_small.ddj");
}

bool CFormResMgr::LoadResources()
{
	for (auto& elemTypePathPair : s_mapElemTypePath)
	{
		//first		= elem type
		//second	= elem path (full)

		E_GUI_ELEM_TYPE type = elemTypePathPair.first;
		std::string path = elemTypePathPair.second;

		OSHGui::Drawing::ImagePtr img = CFormResMgr::LoadResImage(path);
		if (img == nullptr)
		{
			MessageBoxA(0, path.c_str(), "Failed to load resource", MB_OK);
			return false;
		}

		s_mapElemTypeImgPtr[type] = img;
	}

	return true;
}

OSHGui::Drawing::ImagePtr CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE type)
{
	return s_mapElemTypeImgPtr[type];
}

OSHGui::Drawing::ImagePtr CFormResMgr::LoadResImage(std::string path)
{
	OSHGui::Drawing::ImagePtr img = nullptr;

#ifdef ENABLE_UI_DEV_MODE
	try
	{
		printf("%s - Loading res from filesys, path %s\n", __FUNCTION__, path.c_str());
		img = OSHGui::Drawing::Image::FromFile(path);
	}
	catch (...)
	{
		//Currently ignored, but may want to handle this later.
	}
#else
	try
	{
		printf("%s - Loading res from pk2, path %s\n", __FUNCTION__, path.c_str());

		int size = CPackFileMgr::GetFileSize(E_PACK_FILE_TYPE::MEDIA, path);
		if (size >= 0)
		{
			char* buf = new char[size];
			CPackFileMgr::ReadFile(E_PACK_FILE_TYPE::MEDIA, path, buf);

			//tmp_pid.bin
			char szTmpFileName[MAX_PATH] = { 0 };
			sprintf(szTmpFileName, "%s_%d.bin", "tmp", GetCurrentProcessId());

			std::ofstream stream(szTmpFileName, std::ios::out | std::ios::binary);
			stream.write(buf, size);
			stream.close();

			img = OSHGui::Drawing::Image::FromFile(szTmpFileName);

			DeleteFileA(szTmpFileName);
		}
	}
	catch (...)
	{
		//Currently ignored, but may want to handle this later.
	}
#endif

	return img;
}

//Builds full path to the form resource (pk2 or filesys).
std::string CFormResMgr::BuildFullPath(std::string fileName)
{
#ifdef ENABLE_UI_DEV_MODE

	char szCurDir[MAX_PATH] = { 0 };
	GetModuleFileNameA(NULL, szCurDir, sizeof(szCurDir));
	PathRemoveFileSpecA(szCurDir);

	char szFinalPath[MAX_PATH] = { 0 };
	sprintf(szFinalPath, "%s\\%s", szCurDir, fileName.c_str());

	return std::string(szFinalPath);

#else
	return fileName;
#endif
}

#endif

