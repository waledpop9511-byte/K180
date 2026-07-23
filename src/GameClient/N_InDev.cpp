#include "pch.h"
#include "N_InDev.h"
#include "RemodelUtility.h"
#include "OldExpBar.h"
#include "IFSlotWithHelp.h"
#include "o_wstring.h"
#include "IRMManager.h"
#include "GInterface.h"

class CIFHelperBubbleWindow;
class CIFSlotWithHelp;
class CRefPackageItemData;
struct SPaymentInfo
{
public:
	WORD wDeviceID;
};

//Count of payment devices...
//00980DD7 | 83FE 0C                        | CMP ESI, C                                                     | This B !! count !



typedef void* (__thiscall* FN_INDEV_GET_CONTROL_2DT)(void* pSelf, int nID);
typedef void* (__thiscall* FN_CNIFUNDERMENUBAR_CREATE)(void* pSelf, int a2, int a3);
typedef bool(__fastcall* FN_WRITE_ITEM_PRICE)(CIFSlotWithHelp* pSlot, void* a2, CIFHelperBubbleWindow* pWnd);
//pDest prolly buffer
typedef void* (__thiscall* FN_GET_PAYMENT_INFO)(CRefPackageItemData* pSelf, void* pDest);
FN_INDEV_GET_CONTROL_2DT pfnInDevGetControl2dt;
FN_CNIFUNDERMENUBAR_CREATE pfnCNIFUnderMenuBar_Create;
FN_WRITE_ITEM_PRICE pfnCNIFHelperBubbleWnd_WriteItemPrice;
FN_GET_PAYMENT_INFO pfnGetPaymentInfo;

#define FN_INDEV_GET_CONTROL_2DT_OFFSET		0x0046E060
#define FN_CNIFUNDERMENUBAR_CREATE_OFFSET	0x0060DF30
#define FN_HELPER_BUBBLE_WND_WRITE_ITEM_PRICE_OFFSET		0x006784A0
#define FN_GET_PAYMENT_INFO_OFFSET		0x009809C0

//Default 11
#define FN_PATCH_PAYMENT_DEVICE_COUNT_OFFSET_1		(0x00980DD7 + 2)
#define FN_PATCH_PAYMENT_DEVICE_COUNT_OFFSET_2		(0x00980E1E + 2)

#define PATCH_PAYMENT_DEVICE_PRICEPOLICYOFITEM_OBJ_SIZE_OFFSET		(0x0095444C + 1)
#define PATCH_REFPACKAGEITEMDATA_OBJ_SIZE_OFFSET					(0x009541E5 + 1)
void* pMenuBar = NULL;

int nIdx = 0;

void* __fastcall MyGetControl2dt(void* pSelf, void* /* dummy edx */, int nID)
{
	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();
	return pfnInDevGetControl2dt(pSelf, nID);
	//printf("%s entered\n", __FUNCTION__);
	if (pMenuBar != NULL && pSelf == pMenuBar)
	{
		if (nID >= 20 && nID <= 29)
		{
			int idx = nID - 20;

			int nResID = 150 + idx;
			void* pReplacement = pfnInDevGetControl2dt(pSelf, nResID);
			printf("replacing texture %d->%d\n", nID, nResID);
			return pReplacement;
		}
#if 1 == 0
		if (nID == 20)
		{
			printf("%s - create gauge, ret 0x%x\n", __FUNCTION__, dwRetAddr);
		}
#endif
	}
	return pfnInDevGetControl2dt(pSelf, nID);
}

void* __fastcall MyCNIFUnderMenuBar_Create(void* pSelf, void* /* dummy edx */, int a2, int a3)
{
	printf("%s entered\n", __FUNCTION__);
	pMenuBar = pSelf;

	COldExpBar::SetExpGaugeTextureID(150);

	void* pRes = pfnCNIFUnderMenuBar_Create(pSelf, a2, a3);
	return pRes;
}

CRefPackageItemData* GetPackageItemData(CIFSlotWithHelp* pSlot)
{
	void* pFirst = MEMUTIL_READ_BY_PTR_OFFSET(pSlot, 0x568, void*);
	CRefPackageItemData* pRefData = reinterpret_cast<CRefPackageItemData* (__thiscall*)(void*)>(0x008BF0C0)(pFirst);
	printf("pRefData = 0x%x\n", pRefData);

	return pRefData;
}

WORD GetPaymentDeviceID(CRefPackageItemData* pData)
{
	return MEMUTIL_READ_BY_PTR_OFFSET(pData, 0xD0, WORD);
}

//0 -> 1
//1 -> 2
//2 -> 4
//3 -> 8
//4 -> 16
//5 -> 32
//6 -> 64
//7 -> 128
//8 -> 256
//9 -> 512
//10 -> 1024
//11 -> 2048
//12 -> 4096
//13 -> 8192
//...
DWORD64 GetPaymentPrice(CRefPackageItemData* pData, int nDeviceIndex)
{
	return MEMUTIL_READ_BY_PTR_OFFSET(pData, 0xD8 + (8 * nDeviceIndex), DWORD64);
}

typedef void* (__thiscall* FN_CREATE_PAYMENT_CONFIRMATION)(void* pSelf);
FN_CREATE_PAYMENT_CONFIRMATION pfnCreatePaymentConfirmation;

void* __fastcall MyCreateConfirmationBox(void* pSelf, void* /* dummy edx */)
{
	return pfnCreatePaymentConfirmation(pSelf);
	struct sro_rect
	{
		int values[4];
	};

	sro_rect rect;
	rect.values[0] = 0;
	rect.values[1] = 80;
	rect.values[2] = 327;
	rect.values[3] = 22;

	void* pMem1 = malloc(128);
	ZeroMemory(pMem1, 128);

	reinterpret_cast<void(__thiscall*)(void*, void*)>(0x00B8F420)(pSelf, pMem1);
	CIRMManager* pIRM = (CIRMManager*)MEMUTIL_ADD_PTR(pSelf, 0x1BC);

	void* pResObj_4 = pIRM->GetResObj<void>(4, 1); //CIFNormalTile

	void* pCIF_NPCWindow = reinterpret_cast<void* (__thiscall*)(CGInterface*)>(0x00798D40)(g_pCGInterface); //CIF_NPCWindow

	void* p_v6 = reinterpret_cast<void* (__thiscall*)(void*)>(0x00703FC0)(pCIF_NPCWindow); //CIF_NPCTalk

	void* tmpPtr = MEMUTIL_READ_BY_PTR_OFFSET(pSelf, 0x82C, void*); //CSOPackageItem
	void* p_v7 = reinterpret_cast<void* (__thiscall*)(void*)>(0x8BF0C0)(tmpPtr); //CRefPackageItemData
	void* pTmpPackageItemInfo = malloc(1000);
	ZeroMemory(pTmpPackageItemInfo, 1000);
	
	void* pPaymentData = reinterpret_cast<void* (__thiscall*)(void*, void*)>(0x009809C0)(p_v7, pTmpPackageItemInfo);
	printf("pPaymentData = 0x%x\n", pPaymentData);
	WORD wDeviceID = GetPaymentDeviceID((CRefPackageItemData*)p_v7);
	DWORD64 qwPrice = GetPaymentPrice((CRefPackageItemData*)p_v7, 2048);

	printf("Confirmation ->  %d, price = %lu squirrels", wDeviceID, qwPrice);

	reinterpret_cast<void(__stdcall*)()>(0x00667120);
	return pfnCreatePaymentConfirmation(pSelf);
}


bool __fastcall MyWritePriceText(CIFSlotWithHelp* pSlot, void* a2, CIFHelperBubbleWindow* pWnd)
{
	printf("%s - pSlot = 0x%x, a2 = 0x%x, a3 = 0x%x\n", __FUNCTION__, pSlot, a2, pWnd);
	bool bOrigRes = pfnCNIFHelperBubbleWnd_WriteItemPrice(pSlot, a2, pWnd);

	try
	{
		//o_wstring str(L"Bla bla bla");


		CRefPackageItemData* pPackageItemData = GetPackageItemData(pSlot);
		if (pPackageItemData != NULL)
		{
			WORD wDeviceID = GetPaymentDeviceID(pPackageItemData);

#ifdef __PRINT_PAYMENT_DEVICE_PRICE_VALS__
			for (int i = 0; i < 15; i++)
			{
				printf("%d -> %lu\n", i, GetPaymentPrice(pPackageItemData, i));
			}
#endif

			if (wDeviceID & 2048)
			{
				DWORD64 qwPrice = GetPaymentPrice(pPackageItemData, 11);
				wchar_t wszBuffer[1024] = { 0 };
				wsprintf(wszBuffer, L"Device %d, price = %lu squirrels", wDeviceID, qwPrice);

				o_wstring str(wszBuffer);
				reinterpret_cast<void(__thiscall*)(CIFHelperBubbleWindow*, o_wstring&, int, DWORD, int, int)>(
					0x00776D20)(pWnd, str, 0, 0xFFAABB33, 0, 2);
			}

			if (wDeviceID & 4096)
			{
				DWORD64 qwPrice = GetPaymentPrice(pPackageItemData, 12);

				wchar_t wszBuffer[1024] = { 0 };
				wsprintf(wszBuffer, L"Device %d, price = %lu honeybadgers", wDeviceID, qwPrice);

				o_wstring str(wszBuffer);
				reinterpret_cast<void(__thiscall*)(CIFHelperBubbleWindow*, o_wstring&, int, DWORD, int, int)>(
					0x00776D20)(pWnd, str, 0, 0xFF0000FF, 0, 2);
			}


			if (wDeviceID & 8192)
			{
				DWORD64 qwPrice = GetPaymentPrice(pPackageItemData, 13);

				wchar_t wszBuffer[1024] = { 0 };
				wsprintf(wszBuffer, L"Device %d, price = %lu ponies", wDeviceID, qwPrice);

				o_wstring str(wszBuffer);
				reinterpret_cast<void(__thiscall*)(CIFHelperBubbleWindow*, o_wstring&, int, DWORD, int, int)>(
					0x00776D20)(pWnd, str, 0, 0xFFFF0000, 0, 2);
			}

			if (wDeviceID & 4096)
				printf("device 4096\n");

			if (wDeviceID & 1)
				printf("device 1\n");
		}
	}
	catch (...)
	{

	}
	return bOrigRes;
}

void N_InDev::Initialize()
{
	//patch device count for flag stuff @ client reading... 2 more for 2048 & 4096
	MEMUTIL_WRITE_VALUE(BYTE, FN_PATCH_PAYMENT_DEVICE_COUNT_OFFSET_1, 20);
	MEMUTIL_WRITE_VALUE(BYTE, FN_PATCH_PAYMENT_DEVICE_COUNT_OFFSET_2, 20);
	MEMUTIL_WRITE_VALUE(BYTE, PATCH_PAYMENT_DEVICE_PRICEPOLICYOFITEM_OBJ_SIZE_OFFSET, 120);
	MEMUTIL_WRITE_VALUE(DWORD, PATCH_REFPACKAGEITEMDATA_OBJ_SIZE_OFFSET, 1000);

	pfnInDevGetControl2dt = reinterpret_cast<FN_INDEV_GET_CONTROL_2DT>(FN_INDEV_GET_CONTROL_2DT_OFFSET);
	pfnCNIFUnderMenuBar_Create = reinterpret_cast<FN_CNIFUNDERMENUBAR_CREATE>(FN_CNIFUNDERMENUBAR_CREATE_OFFSET);
	pfnCNIFHelperBubbleWnd_WriteItemPrice = reinterpret_cast<FN_WRITE_ITEM_PRICE>(FN_HELPER_BUBBLE_WND_WRITE_ITEM_PRICE_OFFSET);
	pfnGetPaymentInfo = reinterpret_cast<FN_GET_PAYMENT_INFO>(FN_GET_PAYMENT_INFO_OFFSET);
	pfnCreatePaymentConfirmation = reinterpret_cast<FN_CREATE_PAYMENT_CONFIRMATION>(0x007C3F70);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)pfnInDevGetControl2dt, MyGetControl2dt);
	DetourAttach(&(PVOID&)pfnCNIFUnderMenuBar_Create, MyCNIFUnderMenuBar_Create);
	DetourAttach(&(PVOID&)pfnCNIFHelperBubbleWnd_WriteItemPrice, MyWritePriceText);
	DetourAttach(&(PVOID&)pfnCreatePaymentConfirmation, MyCreateConfirmationBox);
	DetourTransactionCommit();
}