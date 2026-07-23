#include "pch.h"
#include "PaymentDeviceCustoms.h"
#include "IGObj.h"
#include "GObjPC.h"
#include "GItem.h"
#include "GStorage.h"
#include "GPackageItem.h"

CPaymentDeviceCustoms::FN_PAYMENT_DEVICE_HANDLE CPaymentDeviceCustoms::s_pfnPaymentDevice_Handle;

#define FN_PAYMENT_DEVICE_HANDLE_OFFSET				0x00617360
#define PAYMENT_DEVICE_PATCH_REGISTER_OFFSET		0x006A98CB

void CPaymentDeviceCustoms::Initialize()
{
	MEMUTIL_WRITE_VALUE(BYTE, PAYMENT_DEVICE_PATCH_REGISTER_OFFSET, MEMUTIL_ASM_OPCODE_SHORT_JUMP);

	s_pfnPaymentDevice_Handle = reinterpret_cast<FN_PAYMENT_DEVICE_HANDLE>(
		FN_PAYMENT_DEVICE_HANDLE_OFFSET
		);

	DetourTransactionBegin();
	DetourAttach(&(PVOID&)s_pfnPaymentDevice_Handle, CPaymentDeviceCustoms::MyPaymentDeviceHandle);
	DetourTransactionCommit();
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
DWORD64 CPaymentDeviceCustoms::GetPaymentPrice(CRefPackageItemData* pData, int nDeviceIndex)
{
	return MEMUTIL_READ_BY_PTR_OFFSET(pData, 0x08 + (8 * nDeviceIndex), DWORD64);
}
//can you send this file and its header
WORD __fastcall CPaymentDeviceCustoms::MyPaymentDeviceHandle(void* pUnk /* ecx */, CGPackageItem* pPackageItem, CGShop* pShop, CGObjPC* pPC,
	SPaymentDeviceCustoms_a5* pUnk_a5, CPaymentInfo* pPaymentInfo)
{
#define ADHOC_CHAR_INV_MAX_SLOT 109
#define ADHOC_TEST_COUPON_CODENAME "ITEM_CH_TBLADE_01_A"

	DWORD dwRetAddr = (DWORD)REMODEL_GET_RETURN_ADDRESS();

	//item count for test

	std::string strItemCodename = pPackageItem->GetCodeName();

	LOG_WRITE(LOG_WARNING, "%s - PackageItem = %s\n", __FUNCTION__, strItemCodename.c_str());

	LOG_WRITE(LOG_WARNING, "%s entered, ret addr = 0x%x,  pUnk = 0x%x, pPackageItem = 0x%x, CGShop = 0x%x, pPC = 0x%x, a5 = 0x%x (item count = %d), a6 = 0x%x\n",
		__FUNCTION__, dwRetAddr, pUnk, pPackageItem, pShop, pPC, pUnk_a5, pUnk_a5->wItemCount, pPaymentInfo);

	//Handle the original payment things (gold etc)
	WORD wOrigRes = s_pfnPaymentDevice_Handle(pUnk, pPackageItem, pShop, pPC, pUnk_a5, pPaymentInfo);

	if (wOrigRes != 1)
		return wOrigRes;

	LOG_WRITE(LOG_WARNING, "%s - payment device = %d\n", __FUNCTION__, pPaymentInfo->wDeviceID);

	for (int i = 0; i < 15; i++)
	{
		printf("%d -> %lu\n", i, GetPaymentPrice((CRefPackageItemData*)pPaymentInfo, i));
	}


	printf("Is_2048 = %d, Is_4096 = %d, Is_8192 = %d\n", pPaymentInfo->wDeviceID & 2048, pPaymentInfo->wDeviceID & 4096, pPaymentInfo->wDeviceID & 8192);

	bool bRequireCoupon = pPaymentInfo->wDeviceID & 2048;
	bool bRequireSquirrels = pPaymentInfo->wDeviceID & 4096;
	bool bRequireHoneybadgers = pPaymentInfo->wDeviceID & 8192;

	bool bFoundCoupon = false;
	bool bHasSquirrels = false;
	bool bHasHoneybadgers = false;

	if (bRequireCoupon)
	{
		DWORD64 qwPrice = GetPaymentPrice((CRefPackageItemData*)pPaymentInfo, 11);
		qwPrice *= pUnk_a5->wItemCount;

		LOG_WRITE(LOG_WARNING, "%s - this is a package item (2048), price = %llu\n", __FUNCTION__, qwPrice);

		int nCouponCount = 0;

		for (int i = 0; i < ADHOC_CHAR_INV_MAX_SLOT; i++)
		{
			IGObj* pItem = pPC->GetItemAtStorageSlot(i);
			if (pItem == NULL)
				continue;

			if (strcmp(pItem->GetCodeName(), ADHOC_TEST_COUPON_CODENAME) == 0)
				nCouponCount += ((CGItem*)(pItem))->GetStackCount();
		}

		if (nCouponCount >= qwPrice)
			bFoundCoupon = true;
	}

	if (bRequireSquirrels)
	{
		DWORD64 qwPrice = GetPaymentPrice((CRefPackageItemData*)pPaymentInfo, 12);
		qwPrice *= pUnk_a5->wItemCount;

		LOG_WRITE(LOG_WARNING, "%s - this is a package item (4096), req price = %llu\n", __FUNCTION__, qwPrice);

		if (pPC->GetRemainSkillPoint() < qwPrice)
			bHasSquirrels = false;
	}



	if (bRequireHoneybadgers)
	{
		DWORD64 qwPrice = GetPaymentPrice((CRefPackageItemData*)pPaymentInfo, 13);
		//Dont multiply price by level here (makes no sense)
		if (qwPrice < pPC->GetLevel())
			bHasHoneybadgers = false;

		LOG_WRITE(LOG_WARNING, "%s - this is a package item (8192), req price = %llu\n", __FUNCTION__, qwPrice);
	}


	if (!bFoundCoupon && bRequireCoupon)
	{
		LOG_WRITE(LOG_WARNING, "Coupon item not found...");
		return 0;
	}

	if (!bHasSquirrels && bRequireSquirrels)
	{
		LOG_WRITE(LOG_WARNING, "Not enough squirrels...");
		return 0;
	}

	if (!bHasHoneybadgers && bRequireHoneybadgers)
	{
		LOG_WRITE(LOG_WARNING, "Not enough honeybadgers...");
		return 0;
	}

	if (bRequireCoupon)
	{
		LOG_WRITE(LOG_WARNING, "Consuming coupon...");
		DWORD64 qwPrice = GetPaymentPrice((CRefPackageItemData*)pPaymentInfo, 11);
		CGStorage::DeleteOrConsumeItem(pPC, ADHOC_TEST_COUPON_CODENAME, qwPrice);
	}

	if (bRequireSquirrels)
	{
		LOG_WRITE(LOG_WARNING, "Consuming squirrels...");
		//... do something else
	}

	if (bRequireHoneybadgers)
	{
		LOG_WRITE(LOG_WARNING, "Consuming honeybadgers...");
		//... do something else
	}

	return 1;
}