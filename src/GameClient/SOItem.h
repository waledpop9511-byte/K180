#include "pch.h"
#include "MemoryUtility.h"

class CSOItem
{
public:
	void SetActiveShit(bool bActive)
	{
		MEMUTIL_WRITE_BY_PTR_OFFSET(this, 0x20, bool, bActive);
	}

	DWORD GetObjectID() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x34, DWORD);
	}
};
