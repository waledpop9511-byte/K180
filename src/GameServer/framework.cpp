#include "pch.h"
#include "framework.h"

bool IsFloatApproximatelyEqual(float a, float b, float epsilon)
{
	return std::fabs(a - b) < epsilon;
}
