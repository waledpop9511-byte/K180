#include "pch.h"
#include "GFXMainFrame.h"
#include "LibThreadWorker.h"

CGFXMainFrame::FN_RENDER CGFXMainFrame::s_pfnRender;

#define FN_CGFXMAINFRAME_RENDER_OFFSET	0x00BA5690 

void CGFXMainFrame::Setup()
{
	s_pfnRender = reinterpret_cast<FN_RENDER>(FN_CGFXMAINFRAME_RENDER_OFFSET);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnRender, CGFXMainFrame::MyRender);
	DetourTransactionCommit();
}

bool __fastcall CGFXMainFrame::MyRender(CGFXMainFrame* pSelf, void* /* dummy edx */)
{
	bool bResult = false;

	try
	{
		CLibThreadWorker::OnGameTick();
	}
	catch (...)
	{
	
	}

	try
	{
		bResult = s_pfnRender(pSelf);
	}
	catch (...)
	{
		//printf("Render() crash\n");
	}

	return bResult;
}