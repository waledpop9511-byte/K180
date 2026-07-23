#include "pch.h"
#include "MemoryUtility.h"
class CIFEdit;

class CIFWholeChat
{
public:
	CIFEdit* GetEdit() const
	{
		return MEMUTIL_READ_BY_PTR_OFFSET(this, 0x7B8, CIFEdit*);
	}
};
