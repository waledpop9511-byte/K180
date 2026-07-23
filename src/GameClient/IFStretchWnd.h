#pragma once
#include "pch.h"


class CIFStretchWnd
{
public:
	void SetEdgeTextures(const std::string& strLeft, const std::string& strTop, const std::string& strRight, const std::string& strBottom);
	void SetCornerTextures(const std::string& strTexturePath);
};