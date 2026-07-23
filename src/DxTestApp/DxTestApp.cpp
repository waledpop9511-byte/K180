// DxTestApp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "pch.h"

//#include <WindowsX.h>
#include <d3d9.h>
#include <d3dx9.h>


#include "oshgui/OSHGui.hpp"
#include "oshgui/Input/WindowsMessage.hpp"
#include "oshgui/Drawing/Direct3D9/Direct3D9Renderer.hpp"
#include "FormResMgr.h"
#include "MainMenuForm.h"
#include "FormMgr.h"
#include "DummyForm.h"


#pragma comment(lib, "d3d9.lib")
#pragma comment(lib, "d3dx9.lib")
#pragma comment(lib, "oshgui.lib")

class CDirectApp
{
private:
    LPDIRECT3D9 m_direct3d;
    LPDIRECT3DDEVICE9 m_device;
    int m_frameID;
    std::unique_ptr<OSHGui::Drawing::Direct3D9Renderer> m_oshGuiRenderer;
    OSHGui::Input::WindowsMessage m_oshGuiInput;

public:
    void Initialize(HWND hWnd)
    {
        CFormResMgr::Initialize();


        printf("Form resource mgr initialized\n");

        m_direct3d = Direct3DCreate9(D3D_SDK_VERSION);
        m_frameID = 0;

        D3DPRESENT_PARAMETERS params;
        ZeroMemory(&params, sizeof(params));

        //Setup the device parameters.
        params.Windowed = TRUE;
        params.SwapEffect = D3DSWAPEFFECT_DISCARD;
        params.hDeviceWindow = hWnd;

        m_direct3d->CreateDevice(
            D3DADAPTER_DEFAULT,
            D3DDEVTYPE_HAL,
            hWnd,
            D3DCREATE_SOFTWARE_VERTEXPROCESSING,
            &params, &m_device);

        //Initialize OSHGui with our created Direct3D device.
        m_oshGuiRenderer = std::make_unique<OSHGui::Drawing::Direct3D9Renderer>(m_device);

        //Initialize the oshgui application with created renderer.
        OSHGui::Application::Initialize(std::move(m_oshGuiRenderer));

        //After oshgui instance is initialized, resources can be loaded.
        CFormResMgr::LoadResources();

        //Get the oshgui application instance.
        auto& app = OSHGui::Application::Instance();

        //Default font is Arial, 8.0 PT, no anti-aliasing enabled.
        const auto defaultFont = OSHGui::Drawing::FontManager::LoadFont("Arial", 8.0f, false);
        app.SetDefaultFont(defaultFont);

      

        //Initialize the form manager.
        CFormMgr::Initialize();
        
        //Run the application with first form.
        
        auto dummyForm = std::make_shared<CDummyForm>();
        dummyForm->InitializeComponent();
      
        app.Run(dummyForm);

        //Enable the drawing.
        app.Enable();
        
        dummyForm->MakeNonInteractable();

        app.RegisterHotkey(OSHGui::Hotkey(OSHGui::Key::Insert,
            []
            {
                CFormMgr::ToggleMainForm(true);
            }));
          

        //OSHGui::Application::Instance().Toggle();
    }


    void DrawRenderedFrameCountString()
    {
        HFONT hFont = (HFONT)GetStockObject(SYSTEM_FONT);
        LPD3DXFONT pFont = NULL;

        HRESULT hResult = D3DXCreateFontA(
            m_device,
            16,                         //height
            0,                          //width
            FW_REGULAR,                    //weight
            0,                          //mip levels
            false,                      //italic
            DEFAULT_CHARSET,            //charset
            OUT_DEFAULT_PRECIS,         //precision
            DEFAULT_QUALITY,            //quality
            DEFAULT_PITCH | FF_DONTCARE,//pitch
            "Arial",                    //face name
            &pFont);                    //ptr

        if (!SUCCEEDED(hResult))
        {
            printf("Failed to create font.\n");
            return;
        }

        RECT pos = { 10, 10, 0, 0 };
        
        //================================================================
        char szBuffer[128] = { 0 };
        sprintf(szBuffer, "Frame ID : %d\n", m_frameID);

        pFont->DrawTextA(NULL, szBuffer, -1, &pos, DT_NOCLIP, D3DCOLOR_XRGB(255, 0, 0));

        pFont->Release();
        //================================================================
    }

    void RenderFrame()
    {
        ++m_frameID;

        m_device->Clear(0, NULL, D3DCLEAR_TARGET, D3DCOLOR_XRGB(0, 40, 100), 1.0f, 0);

        //================================================================
        m_device->BeginScene();

        // !!! Rendering logic !!! 
        DrawRenderedFrameCountString();

        // !!! Begin rendering OSHGui !!!
        auto& renderer = OSHGui::Application::Instance().GetRenderer();

        renderer.BeginRendering();
        OSHGui::Application::Instance().Render();
        renderer.EndRendering();

        // !!! End rendering OSHGui !!!

        m_device->EndScene();
        //================================================================

        m_device->Present(NULL, NULL, NULL, NULL);
    }

    void Clear()
    {
        m_device->Release();
        m_direct3d->Release();
    }

    OSHGui::Input::WindowsMessage GetOSHGuiInput() const
    {
        return m_oshGuiInput;
    }
};


LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam)
{
    switch (msg)
    {
    case WM_CHAR:
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default: return DefWindowProc(hwnd, msg, wparam, lparam);
    }

    return 0;
}
int main()
{
    std::cout << "Hello World!\n";

    //================================================================
    //Create the window class.
    WNDCLASS wndClass = { 0 };
    wndClass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    wndClass.hCursor = LoadCursor(NULL, IDC_ARROW);
    wndClass.hInstance = NULL;
    wndClass.lpfnWndProc = WndProc;
    wndClass.lpszClassName = L"DxTestApp";
    wndClass.style = CS_HREDRAW | CS_VREDRAW;
    
    if (!RegisterClass(&wndClass))
        MessageBoxA(NULL, "Failed to register wnd class.", "Error", MB_OK);

    //================================================================
    //Create the window.

    HWND hWnd = CreateWindow(
        L"DxTestApp",
        L"DxTestApp window name",
        WS_OVERLAPPEDWINDOW,
        300, //x start
        300, //y start
        800, //window width
        600, //window height
        NULL,
        NULL,
        NULL,
        NULL);

    ShowWindow(hWnd, SW_RESTORE);
    //================================================================

    //1 frame per 10 ms
    int nFrameRenderInterval = 10;

    CDirectApp* pApp = new CDirectApp();
    pApp->Initialize(hWnd);

    std::thread renderThread(
        [&nFrameRenderInterval, &pApp] 
        {
            while (TRUE)
            {
                pApp->RenderFrame();
                Sleep(nFrameRenderInterval);
            }
        }
    );

   

    //Message loop
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {
        //???
        if (!pApp->GetOSHGuiInput().ProcessMessage(&msg))
        {
            if (msg.message == WM_QUIT)
                break;
        }
        
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    DeleteObject(hWnd);

    getchar();
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
