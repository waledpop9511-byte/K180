#pragma once
#include "pch.h"
#include <OSHGui/OSHGui.hpp>
#include "FormResMgr.h"
#include "FormMgr.h"

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;


class CMsgStreamBuffer;

struct SPinNumButtonPos
{

public:
	SPinNumButtonPos()
	{

	}

public:
	int x;
	int y;

	SPinNumButtonPos(int x, int y) : x(x), y(y)
	{

	}

};


class CPinHelper
{
private:
	static SPinNumButtonPos PickRandomButtonLocation(std::map<int, SPinNumButtonPos>& map);
	static CMsgStreamBuffer* s_pLastAuthReqMsg;

public:

	static Panel* CreatePinNumberPanel(
		MouseClickEventHandler onNum00_Press,
		MouseClickEventHandler onNum01_Press,
		MouseClickEventHandler onNum02_Press,
		MouseClickEventHandler onNum03_Press,
		MouseClickEventHandler onNum04_Press,
		MouseClickEventHandler onNum05_Press,
		MouseClickEventHandler onNum06_Press,
		MouseClickEventHandler onNum07_Press,
		MouseClickEventHandler onNum08_Press,
		MouseClickEventHandler onNum09_Press,
		MouseClickEventHandler onNumC_Press,
		MouseClickEventHandler onNumRemoveLast_Press);
};

#endif