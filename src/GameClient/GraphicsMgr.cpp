#include "pch.h"
#include "GraphicsMgr.h"
#include "FormMgr.h"
#include "detours.h"

#include "DummyForm.h"
#include "StaticMenuForm.h"

#include <d3d9.h>
#include <OSHGui/OSHGui.hpp>
#include <OSHGui/Drawing/Direct3D9/Direct3D9Renderer.hpp>
#include <OSHGui/Input/WindowsMessage.hpp>

#include "IFSlotWithHelp.h"
#include "IFWholeChat.h"
#include "IFEdit.h"
#include "SOItem.h"
#include "InterfaceBuilder.h"
#include "GInterface.h"
#include "ChatItemLink.h"
#include "GlobalDataManager.h"
#include "IRMManager.h"
#include "NetCustoms.h"
#include "ItemChestForm.h"
#include "MainMenuForm.h"
#include "LibThreadWorker.h"
#include "ProtectionHelper.h"
#include "CharSelectionMod.h"
#include "UniqueDmgForm.h"

#define FN_CPSTITLE_ON_CREATE_OFFSET			0x0086B190
#define G_DIRECT3DDEVICE_PTR					0x0110F7CC
#define FN_CIFEDIT_WNDPROC_OFFSET				0x00637A30
#define FN_WNDPROC_UNK_OFFSET					0x00B91440


#define DIRECT3DDEVICE9_VFT_FN_ID_END_SCENE		42
#define DIRECT3DDEVICE9_VFT_FN_ID_RESET			16
#define DIRECT3DDEVICE9_VFT_FN_VFT_FN_CNT		119

HWND CGraphicsMgr::s_hWnd = NULL;
OSHGui::Input::WindowsMessage CGraphicsMgr::s_oshguiInput;
WNDPROC CGraphicsMgr::s_pfnWndProc_Main = NULL;
WNDPROC CGraphicsMgr::s_pfnWndProc_CIFEdit = NULL;
bool CGraphicsMgr::s_bIsInitializedWithDevice = false;
RECT CGraphicsMgr::s_clientWndRes;
bool CGraphicsMgr::s_bIsDeviceAssigned = false;

CGraphicsMgr::FN_IDIRECT3DDEVICE_ENDSCENE CGraphicsMgr::s_pfnDirect3DDevice_EndScene = NULL;
CGraphicsMgr::FN_LPDIRECT3DDEVICE_RESET CGraphicsMgr::s_pfnLPDirect3DDevice_Reset = NULL;
CGraphicsMgr::FN_CPSTITLE_ON_CREATE CGraphicsMgr::s_pfnCPSTitle_OnCreate = NULL;

void CGraphicsMgr::Setup()
{
	s_pfnCPSTitle_OnCreate = reinterpret_cast<FN_CPSTITLE_ON_CREATE>(FN_CPSTITLE_ON_CREATE_OFFSET);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnCPSTitle_OnCreate, MyCPSTitle_OnCreate);
	DetourTransactionCommit();

	printf("%s - Initialized\n", __FUNCTION__);
}


HWND CGraphicsMgr::GetActiveWindowHandle()
{
	return s_hWnd;
}



bool CGraphicsMgr::InitializeWithDevice(LPDIRECT3DDEVICE9 pDevice)
{
	D3DDEVICE_CREATION_PARAMETERS creationParams = { 0 };
	pDevice->GetCreationParameters(&creationParams);

	if (creationParams.hFocusWindow == NULL || creationParams.hFocusWindow == INVALID_HANDLE_VALUE)
	{
		printf("%s - Failed to obtain window handle from d3d device creation params.\n",
			__FUNCTION__);

		return false;
	}

	//Assign the window handle.
	s_hWnd = creationParams.hFocusWindow;

	//Assign wndproc.
	s_pfnWndProc_Main = (WNDPROC)SetWindowLongPtr(s_hWnd, GWL_WNDPROC, (LONG)(LONG_PTR)CGraphicsMgr::MyWndProc_Main);
	s_pfnWndProc_CIFEdit = reinterpret_cast<WNDPROC>(FN_CIFEDIT_WNDPROC_OFFSET);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnWndProc_CIFEdit, MyWndProc_CIFEdit);
	DetourTransactionCommit();

	//Create the renderer.
	auto renderer = std::make_unique<OSHGui::Drawing::Direct3D9Renderer>(pDevice);

	//Initialize the app with renderer.
	OSHGui::Application::Initialize(std::move(renderer));

	auto& app = OSHGui::Application::Instance();

	//Load & set the default font that will be used in our custom windows.
	//const auto defaultFont = OSHGui::Drawing::FontManager::LoadFont("VnArial", 8.0f, false);

	//const auto defaultFont2 = OSHGui::Drawing::FontManager::LoadFontFromFile("D:\\Work\\Phoenix_SRO\\VSRO_100_CHERNO\\CLIENT\\tahoma.ttf", 8.0f, false);

	const auto defaultFont2 = OSHGui::Drawing::FontManager::LoadFont("Arial", 8.0f, false);

	app.SetDefaultFont(defaultFont2);

	//Disable the annoying cursor.
	app.SetCursorEnabled(false);

	CFormResMgr::Setup();
	CFormResMgr::LoadResources();
	CFormMgr::Setup();

	auto pDummyForm = CFormMgr::GetForm<CDummyForm>(E_FORM_TYPE::DUMMY_FORM);

	//Run app with a dummy form (invisible, disabled, not interactable just so closing all windows 
	//does not cause any issues).

	app.Run(pDummyForm);
	app.Enable();

	pDummyForm->MakeNonInteractable();

	CFormMgr::SetFormLocationsDependingOnRes();

	//s_oshguiInput.SetKeyboardInputEnabled(true);
	return true;
}

int nLastCharSelPress = 0;


LRESULT CALLBACK CGraphicsMgr::MyWndProc_Main(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
#if 1 == 0
#ifndef ENABLE_DEBUG_CONSOLE
	HWND hWindow = FindWindowA("ConsoleWindowClass", NULL);
	if (IsWindowVisible(hWindow))
	{
		SetWindowLong(hWindow, GWL_EXSTYLE, WS_EX_NOACTIVATE);
		SetWindowPos(hWindow, NULL, -500, -500, -500, -500, 0);
		ShowWindow(hWindow, SW_HIDE);
	}
#endif
#endif
	//CProtectionHelper::HandleWndProc(hWnd, uMsg, wParam, lParam);

	//printf("wndproc... %d", ++x);
	//CLibThreadWorker::OnGameTick();

	//printf("%s - ret 0x%x\n", __FUNCTION__, (DWORD)(REMODEL_GET_RETURN_ADDRESS()));
	s_hWnd = hWnd;

	MSG msg;
	msg.message = uMsg;
	msg.wParam = wParam;
	msg.lParam = lParam;

	if (uMsg == WM_MOUSEHWHEEL || uMsg == WM_MOUSEWHEEL)
		return CallWindowProc(s_pfnWndProc_Main, hWnd, uMsg, wParam, lParam);

#ifdef __ENABLE_CHATITEMLINK_V1__
	CChatItemLink::HandleWndProcMain(hWnd, uMsg, wParam, lParam);
#endif

#if 1 == 0
	bool visible = CFormMgr::GetForm<CSecondaryPassSetForm>(E_FORM_TYPE::SECONDARY_PASS_SET_FORM)->GetVisible();

	if (visible && CFormMgr::GetHasFocusedTextBox())
	{
		if (!s_oshguiInput.ProcessMessage(&msg))
		{
			printf("returning 0 (processed)?\n");
			return 0;

		}
	}
#endif

#if 1 == 0
	if (uMsg == WM_LBUTTONDBLCLK)
	{
		//auto pForm = CFormMgr::GetForm<CItemChestForm>(E_FORM_TYPE::ITEM_CHEST);
		CFormMgr::ToggleForm(E_FORM_TYPE::ITEM_CHEST, true);
	}
#endif

	//NOTE: Original shit wasnt working coz returns on oshui processmg.. wtf stupid me
	//MOUSEHOVER test
	if (uMsg == WM_LBUTTONDOWN || uMsg == WM_LBUTTONUP || uMsg == WM_MOUSEMOVE || uMsg == WM_MOUSEHOVER || uMsg == WM_LBUTTONDBLCLK)
	{
		auto uniqueDmgForm = CFormMgr::GetForm<CUniqueDmgForm>(E_FORM_TYPE::UNIQUE_DAMAGE);
		PointI location = uniqueDmgForm->GetLocation();
		SizeI size = uniqueDmgForm->GetSize();
		
		POINT mousePos;
		GetCursorPos(&mousePos);
		ScreenToClient(GetActiveWindowHandle(), &mousePos);
		
		bool bIsUniqueDmgHovered =
			!(!((mousePos.x >= location.X && mousePos.x <= location.X + size.Width) &&
			(mousePos.y >= location.Y && mousePos.y <= location.Y + size.Height)));


		if (bIsUniqueDmgHovered && uMsg == WM_LBUTTONDOWN)
			return CallWindowProc(s_pfnWndProc_Main, hWnd, uMsg, wParam, lParam);
		
		if (s_oshguiInput.ProcessMessage(&msg))
			return 0;
		
	}
	
	if (uMsg == WM_CHAR)
	{
		if (wParam == VK_ESCAPE && CFormMgr::GetIsNonMenuWndOpen())
		{
			CFormMgr::CloseAllFormsExceptMenu();
			return 0;
		}

		if (wParam == VK_ESCAPE && !CFormMgr::GetIsNonMenuWndOpen())
		{
			auto pMainMenu = CFormMgr::GetForm<CMainMenuForm>(E_FORM_TYPE::MAIN_MENU);

			if (pMainMenu->GetVisible())
			{
				CFormMgr::ToggleForm(E_FORM_TYPE::MAIN_MENU, false);
				return 0;
			}
		}
	}

		//before 
		//if (CFormMgr::GetHasFocusedTextBox())
		//	return 0;
	
	

	return CallWindowProc(s_pfnWndProc_Main, hWnd, uMsg, wParam, lParam);
}

LRESULT CALLBACK CGraphicsMgr::MyWndProc_CIFEdit(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	MSG msg;
	msg.message = uMsg;
	msg.wParam = wParam;
	msg.lParam = lParam;

	if (uMsg == WM_KEYDOWN || uMsg == WM_KEYUP || uMsg == WM_CHAR)
	{
#if 1 == 0
		//if (CFormMgr::GetHasFocusedTextBox())
		{

			if (s_oshguiInput.ProcessMessage(&msg))
				return 0;
		}
#endif
		//before 
		//if (CFormMgr::GetHasFocusedTextBox())
		//	return 0;
	}

	/*
	//Block user input to edit boxes while any of our custom text boxes are focused.
	if (CFormMgr::GetHasFocusedTextBox())
	{
		printf("[CIFEdit wndproc]We have a textbox on focus!\n");
		return 0;
	}
	*/

	return CallWindowProc(s_pfnWndProc_CIFEdit, hWnd, uMsg, wParam, lParam);
}

uint8_t __stdcall CGraphicsMgr::MyDirect3DDevice_EndScene(IDirect3DDevice9* pDevice)
{
	//printf("RET FROM 0x%x\n", REMODEL_GET_RETURN_ADDRESS());

	if (!s_bIsInitializedWithDevice)
	{
		if (!CGraphicsMgr::InitializeWithDevice(pDevice))
		{
			MessageBoxA(0, "Failed to initialize graphics mgr with d3d device. Terminating game process.", "Error", MB_OK);
			TerminateProcess(GetCurrentProcess(), -1);
			return 0;
		}

		printf("%s - Initialized graphics mgr with d3d device, pDevice = 0x%p\n", __FUNCTION__, pDevice);

		s_bIsInitializedWithDevice = true;
	}

	try
	{
		auto& renderer = OSHGui::Application::Instance().GetRenderer();

		//Render OSHGui.
		renderer.BeginRendering();
		OSHGui::Application::Instance().Render();
		renderer.EndRendering();
	}
	catch (...)
	{

	}
	//CLibThreadWorker::OnGameTick();

	return s_pfnDirect3DDevice_EndScene(pDevice);
}

long __stdcall CGraphicsMgr::MyLPDirect3dDevice9_Reset(LPDIRECT3DDEVICE9 pDevice, D3DPRESENT_PARAMETERS* pPresentationParams)
{
	auto& renderer = static_cast<OSHGui::Drawing::Direct3D9Renderer&>(
		OSHGui::Application::Instance().GetRenderer()
		);

	renderer.PreD3DReset();

	const auto result = s_pfnLPDirect3DDevice_Reset(pDevice, pPresentationParams);
	if (!SUCCEEDED(result))
		return result;

	renderer.PostD3DReset();

	D3DDEVICE_CREATION_PARAMETERS creationParams = { 0 };
	pDevice->GetCreationParameters(&creationParams);

	if (creationParams.hFocusWindow == NULL || creationParams.hFocusWindow == INVALID_HANDLE_VALUE)
	{
		printf("%s - Failed to obtain wnd handle from d3d creation params.\n",
			__FUNCTION__);
		return result;
	}

	//Re-assign the wnd handle after device reset.
	s_hWnd = creationParams.hFocusWindow;

	//Get the client window resolution rect.
	GetWindowRect(s_hWnd, &s_clientWndRes);

	printf("%s - Device has been reset\n", __FUNCTION__);

	CFormMgr::SetFormLocationsDependingOnRes();

	//TODO: Set form locations depending on new resolution.
	return result;
}

uint8_t __fastcall CGraphicsMgr::MyCPSTitle_OnCreate(CPSTitle* pTitle, void* /* dummy edx */, uint8_t unk1)
{
	printf("%s - entered\n", __FUNCTION__);

	uint8_t res = s_pfnCPSTitle_OnCreate(pTitle, unk1);

	//The device is already assigned.
	if (s_bIsDeviceAssigned)
		return res;

	//Obtain function ptrs to device fns from the VFT.
	auto deviceAddr = reinterpret_cast<LPDIRECT3DDEVICE9>(*(DWORD*)(G_DIRECT3DDEVICE_PTR));
	printf("%s - Got the device pointer\n", __FUNCTION__);

	void* vft[DIRECT3DDEVICE9_VFT_FN_VFT_FN_CNT];
	memcpy(vft, *reinterpret_cast<void***>(deviceAddr), sizeof(vft));

	s_pfnDirect3DDevice_EndScene = reinterpret_cast<FN_IDIRECT3DDEVICE_ENDSCENE>(vft[DIRECT3DDEVICE9_VFT_FN_ID_END_SCENE]);
	s_pfnLPDirect3DDevice_Reset = reinterpret_cast<FN_LPDIRECT3DDEVICE_RESET>(vft[DIRECT3DDEVICE9_VFT_FN_ID_RESET]);


	//Setup detours.
	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnDirect3DDevice_EndScene, MyDirect3DDevice_EndScene);
	DetourAttach(&(PVOID&)s_pfnLPDirect3DDevice_Reset, MyLPDirect3dDevice9_Reset);
	DetourTransactionCommit();

	s_bIsDeviceAssigned = true;

	return res;
}

RECT CGraphicsMgr::GetClientWindowRect()
{
	RECT res;
	GetWindowRect(s_hWnd, &res);
	return res;
}

//Width : Height
std::pair<int, int> CGraphicsMgr::GetClientWindowSize()
{
	RECT rect = CGraphicsMgr::GetClientWindowRect();

	std::pair<int, int> res(rect.right - rect.left, rect.bottom - rect.top);
	return res;
}