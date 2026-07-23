#pragma once
#include "pch.h"

class CStaticPatches
{
private:
	static void ApplyCIFHelperBubbleWindowWidth();
	static void ApplyCTextBoxWidth();
	static void ApplyItemMallItemLimitPatch();
	static void ApplyOldLoginScreenPatch();
	static void ApplyOldMainPopupPatch();
	static void SetMaxCharsPerAccount(BYTE btValue);
	static void SetChMaxMasteryLevel(int nValue);
	static void ApplyZoomHack();
	static void ApplyMultiClient();
	static void ApplyOldExpBarPatch();
	static void ApplyAllowSlashChatMsg();
	static void ApplyPartyMatchingAutoDeleteDisablePatch();
	static void ApplyFocusLossRenderPatch();
	static void SetEuMaxMasteryLevel(int nValue);
	static void SetCharMaxLevel(BYTE btValue);


	static void EnableSendNullSelectedObjID();
	static void ApplyJobFFA();
	static void SetPartyMatchingMaxLevel(BYTE btLevel);
	static void ApplyGuildLvlMaxMemberValues();
public:
	static void Setup();
};