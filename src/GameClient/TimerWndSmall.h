#pragma once
#include "pch.h"

#include "FormResMgr.h"
#include "NetCustoms.h"
#include <OSHGui/OSHGui.hpp>

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;


class CMsgStreamBuffer;

struct STimerWndSmallConfig
{
public:
	std::wstring strEventName;
	std::wstring strDescription;
	int nStartTimeStamp;
	int nDurationSeconds;
};

class CTimerWndSmall : public OSHGui::Form
{
private:
	STimerWndSmallConfig s_stConfig;

public:
	void InitializeComponent();
	void SetLocationDependingOnRes();

	void SetConfig(STimerWndSmallConfig stConfig);

	void SetImage(std::wstring path);

	void ReadMsg(CMsgStreamBuffer* pMsg);
};

#endif