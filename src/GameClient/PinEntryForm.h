#pragma once
#include <OSHGui/OSHGui.hpp>
#include "FormResMgr.h"
#include "FormMgr.h"

#ifdef ENABLE_GUI_SYSTEM

using namespace OSHGui;
using namespace OSHGui::Misc;
using namespace OSHGui::Drawing;


class CPinEntryForm : public OSHGui::Form
{
private:
	void Handle_Num00_Click(Control* ctrl);
	void Handle_Num01_Click(Control* ctrl);
	void Handle_Num02_Click(Control* ctrl);
	void Handle_Num03_Click(Control* ctrl);
	void Handle_Num04_Click(Control* ctrl);
	void Handle_Num05_Click(Control* ctrl);
	void Handle_Num06_Click(Control* ctrl);
	void Handle_Num07_Click(Control* ctrl);
	void Handle_Num08_Click(Control* ctrl);
	void Handle_Num09_Click(Control* ctrl);
	void Handle_NumC_Click(Control* ctrl);
	void Handle_NumRemoveLast_Click(Control* ctrl);
	void Handle_Confirm_Click(Control* ctrl);

	void Handle_CloseClick(Control* ctrl);
	void Handle_DisableClick(Control* ctrl);
	void Handle_ChangeClick(Control* ctrl);
	void Handle_CancelClick(Control* ctrl);

	void WritePinNrToFocusedInputBox(int nr);


	Button* m_btnInput;
	std::wstring m_strRealInput;
	CheckBox* m_cbRememberHwid;
	Button* m_btnConfirm;

	void Handle_FormClosing(Control* ctrl);

public:
	CPinEntryForm();
	void InitializeComponent();
	void SetLocationDependingOnRes();
	void SetState(bool locked);
	void WriteToMsg();
	void HighlightDefaultInput();
};

#endif