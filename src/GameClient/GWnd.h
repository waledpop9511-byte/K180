#pragma once
#include "pch.h"

class CGfxRuntimeClass;

class CGWnd
{
public:
    static CGWnd* CreateInstance(CGWnd* pParent, const CGfxRuntimeClass& pType, RECT& Rect, int a4, int a5) {
        return reinterpret_cast<CGWnd * (__cdecl*)(CGWnd*, const CGfxRuntimeClass*, RECT*, int, int)>(0x00BA20B0)(
            pParent, &pType, &Rect, a4, a5);
    }
};