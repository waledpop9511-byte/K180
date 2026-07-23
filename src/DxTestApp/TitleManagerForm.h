#pragma once
#include "pch.h"
#include "oshgui/OSHGui.hpp"
#include "FormResMgr.h"

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;

class CTitleManagerForm : public OSHGui::Form
{
public:
	CTitleManagerForm() : 
		OSHGui::Form()
	{

	}

	void InitializeComponent();
	void SetupMainForm();
};