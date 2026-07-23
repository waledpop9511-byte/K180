#pragma once
#include "pch.h"
#include "n_string.h"
#include "MsgStreamBuffer.h"
#include "n_string.h"
#include "o_wstring.h"

#ifdef __ENABLE_CHATITEMLINK_V1__

enum class E_CHAT_LINK_CHAT_TYPE : BYTE
{
	GLOBAL = 0,
	LOCAL = 1,
	PRIVATE = 2,
	PARTY = 3,
	GUILD = 4,
	UNION = 5,
	NONE
};

//Selected chat types
// 0 = All
// 1 = Party
// 2 = Guild
// 3 = Union
// 4 = Academy

enum class E_CHAT_TAB : BYTE
{
	ANY =		0,
	PARTY =		1,
	GUILD =		2,
	UNION =		3,
	ACADEMY =	4,
	ANY_TAB =	5
};

#define E_SELECTED_CHAT_TYPE_COUNT 6


class SChatInfoRecord
{
public:
	int nIndex;
	std::wstring strText;
	std::vector<std::wstring> vItemNames;
	std::vector<CMsgStreamBuffer*> vBuffers;
	E_CHAT_TAB eChatTab;
	//Used when E_SELECTED_CHAT_TYPE = ANY_TAB
	BYTE arrChatIndexes[E_SELECTED_CHAT_TYPE_COUNT];
	bool bHasItem;

	SChatInfoRecord()
	{
		nIndex = -1;
		strText = std::wstring();
		eChatTab = E_CHAT_TAB::ANY;
		for (int i = 0; i < E_SELECTED_CHAT_TYPE_COUNT; i++)
			arrChatIndexes[i] = 0;
		//ZeroMemory(arrChatIndexes, sizeof(arrChatIndexes));
		bHasItem = false;
	}
};


class CIFEdit;
class CGInterface;
class CIFSlotWithHelp;
class CIFTextBox;

struct SChatItemCurLinkItemRecord
{
	std::wstring strItemName;
	BYTE btSlotIndex;
	bool bIsAvatar;

	SChatItemCurLinkItemRecord(std::wstring strItemName, BYTE btSlotIndex, bool bIsAvatar)
	{
		this->strItemName = strItemName;
		this->btSlotIndex = btSlotIndex;
		this->bIsAvatar = bIsAvatar;
	}
};

class CChatItemLink
{
private:
	typedef bool(__thiscall* FN_TEXTBOX_REMOVE_OLDEST_MSG)(CIFTextBox* pTextBox, int a2);
	typedef void(__thiscall* FN_CGINTERFACE_CONSUME_CHAT)(CGInterface* pInterface, void* pMem, int nChatType, BYTE btChatIndex);
	typedef n_string* (__cdecl* FN_WIDE_CHAR_TO_MULTIBYTE)(LPCWSTR lpwszSrc, n_string* res);

#define CIFWHOLECHAT_UI_ELEM_ID			56
#define g_CGInterface					(*(CGInterface**)0x0110F80C)

#define CIFEDIT_WND_PROC_FN_OFFSET					0x00637A50
#define ON_CHAT_INDEX_CHANGED_FN_OFFSET				0x0063A389
#define ON_CHAT_INDEX_HOVER_FN_OFFSET				0x0063A1A3
#define ON_CHAT_TYPE_CHANGED_FN_OFFSET				0x007AA74D
#define CIFTEXTBOX_REMOVE_OLDEST_MSG_FN_OFFSET		0x0063AFF0
#define FN_WIDE_CHAR_TO_MULTIBYTE_OFFSET			0x004FC870

	static FN_WIDE_CHAR_TO_MULTIBYTE s_pfnWideCharToMultiByte;

	static bool s_bHasLinkedItem;
	static BYTE s_btLinkedItemSlotIdx;
	static BYTE s_btLinkedItemBeginPos;
	static BYTE s_btLinkedItemEndPos;

	static std::wstring s_strLinkedItemName;
	static std::list<SChatInfoRecord> s_lstChatLogs;
	static std::list<SChatItemCurLinkItemRecord> s_lstCurLinkedItems;
	static CIFSlotWithHelp* s_pLastFoundEmptySlot;
	static BYTE s_btLastFoundEmptySlotIdx;
	static bool s_bIsAvatar;
	
	static FN_TEXTBOX_REMOVE_OLDEST_MSG s_pfnCIFTextBox_RemoveOldestMsg;

	static CIFSlotWithHelp* GetLastFoundEmptySlot();
	static BYTE GetLastFoundEmptySlotIdx();

	static void SetHasLinkedItem(bool bHasItem);
	static void SetLinkedItemSlotIdx(BYTE btIdx);
	static void SetLinkedItemBeginPos(BYTE btPos);
	static void SetLinkedItemEndPos(BYTE btPos);
	static void SetLinkedItemName(std::wstring str);
	static void SetLastFoundEmptySlot(CIFSlotWithHelp* pSlot);
	static void SetLastFoundEmptySlotIdx(BYTE btIdx);
	static void SetIsAvatar(bool bIsAvatar);

	static n_string* __cdecl MyWideCharToMultiByte(LPCWSTR lpwszSrc, n_string* res);
	//Naked
	void Apply(CIFEdit* pCIFEdit);
	void OnChatIndexHovered(DWORD edx, DWORD ebp);
	static std::list<SChatInfoRecord> GetChatInfoForAllChat();
	static std::list<SChatInfoRecord>& GetChatRecords(E_CHAT_TAB eTab);

	static bool GetSingleTabChatInfoByCurSelectedChatMode(SChatInfoRecord& res);

	static void RealignChatRecordIndexes(E_CHAT_TAB eTab);

	static bool __fastcall MyCIFTextBox_RemoveLastMsg(CIFTextBox* pTextBox, void* /* dummy edx */, int a2);
	static void DumpChatLog();



public:
	static LPCWSTR lpLastWideCharStr;
	static int GetCharCountW(std::wstring& str, wchar_t ch);
	static int FindItemIndexInStringW(int nHoverPos, std::wstring str);

	static bool GetHasLinkedItem();
	static BYTE GetLinkedItemSlotIdx();
	static BYTE GetLinkedItemBeginPos();
	static BYTE GetLinkedItemEndPos();
	static std::wstring GetLinkedItemName();
	static bool GetIsAvatar();

	static void ResetState();

	static E_CHAT_TAB GetSelectedChatTab();
	static BYTE GetLastChatIndex();
	//static BYTE GetCurChatIndex();

	static void AddToChatLog(SChatInfoRecord stChat);
	static void ClearChatLog();

	static LRESULT CALLBACK HandleWndProcMain(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

	static CIFTextBox* GetTextBoxBySelectedChatTab(E_CHAT_TAB eTab);
	static std::list<SChatItemCurLinkItemRecord>& GetCurLinkedItems();

	static void Setup();
};

#endif
