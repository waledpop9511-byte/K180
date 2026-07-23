#pragma once
#include "pch.h"
#include <OSHGui/OSHGui.hpp>

#ifdef ENABLE_GUI_SYSTEM

class CDummyForm : public OSHGui::Form
{
public:
	CDummyForm();

	void InitializeComponent();
	void MakeNonInteractable();
};

#endif