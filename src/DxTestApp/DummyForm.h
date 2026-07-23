#pragma once
#include "pch.h"
#include "oshgui/OSHGui.hpp"

class CDummyForm : public OSHGui::Form
{
public:
	void InitializeComponent();
	void MakeNonInteractable();
};