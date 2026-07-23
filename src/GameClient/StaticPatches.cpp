#include "pch.h"
#include "StaticPatches.h"
#include "MemoryUtility.h"
#include "OldLoginScreen.h"
#include "OldMainPopup.h"
#include "OldExpBar.h"
#include "RemodelUtility.h"

#define CIFHELPERBUBBLEWINDOW_WIDTH_VALUE		350
#define CIFTEXTBOX_WIDTH_VALUE					350

//=================================================================

//DWORD
#define CIFHELPERBUBBLEWINDOW_WIDTH_OFFSET		0x00686DEB

//DWORD
#define CIFTEXTBOX_WIDTH_OFFSET					0x007773EF

//=================================================================

//WORD
#define ITEM_MALL_ITEM_LIMIT_OFFSET				0x00BA215C

//WORD
#define ITEM_MALL_ITEM_LIMIT					65535


//=================================================================

//BYTE
#define MAX_CHARS_PER_ACCOUNT_VALUE_OFFSET		(0x0085DE67 + 6)

//=================================================================

//DWORD
#define CH_MAX_MASTERY_LVL_VALUE_OFFSET_1		(0x006AA4C3 + 1)
#define CH_MAX_MASTERY_LVL_VALUE_OFFSET_2		(0x006A51BC + 1)

//=================================================================

//BYTE
#define ZOOM_HACK_PATCH_OFFSET					0x0077B4F6

//=================================================================

//BYTE
#define MULTICLIENT_PATCH_OFFSET_1				0x00830C67
#define MULTICLIENT_PATCH_OFFSET_2				0x0083297F
#define MULTICLIENT_PATCH_OFFSET_3				0x008329EB
#define MULTICLIENT_PATCH_OFFSET_4				0x00844AEF

//=================================================================

//BYTE
#define ALLOW_CHAT_SLASH_CMD_PATCH_OFFSET		(0x007AD5B6 + 6)

//=================================================================
//int
#define EU_MASTERY_LEVEL_PATCH_OFFSET_1			(0x006A5197 + 1)
#define EU_MASTERY_LEVEL_PATCH_OFFSET_2			(0x006A51A2 + 1)
#define EU_MASTERY_LEVEL_PATCH_OFFSET_3			(0x006AA498 + 1)
#define EU_MASTERY_LEVEL_PATCH_OFFSET_4			(0x006AA4A3 + 1)

//word
#define MAX_CHAR_LEVEL_PATCH_OFFSET				(0x008A99A2 + 2)

//=================================================================


//Configs to enable / disable patches easily
#define ENABLE_HELPERBUBBLE_SIZE_PATCH
//#define ENABLE_ITEM_MALL_ITEM_LIMIT_PATCH
//#define ENABLE_OLD_LOGIN_SCREEN_PATCH
//#define ENABLE_OLD_MAIN_POPUP_PATCH
//#define ENABLE_ZOOM_HACK
#define ENABLE_MULTI_CLIENT
//#define ENABLE_OLD_EXP_BAR

#define MAX_CHARS_PER_ACCOUNT					4

#define MAX_CHAR_LEVEL							150
#define CH_MAX_MASTERY_LVL						450
#define EU_MAX_MASTERY_LVL						300
//#define ENABLE_JOB_FFA
#define ALLOW_SLASH_CHAT_COMMANDS


//#define ENABLE_RENDER_ON_FOCUS_LOSS

#define ENABLE_PARTY_AUTO_REMOVE_FROM_MATCHING_PATCH
#define PARTY_IS_FULL_FN_OFFSET				0x00987050
#define PARTY_IS_FULL_FN_PATCH_RET_ADDR		0x0073884B

#define RENDER_FOCUS_PATCH_OFFSET			(0x00BA6FC8 + 6)


//BYTE patch, new = 0x57, default = 0x4A
#define JOB_FFA_PATCH_OFFSET_1  0x009D03E4

//BYTE patch, new = 0x43, default = 0x36
#define JOB_FFA_PATCH_OFFSET_2  0x009D03F8

//BYTE patch, new = 0xD3, default = 0xC6
#define JOB_FFA_PATCH_OFFSET_3  0x009D0468

//0xE9, 0xB8 0x01 0x00 0x00
#define JOB_FFA_PATCH_OFFSET_4	0x009D0382

void CStaticPatches::Setup()
{
#ifdef ENABLE_HELPERBUBBLE_SIZE_PATCH
	CStaticPatches::ApplyCIFHelperBubbleWindowWidth();
	CStaticPatches::ApplyCTextBoxWidth();
#endif

#ifdef ENABLE_ITEM_MALL_ITEM_LIMIT_PATCH
	CStaticPatches::ApplyItemMallItemLimitPatch();
#endif

#ifdef ENABLE_OLD_LOGIN_SCREEN_PATCH
	CStaticPatches::ApplyOldLoginScreenPatch();
#endif

#ifdef ENABLE_OLD_MAIN_POPUP_PATCH
	CStaticPatches::ApplyOldMainPopupPatch();
#endif

#ifdef ENABLE_ZOOM_HACK
	CStaticPatches::ApplyZoomHack();
#endif

#ifdef ENABLE_MULTI_CLIENT
	CStaticPatches::ApplyMultiClient();
#endif

#ifdef ENABLE_OLD_EXP_BAR
	CStaticPatches::ApplyOldExpBarPatch();
#endif


	CStaticPatches::SetMaxCharsPerAccount(MAX_CHARS_PER_ACCOUNT);

#ifdef ALLOW_SLASH_CHAT_COMMANDS
	CStaticPatches::ApplyAllowSlashChatMsg();
#endif

#ifdef ENABLE_PARTY_AUTO_REMOVE_FROM_MATCHING_PATCH
	CStaticPatches::ApplyPartyMatchingAutoDeleteDisablePatch();
#endif

#ifdef ENABLE_RENDER_ON_FOCUS_LOSS
	CStaticPatches::ApplyFocusLossRenderPatch();
#endif

	CStaticPatches::SetCharMaxLevel(MAX_CHAR_LEVEL);
	CStaticPatches::SetChMaxMasteryLevel(CH_MAX_MASTERY_LVL);
	CStaticPatches::SetEuMaxMasteryLevel(EU_MAX_MASTERY_LVL);
	CStaticPatches::EnableSendNullSelectedObjID();

#ifdef ENABLE_JOB_FFA
	CStaticPatches::ApplyJobFFA();
#endif

	SetPartyMatchingMaxLevel(110);
	//ApplyGuildLvlMaxMemberValues();
}

void CStaticPatches::ApplyCIFHelperBubbleWindowWidth()
{
	MEMUTIL_WRITE_VALUE(DWORD, CIFHELPERBUBBLEWINDOW_WIDTH_OFFSET, CIFHELPERBUBBLEWINDOW_WIDTH_VALUE);
}

void CStaticPatches::ApplyCTextBoxWidth()
{
	MEMUTIL_WRITE_VALUE(DWORD, CIFTEXTBOX_WIDTH_OFFSET, CIFTEXTBOX_WIDTH_VALUE);
}

void CStaticPatches::ApplyItemMallItemLimitPatch()
{
	MEMUTIL_WRITE_VALUE(WORD, ITEM_MALL_ITEM_LIMIT_OFFSET, ITEM_MALL_ITEM_LIMIT);
}

void CStaticPatches::ApplyOldLoginScreenPatch()
{
	COldLoginScreen::Setup();
}

void CStaticPatches::ApplyOldMainPopupPatch()
{
	COldMainPopup::Setup();
}

void CStaticPatches::ApplyZoomHack()
{
	MEMUTIL_WRITE_VALUE(BYTE, ZOOM_HACK_PATCH_OFFSET, MEMUTIL_ASM_OPCODE_SHORT_JUMP);
}

void CStaticPatches::SetMaxCharsPerAccount(BYTE btValue)
{
	MEMUTIL_WRITE_VALUE(BYTE, MAX_CHARS_PER_ACCOUNT_VALUE_OFFSET, btValue);
}

void CStaticPatches::SetChMaxMasteryLevel(int nValue)
{
	MEMUTIL_WRITE_VALUE(int, CH_MAX_MASTERY_LVL_VALUE_OFFSET_1, nValue);
	MEMUTIL_WRITE_VALUE(int, CH_MAX_MASTERY_LVL_VALUE_OFFSET_2, nValue);
}

void CStaticPatches::ApplyMultiClient()
{
	MEMUTIL_WRITE_VALUE(BYTE, MULTICLIENT_PATCH_OFFSET_1, MEMUTIL_ASM_OPCODE_SHORT_JUMP);
	MEMUTIL_WRITE_VALUE(BYTE, MULTICLIENT_PATCH_OFFSET_2, MEMUTIL_ASM_OPCODE_SHORT_JUMP);
	MEMUTIL_WRITE_VALUE(BYTE, MULTICLIENT_PATCH_OFFSET_3, MEMUTIL_ASM_OPCODE_SHORT_JUMP);
	MEMUTIL_WRITE_VALUE(BYTE, MULTICLIENT_PATCH_OFFSET_4, MEMUTIL_ASM_OPCODE_SHORT_JUMP);
}

void CStaticPatches::ApplyOldExpBarPatch()
{
	COldExpBar::Setup();
}

void CStaticPatches::ApplyAllowSlashChatMsg()
{
	MEMUTIL_WRITE_VALUE(BYTE, ALLOW_CHAT_SLASH_CMD_PATCH_OFFSET, 0x01);
}


typedef bool(__thiscall* FN_PARTY_ISPARTYFULL)(void* pSelf);
FN_PARTY_ISPARTYFULL pfnParty_IsPartyFull;

bool __fastcall MyIsPartyFull(void* pSelf, void* /* dummy edx */)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
	//printf("%s - ret 0x%x\n", __FUNCTION__, dwRetAddr);

	if (dwRetAddr == PARTY_IS_FULL_FN_PATCH_RET_ADDR)
		return false;

	return pfnParty_IsPartyFull(pSelf);
}

void CStaticPatches::ApplyPartyMatchingAutoDeleteDisablePatch()
{
	pfnParty_IsPartyFull = reinterpret_cast<FN_PARTY_ISPARTYFULL>(PARTY_IS_FULL_FN_OFFSET);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)pfnParty_IsPartyFull, MyIsPartyFull);
	DetourTransactionCommit();
}

void CStaticPatches::ApplyFocusLossRenderPatch()
{
	MEMUTIL_WRITE_VALUE(BOOL, RENDER_FOCUS_PATCH_OFFSET, TRUE);
}


void CStaticPatches::SetCharMaxLevel(BYTE btValue)
{
	MEMUTIL_WRITE_VALUE(BYTE, MAX_CHAR_LEVEL_PATCH_OFFSET, btValue);
}


void CStaticPatches::SetEuMaxMasteryLevel(int nValue)
{
	MEMUTIL_WRITE_VALUE(int, EU_MASTERY_LEVEL_PATCH_OFFSET_1, nValue);
	MEMUTIL_WRITE_VALUE(int, EU_MASTERY_LEVEL_PATCH_OFFSET_2, nValue);
	MEMUTIL_WRITE_VALUE(int, EU_MASTERY_LEVEL_PATCH_OFFSET_3, nValue);
	MEMUTIL_WRITE_VALUE(int, EU_MASTERY_LEVEL_PATCH_OFFSET_4, nValue);
}


void CStaticPatches::EnableSendNullSelectedObjID()
{
	//nop check client side for gobj to be null...
	MEMUTIL_NOP(0x0078FC5E, 2);
}


void CStaticPatches::ApplyJobFFA()
{
	BYTE btPayload1 = 0x57;
	BYTE btPayload2 = 0x43;
	BYTE btPayload3 = 0xD3;
	char arrPayload4[5] = 
	{ 
		0xE9,					//long jmp
		0xB8, 0x01, 0x00, 0x00	//addr
	};
	MEMUTIL_WRITE_VALUE(BYTE, JOB_FFA_PATCH_OFFSET_1, btPayload1);
	MEMUTIL_WRITE_VALUE(BYTE, JOB_FFA_PATCH_OFFSET_2, btPayload2);
	MEMUTIL_WRITE_VALUE(BYTE, JOB_FFA_PATCH_OFFSET_3, btPayload3);
	//MEMUTIL_WRITE_POINTER(JOB_FFA_PATCH_OFFSET_4, &arrPayload4, sizeof(arrPayload4));


}

void CStaticPatches::SetPartyMatchingMaxLevel(BYTE btLevel)
{
	MEMUTIL_WRITE_VALUE(BYTE, 0x0073AFAE + 1, btLevel);
	MEMUTIL_WRITE_VALUE(BYTE, 0x0073B013 + 1, btLevel);
	MEMUTIL_WRITE_VALUE(BYTE, 0x0073B030 + 1, btLevel); //maxi jump
	MEMUTIL_WRITE_VALUE(BYTE, 0x0073FA4C + 1, btLevel);
	MEMUTIL_WRITE_VALUE(BYTE, 0x0073FAAF + 1, btLevel);
	MEMUTIL_WRITE_VALUE(BYTE, 0x0073FACC + 1, btLevel); //maxi jump
}


void CStaticPatches::ApplyGuildLvlMaxMemberValues()
{
	MEMUTIL_WRITE_VALUE(int, 0x00D92388, 5);
	MEMUTIL_WRITE_VALUE(int, 0x00D9238C, 10);
	MEMUTIL_WRITE_VALUE(int, 0x00D92390, 16);
	MEMUTIL_WRITE_VALUE(int, 0x00D92394, 20);
	MEMUTIL_WRITE_VALUE(int, 0x00D92398, 24);
}