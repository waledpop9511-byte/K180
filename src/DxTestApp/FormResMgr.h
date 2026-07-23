#pragma once
#include "pch.h"
#include "oshgui/OSHGui.hpp"

enum class E_GUI_ELEM_TYPE
{
	BUTTON_CLOSE_NOFOCUS,
	BUTTON_CLOSE_FOCUS,
	BUTTON_SYSMENU_WIDE_NOFOCUS,
	FORM_MAIN_MENU,
	DISCORD_ICON,
	FORM_TITLE_MANAGER,
	FORM_SMALL_MENU,
	TEXTBOX_BACKGROUND_IMG,
	BUTTON_MEDIUM_NOFOCUS,
};

#define __GUI_ELEM_TYPE_PATH_PAIR			std::pair<E_GUI_ELEM_TYPE, std::string>
#define __GUI_ELEM_TYPE_IMG_PTR_PAIR		std::pair<E_GUI_ELEM_TYPE, OSHGui::Drawing::ImagePtr>

#define __GUI_ELEM_TYPE_PATH_MAP			std::map<E_GUI_ELEM_TYPE, std::string>
#define __GUI_ELEM_TYPE_PATH_MAP_IT			__GUI_ELEM_TYPE_PATH_MAP::iterator

#define __GUI_ELEM_TYPE_IMAGE_PTR_MAP		std::map<E_GUI_ELEM_TYPE, OSHGui::Drawing::ImagePtr>
#define __GUI_ELEM_TYPE_IMAGE_PTR_MAP_IT	__GUI_ELEM_TYPE_IMAGE_PTR_MAP::iterator

class CFormResMgr
{
private:
	static __GUI_ELEM_TYPE_PATH_MAP m_elemTypePathMap;
	static __GUI_ELEM_TYPE_IMAGE_PTR_MAP m_elemTypeImgPtrMap;
	static bool LoadCommonFormResources();
	static bool LoadMainMenuResources();
	static bool LoadTitleManagerFormResources();
public:
	static void Initialize();
	static bool LoadResources();
	static std::string GetElemPath(E_GUI_ELEM_TYPE type);
	static OSHGui::Drawing::ImagePtr GetElemImagePtr(E_GUI_ELEM_TYPE type);
};