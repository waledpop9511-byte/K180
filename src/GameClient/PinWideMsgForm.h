#pragma once
#include <OSHGui/OSHGui.hpp>
#include "FormResMgr.h"
#include "FormMgr.h"

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;


class CPinWideMsgForm : public OSHGui::Form
{
private:
	Label* m_lblText1;
	Label* m_lblText2;
	Label* m_lblText3;
	void Handle_Confirm_Click(Control* ctrl);
public:
	CPinWideMsgForm();
	void InitializeComponent();
	void SetLocationDependingOnRes();
	void SetText1(std::wstring text);
	void SetText2(std::wstring text);
	void SetText3(std::wstring text);
	

};

#endif