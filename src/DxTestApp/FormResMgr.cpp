#include "pch.h"
#include "FormResMgr.h"

__GUI_ELEM_TYPE_PATH_MAP CFormResMgr::m_elemTypePathMap;
__GUI_ELEM_TYPE_IMAGE_PTR_MAP CFormResMgr::m_elemTypeImgPtrMap;

using namespace OSHGui;
using namespace OSHGui::Drawing;
using namespace OSHGui::Misc;


void CFormResMgr::Initialize()
{

	//Close button
	m_elemTypePathMap.emplace(
		E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS,
		"ui\\btn_close_nofocus.png");

	m_elemTypePathMap.emplace(
		E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS,
		"ui\\btn_close_focus.png");

	m_elemTypePathMap.emplace(
		E_GUI_ELEM_TYPE::BUTTON_SYSMENU_WIDE_NOFOCUS,
		"ui\\btn_sysmenu_wide_nofocus.png");

	m_elemTypePathMap.emplace(
		E_GUI_ELEM_TYPE::FORM_MAIN_MENU,
		"ui\\sysmenu_main.png");
	
	m_elemTypePathMap.emplace(
		E_GUI_ELEM_TYPE::FORM_MAIN_MENU,
		"ui\\System menu (more space).png");

	m_elemTypePathMap.emplace(
		E_GUI_ELEM_TYPE::DISCORD_ICON,
		"ui\\discord_icon.png");

	m_elemTypePathMap.emplace(
		E_GUI_ELEM_TYPE::FORM_TITLE_MANAGER,
		"ui\\title_mgr_main_frame.png");

	m_elemTypePathMap.emplace(
		E_GUI_ELEM_TYPE::FORM_SMALL_MENU,
		"ui\\wnd_small_with_frame.png");

	m_elemTypePathMap.emplace(
		E_GUI_ELEM_TYPE::TEXTBOX_BACKGROUND_IMG,
		"ui\\img_input_box_background.png");

	m_elemTypePathMap.emplace(
		E_GUI_ELEM_TYPE::BUTTON_MEDIUM_NOFOCUS,
		"ui\\btn_medium_nofocus.png");
}

bool CFormResMgr::LoadResources()
{
	if (!LoadCommonFormResources())
		return false;

	if (!LoadMainMenuResources())
		return false;

	if (!LoadTitleManagerFormResources())
		return false;

	return true;
}

std::string CFormResMgr::GetElemPath(E_GUI_ELEM_TYPE type)
{
	__GUI_ELEM_TYPE_PATH_MAP_IT it = std::find_if(m_elemTypePathMap.begin(), m_elemTypePathMap.end(),
		[&type](const __GUI_ELEM_TYPE_PATH_PAIR& pair)
		{
			return (pair.first == type);
		});

	if (it != m_elemTypePathMap.end())
		return it->second;

	return nullptr;
}

OSHGui::Drawing::ImagePtr CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE type)
{
	return m_elemTypeImgPtrMap[type];
}

bool CFormResMgr::LoadCommonFormResources()
{
	std::string btnCloseNoFocusPath = GetElemPath(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS);
	std::string btnCloseFocusPath = GetElemPath(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS);
	std::string btnSysMenuNoFocusPath = GetElemPath(E_GUI_ELEM_TYPE::BUTTON_SYSMENU_WIDE_NOFOCUS);
	std::string smallMenuFramePath = GetElemPath(E_GUI_ELEM_TYPE::FORM_SMALL_MENU);
	std::string textBoxBackgroundPath = GetElemPath(E_GUI_ELEM_TYPE::TEXTBOX_BACKGROUND_IMG);
	std::string btnMediumNoFocusPath = GetElemPath(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_NOFOCUS);

	//Close button.
	ImagePtr closeBtnNoFocus = Image::FromFile(btnCloseNoFocusPath.c_str());
	ImagePtr closeBtnFocus = Image::FromFile(btnCloseFocusPath);

	//System menu.
	ImagePtr sysMenuBtnWideNoFocus = Image::FromFile(btnSysMenuNoFocusPath);

	ImagePtr btnMediumNoFocus = Image::FromFile(btnMediumNoFocusPath);

	//Small menu frame, for example for setting custom grant name.
	ImagePtr smallMenuFrame = Image::FromFile(smallMenuFramePath);


	//Text input.
	ImagePtr textBoxBackground = Image::FromFile(textBoxBackgroundPath);

	m_elemTypeImgPtrMap.emplace(E_GUI_ELEM_TYPE::BUTTON_CLOSE_NOFOCUS, closeBtnNoFocus);
	m_elemTypeImgPtrMap.emplace(E_GUI_ELEM_TYPE::BUTTON_CLOSE_FOCUS, closeBtnFocus);
	m_elemTypeImgPtrMap.emplace(E_GUI_ELEM_TYPE::BUTTON_SYSMENU_WIDE_NOFOCUS, sysMenuBtnWideNoFocus);
	m_elemTypeImgPtrMap.emplace(E_GUI_ELEM_TYPE::FORM_SMALL_MENU, smallMenuFrame);
	m_elemTypeImgPtrMap.emplace(E_GUI_ELEM_TYPE::TEXTBOX_BACKGROUND_IMG, textBoxBackground);
	m_elemTypeImgPtrMap.emplace(E_GUI_ELEM_TYPE::BUTTON_MEDIUM_NOFOCUS, btnMediumNoFocus);
}

bool CFormResMgr::LoadMainMenuResources()
{
	std::string sysMenuImgPath = GetElemPath(E_GUI_ELEM_TYPE::FORM_MAIN_MENU);
	std::string discordIconPath = GetElemPath(E_GUI_ELEM_TYPE::DISCORD_ICON);

	//Form images
	ImagePtr sysMenuImg = Image::FromFile(sysMenuImgPath);

	//Misc icons.
	ImagePtr discordIconImg = Image::FromFile(discordIconPath);


	m_elemTypeImgPtrMap.emplace(E_GUI_ELEM_TYPE::FORM_MAIN_MENU, sysMenuImg);
	m_elemTypeImgPtrMap.emplace(E_GUI_ELEM_TYPE::DISCORD_ICON, discordIconImg);
}

bool CFormResMgr::LoadTitleManagerFormResources()
{
	std::string titleMgrImgPath = GetElemPath(E_GUI_ELEM_TYPE::FORM_TITLE_MANAGER);

	//Title manager main frame.
	ImagePtr titleMgrImg = Image::FromFile(titleMgrImgPath);

	m_elemTypeImgPtrMap.emplace(E_GUI_ELEM_TYPE::FORM_TITLE_MANAGER, titleMgrImg);
}