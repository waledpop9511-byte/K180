#include "pch.h"
#include "PinHelper.h"
#include "FormResMgr.h"
#include "MsgStreamBuffer.h"

#ifdef ENABLE_GUI_SYSTEM

CMsgStreamBuffer* CPinHelper::s_pLastAuthReqMsg = nullptr;

Panel* CPinHelper::CreatePinNumberPanel(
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
	MouseClickEventHandler onNumRemoveLast_Press)
{
	auto panel = new Panel();
	panel->SetBackColor(Color::Empty());
	panel->SetSize(SizeI(160, 211));


	auto btnNum00_NoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_00_NOFOCUS);
	auto btnNum00_FocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_00_FOCUS);
	auto btnNum00_PressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_00_PRESS);

	auto btnNum01_NoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_01_NOFOCUS);
	auto btnNum01_FocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_01_FOCUS);
	auto btnNum01_PressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_01_PRESS);

	auto btnNum02_NoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_02_NOFOCUS);
	auto btnNum02_FocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_02_FOCUS);
	auto btnNum02_PressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_02_PRESS);

	auto btnNum03_NoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_03_NOFOCUS);
	auto btnNum03_FocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_03_FOCUS);
	auto btnNum03_PressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_03_PRESS);

	auto btnNum04_NoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_04_NOFOCUS);
	auto btnNum04_FocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_04_FOCUS);
	auto btnNum04_PressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_04_PRESS);

	auto btnNum05_NoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_05_NOFOCUS);
	auto btnNum05_FocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_05_FOCUS);
	auto btnNum05_PressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_05_PRESS);

	auto btnNum06_NoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_06_NOFOCUS);
	auto btnNum06_FocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_06_FOCUS);
	auto btnNum06_PressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_06_PRESS);

	auto btnNum07_NoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_07_NOFOCUS);
	auto btnNum07_FocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_07_FOCUS);
	auto btnNum07_PressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_07_PRESS);

	auto btnNum08_NoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_08_NOFOCUS);
	auto btnNum08_FocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_08_FOCUS);
	auto btnNum08_PressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_08_PRESS);

	auto btnNum09_NoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_09_NOFOCUS);
	auto btnNum09_FocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_09_FOCUS);
	auto btnNum09_PressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_09_PRESS);

	auto btnNumC_NoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_C_NOFOCUS);
	auto btnNumC_FocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_C_FOCUS);
	auto btnNumC_PressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_C_PRESS);

	auto btnNumRemoveLast_NoFocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_REMOVE_LAST_NOFOCUS);
	auto btnNumRemoveLast_FocusImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_REMOVE_LAST_FOCUS);
	auto btnNumRemoveLast_PressImg = CFormResMgr::GetElemImagePtr(E_GUI_ELEM_TYPE::PIN_NUM_REMOVE_LAST_PRESS);

	auto btnNum00 = new Button();
	btnNum00->SetButtonImage(btnNum00_NoFocusImg, btnNum00_FocusImg, btnNum00_PressImg, btnNum00_NoFocusImg);
	btnNum00->SetBackColor(Color::Empty());
	btnNum00->GetMouseClickEvent() += onNum00_Press;
	btnNum00->SetSize(btnNum00_FocusImg->GetSize());

	auto btnNum01 = new Button();
	btnNum01->SetButtonImage(btnNum01_NoFocusImg, btnNum01_FocusImg, btnNum01_PressImg, btnNum01_NoFocusImg);
	btnNum01->SetBackColor(Color::Empty());
	btnNum01->GetMouseClickEvent() += onNum01_Press;
	btnNum01->SetSize(btnNum00_FocusImg->GetSize());

	auto btnNum02 = new Button();
	btnNum02->SetButtonImage(btnNum02_NoFocusImg, btnNum02_FocusImg, btnNum02_PressImg, btnNum02_NoFocusImg);
	btnNum02->SetBackColor(Color::Empty());
	btnNum02->GetMouseClickEvent() += onNum02_Press;
	btnNum02->SetSize(btnNum00_FocusImg->GetSize());

	auto btnNum03 = new Button();
	btnNum03->SetButtonImage(btnNum03_NoFocusImg, btnNum03_FocusImg, btnNum03_PressImg, btnNum03_NoFocusImg);
	btnNum03->SetBackColor(Color::Empty());
	btnNum03->GetMouseClickEvent() += onNum03_Press;
	btnNum03->SetSize(btnNum00_FocusImg->GetSize());

	auto btnNum04 = new Button();
	btnNum04->SetButtonImage(btnNum04_NoFocusImg, btnNum04_FocusImg, btnNum04_PressImg, btnNum04_NoFocusImg);
	btnNum04->SetBackColor(Color::Empty());
	btnNum04->GetMouseClickEvent() += onNum04_Press;
	btnNum04->SetSize(btnNum00_FocusImg->GetSize());

	auto btnNum05 = new Button();
	btnNum05->SetButtonImage(btnNum05_NoFocusImg, btnNum05_FocusImg, btnNum05_PressImg, btnNum05_NoFocusImg);
	btnNum05->SetBackColor(Color::Empty());
	btnNum05->GetMouseClickEvent() += onNum05_Press;
	btnNum05->SetSize(btnNum00_FocusImg->GetSize());

	auto btnNum06 = new Button();
	btnNum06->SetButtonImage(btnNum06_NoFocusImg, btnNum06_FocusImg, btnNum06_PressImg, btnNum06_NoFocusImg);
	btnNum06->SetBackColor(Color::Empty());
	btnNum06->GetMouseClickEvent() += onNum06_Press;
	btnNum06->SetSize(btnNum00_FocusImg->GetSize());

	auto btnNum07 = new Button();
	btnNum07->SetButtonImage(btnNum07_NoFocusImg, btnNum07_FocusImg, btnNum07_PressImg, btnNum07_NoFocusImg);
	btnNum07->SetBackColor(Color::Empty());
	btnNum07->GetMouseClickEvent() += onNum07_Press;
	btnNum07->SetSize(btnNum00_FocusImg->GetSize());

	auto btnNum08 = new Button();
	btnNum08->SetButtonImage(btnNum08_NoFocusImg, btnNum08_FocusImg, btnNum08_PressImg, btnNum08_NoFocusImg);
	btnNum08->SetBackColor(Color::Empty());
	btnNum08->GetMouseClickEvent() += onNum08_Press;
	btnNum08->SetSize(btnNum00_FocusImg->GetSize());

	auto btnNum09 = new Button();
	btnNum09->SetButtonImage(btnNum09_NoFocusImg, btnNum09_FocusImg, btnNum09_PressImg, btnNum09_NoFocusImg);
	btnNum09->SetBackColor(Color::Empty());
	btnNum09->GetMouseClickEvent() += onNum09_Press;
	btnNum09->SetSize(btnNum00_FocusImg->GetSize());


	auto btnNumC = new Button();
	btnNumC->SetButtonImage(btnNumC_NoFocusImg, btnNumC_FocusImg, btnNumC_PressImg, btnNumC_NoFocusImg);
	btnNumC->SetBackColor(Color::Empty());
	btnNumC->GetMouseClickEvent() += onNumC_Press;
	btnNumC->SetSize(btnNum00_FocusImg->GetSize());

	auto btnNumRemoveLast = new Button();
	btnNumRemoveLast->SetButtonImage(btnNumRemoveLast_NoFocusImg, btnNumRemoveLast_FocusImg, btnNumRemoveLast_PressImg, btnNumC_NoFocusImg);
	btnNumRemoveLast->SetBackColor(Color::Empty());
	btnNumRemoveLast->GetMouseClickEvent() += onNumRemoveLast_Press;
	btnNumRemoveLast->SetSize(btnNum00_FocusImg->GetSize());

	std::vector<Button*> vecNumButtons;
	vecNumButtons.push_back(btnNum00);
	vecNumButtons.push_back(btnNum01);
	vecNumButtons.push_back(btnNum02);
	vecNumButtons.push_back(btnNum03);
	vecNumButtons.push_back(btnNum04);
	vecNumButtons.push_back(btnNum05);
	vecNumButtons.push_back(btnNum06);
	vecNumButtons.push_back(btnNum07);
	vecNumButtons.push_back(btnNum08);
	vecNumButtons.push_back(btnNum09);
	

	
	std::map<int, SPinNumButtonPos> numBtnPosMap;

	const int startX = 8;
	const int startY = 8;

	int lastX = startX;
	int lastY = startY;
	const int numBtnWidth = 44;
	const int numBtnHeight = 44;

	const int xSpace = 6;
	const int ySpace = 6;

	/*
	//Four rows vertical.
#define VERTICAL_ROW_COUNT		4
#define HORIZONTAL_ROW_COUNT	3
	int nrIdx = 0;

	for (int verticalIdx = 0; verticalIdx < VERTICAL_ROW_COUNT; verticalIdx++)
	{
		lastX = startX;

		for (int horizontalIdx = 0; horizontalIdx < HORIZONTAL_ROW_COUNT; horizontalIdx++)
		{
			if (horizontalIdx % HORIZONTAL_ROW_COUNT == 0)
				lastY += (numBtnHeight + xSpace);

			numBtnPosMap[nrIdx++] = SNumButtonPos(lastX, lastY);

			lastX += (numBtnWidth + xSpace);
		}


	}
	*/

	
	//===============================
	//Row 1
	numBtnPosMap[0] = SPinNumButtonPos(lastX, lastY);
	lastX += (numBtnWidth + xSpace);

	numBtnPosMap[1] = SPinNumButtonPos(lastX, lastY);
	lastX += (numBtnWidth + xSpace);

	numBtnPosMap[2] = SPinNumButtonPos(lastX, lastY);
	lastX += (numBtnWidth + xSpace);

	//===============================
	//Row 2
	lastX = startX;
	lastY += (numBtnHeight + ySpace);

	numBtnPosMap[3] = SPinNumButtonPos(lastX, lastY);
	lastX += (numBtnWidth + xSpace);

	numBtnPosMap[4] = SPinNumButtonPos(lastX, lastY);
	lastX += (numBtnWidth + xSpace);

	numBtnPosMap[5] = SPinNumButtonPos(lastX, lastY);
	lastX += (numBtnWidth + xSpace);


	//===============================
	//Row 3
	lastX = startX;
	lastY += (numBtnHeight + ySpace);

	numBtnPosMap[6] = SPinNumButtonPos(lastX, lastY);
	lastX += (numBtnWidth + xSpace);

	numBtnPosMap[7] = SPinNumButtonPos(lastX, lastY);
	lastX += (numBtnWidth + xSpace);

	numBtnPosMap[8] = SPinNumButtonPos(lastX, lastY);
	lastX += (numBtnWidth + xSpace);

	//===============================
	//Row 4 (C, Number, <)
	lastX = startX;
	lastY += (numBtnHeight + ySpace);

	numBtnPosMap[9] = SPinNumButtonPos(lastX + (numBtnHeight + ySpace), lastY);
	lastY += (numBtnHeight + ySpace);


	int numC_PosX = startX;
	int numC_PosY = ((numBtnHeight + ySpace) * 3) + startY;

	int numRemoveLastPosX = ((numBtnWidth + xSpace) * 2) + startX;
	int numRemoveLastPosY = numC_PosY;

	int btnIdx = 0;
	for (auto& btn : vecNumButtons)
	{
		SPinNumButtonPos rndPos = CPinHelper::PickRandomButtonLocation(numBtnPosMap);
		btn->SetLocation(rndPos.x, rndPos.y);
		panel->AddControl(btn);
		++btnIdx;
	}

	//C / remove last buttons
	btnNumC->SetLocation(numC_PosX, numC_PosY);
	btnNumRemoveLast->SetLocation(numRemoveLastPosX, numRemoveLastPosY);

	panel->AddControl(btnNumC);
	panel->AddControl(btnNumRemoveLast);
	
	return panel;
}

SPinNumButtonPos CPinHelper::PickRandomButtonLocation(std::map<int, SPinNumButtonPos>& map)
{
	srand(GetTickCount());

	auto it = map.begin();
	std::advance(it, rand() % map.size());

	SPinNumButtonPos result = it->second;
	map.erase(it);

	return result;
}

#endif