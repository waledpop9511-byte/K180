#pragma once
#include "pch.h"

//class CGPackageItem;
class CGShop;
class CGObjPC;
class CGPackageItem;
class CRefPackageItemData;

struct SPaymentDeviceCustoms_a5
{
	BYTE btUnk1; //8
	BYTE btUnk2; //6
	WORD wUnk3; //0x00 0x00
	WORD wUnk4; //0xFF 0x9C
	WORD wItemCount; //0x19 0x00 (item count)
	//... there are others but dont care
};

class CPaymentInfo
{
public:
	WORD wDeviceID;
};

class CPaymentDeviceCustoms
{
private:
	typedef WORD(__fastcall* FN_PAYMENT_DEVICE_HANDLE)(
		void* pUnk /* ecx */, CGPackageItem* pPackageItem, CGShop* pShop, CGObjPC* pPC,
		SPaymentDeviceCustoms_a5* pUnk_a5, CPaymentInfo* pPaymentInfo);

	static FN_PAYMENT_DEVICE_HANDLE s_pfnPaymentDevice_Handle;

	static WORD __fastcall MyPaymentDeviceHandle(void* pUnk /* ecx */, CGPackageItem* pPackageItem, CGShop* pShop, CGObjPC* pPC,
		SPaymentDeviceCustoms_a5* pUnk_a5, CPaymentInfo* pPaymentInfo);
public:
	static void Initialize();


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
	static DWORD64 GetPaymentPrice(CRefPackageItemData* pData, int nDeviceIndex);
};