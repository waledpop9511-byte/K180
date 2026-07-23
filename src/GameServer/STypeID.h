#pragma once
#include "pch.h"

class STypeID
{
#define IS_CASH_ITEM_OFFSET 0
#define IS_CASH_ITEM_SIZE 1
#define IS_CASH_ITEM_MASK ((1 << IS_CASH_ITEM_SIZE) - 1) << IS_CASH_ITEM_OFFSET

#define IS_BIONIC_OFFSET (IS_CASH_ITEM_OFFSET + IS_CASH_ITEM_SIZE)
#define IS_BIONIC_SIZE 1
#define IS_BIONIC_MASK ((1 << IS_BIONIC_SIZE) - 1) << IS_BIONIC_OFFSET

#define FIRST_GROUP_OFFSET (IS_BIONIC_OFFSET + IS_BIONIC_SIZE)
#define FIRST_GROUP_SIZE 3
#define FIRST_GROUP_MASK ((1 << FIRST_GROUP_SIZE) - 1) << FIRST_GROUP_OFFSET


#define SECOND_GROUP_OFFSET (FIRST_GROUP_OFFSET + FIRST_GROUP_SIZE)
#define SECOND_GROUP_SIZE 2
#define SECOND_GROUP_MASK ((1 << SECOND_GROUP_SIZE) - 1) << SECOND_GROUP_OFFSET

#define THIRD_GROUP_OFFSET (SECOND_GROUP_OFFSET + SECOND_GROUP_SIZE)
#define THIRD_GROUP_SIZE 4
#define THIRD_GROUP_MASK ((1 << THIRD_GROUP_SIZE) - 1) << THIRD_GROUP_OFFSET


#define FOURTH_GROUP_OFFSET (THIRD_GROUP_OFFSET + THIRD_GROUP_SIZE)
#define FOURTH_GROUP_SIZE 5
#define FOURTH_GROUP_MASK ((1 << FOURTH_GROUP_SIZE) - 1) << FOURTH_GROUP_OFFSET

	//For csror: The type id is basically 4 bytes, you have that logic @ ur src to calculate it properly (remember that / 16 / 4 and all that shit).
	//At GetFirstGroup() just return char arr[0], GetSecondGroup() return char arr[1]  blba bla.. 
private:
	WORD m_wTypeID;
public:

	STypeID(WORD wTypeID);

	WORD GetValue() const;

public:
	//TODO: maybe add vars for easier access
	bool IsCashItem() const;
	bool IsBionic() const;
	BYTE GetFirstGroup() const;
	BYTE GetSecondGroup() const;
	BYTE GetThirdGroup() const;
	BYTE GetFourthGroup() const;

	std::string Dump();

	bool IsGrabPet() const { return this->GetFirstGroup() == 1 && this->GetSecondGroup() == 2 && this->GetThirdGroup() == 3 && this->GetFourthGroup() == 4; }
	bool IsAttackPet() const { return this->GetFirstGroup() == 1 && this->GetSecondGroup() == 2 && this->GetThirdGroup() == 3 && this->GetFourthGroup() == 3; }

	static WORD MakeTypeID(BYTE firstGroup, BYTE secondGroup, BYTE thirdGroup, BYTE fourthGroup, bool isCashItem = false, bool isBionic = false)
	{
		WORD result = 0;

		// Set flags
		if (isCashItem)
			result |= (1 << IS_CASH_ITEM_OFFSET);

		if (isBionic)
			result |= (1 << IS_BIONIC_OFFSET);

		// Encode groups
		result |= (firstGroup & ((1 << FIRST_GROUP_SIZE) - 1)) << FIRST_GROUP_OFFSET;
		result |= (secondGroup & ((1 << SECOND_GROUP_SIZE) - 1)) << SECOND_GROUP_OFFSET;
		result |= (thirdGroup & ((1 << THIRD_GROUP_SIZE) - 1)) << THIRD_GROUP_OFFSET;
		result |= (fourthGroup & ((1 << FOURTH_GROUP_SIZE) - 1)) << FOURTH_GROUP_OFFSET;

		return result;
	}
};
