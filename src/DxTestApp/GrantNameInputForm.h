#pragma once
#include "pch.h"
#include "oshgui/OSHGui.hpp"

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;

class CGrantNameInputForm : public OSHGui::Form
{
public:
	CGrantNameInputForm() : OSHGui::Form()
	{

	}

	void InitializeComponent();
	void SetupMainForm();
};