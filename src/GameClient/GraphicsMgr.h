#pragma once
#include "pch.h"

#include <d3d9.h>
#include <OSHGui/Input/WindowsMessage.hpp>

class CPSTitle;

class CGraphicsMgr
{
private:
	using FN_IDIRECT3DDEVICE_ENDSCENE = HRESULT(__stdcall*)(IDirect3DDevice9* pDevice);
	using FN_LPDIRECT3DDEVICE_RESET = long(__stdcall*)(LPDIRECT3DDEVICE9 pDevice, D3DPRESENT_PARAMETERS* pPresentationParams);
	using FN_CPSTITLE_ON_CREATE = uint8_t(__thiscall*)(CPSTitle*, uint8_t);

	static HWND s_hWnd;
	static OSHGui::Input::WindowsMessage s_oshguiInput;
	static WNDPROC s_pfnWndProc_Main;
	static WNDPROC s_pfnWndProc_CIFEdit;
	static bool s_bIsInitializedWithDevice;
	static RECT s_clientWndRes;
	static bool s_bIsDeviceAssigned;

	//Orig fns.
	static FN_IDIRECT3DDEVICE_ENDSCENE s_pfnDirect3DDevice_EndScene;
	static FN_LPDIRECT3DDEVICE_RESET s_pfnLPDirect3DDevice_Reset;
	static FN_CPSTITLE_ON_CREATE s_pfnCPSTitle_OnCreate;


	static bool InitializeWithDevice(LPDIRECT3DDEVICE9 pDevice);

	static LRESULT CALLBACK MyWndProc_Main(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
	static LRESULT CALLBACK MyWndProc_CIFEdit(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

	static uint8_t __stdcall MyDirect3DDevice_EndScene(IDirect3DDevice9* pDevice);
	static long __stdcall MyLPDirect3dDevice9_Reset(LPDIRECT3DDEVICE9 pDevice, D3DPRESENT_PARAMETERS* pPresentationParams);
	static uint8_t __fastcall MyCPSTitle_OnCreate(CPSTitle* pTitle, void* /* dummy edx */, uint8_t unk1);

public:
	static void Setup();
	static HWND GetActiveWindowHandle();
	static RECT GetClientWindowRect();

	//Width : Height.
	static std::pair<int, int> GetClientWindowSize();
};