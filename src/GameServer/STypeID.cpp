#include "pch.h"
#include "STypeID.h"

STypeID::STypeID(WORD wTypeID)
{
	m_wTypeID = wTypeID;
}

WORD STypeID::GetValue() const
{
	return m_wTypeID;
}

bool STypeID::IsCashItem() const
{
	//in csror like return m_tid_array[0];
	return (m_wTypeID & IS_CASH_ITEM_MASK) >> IS_CASH_ITEM_OFFSET > 0;
}

bool STypeID::IsBionic() const
{
	return (m_wTypeID & IS_BIONIC_MASK) >> IS_BIONIC_OFFSET > 0;
}

BYTE STypeID::GetFirstGroup() const
{
	//in csror like return m_tid_array[0];
	return ((m_wTypeID & FIRST_GROUP_MASK) >> FIRST_GROUP_OFFSET);
}

BYTE STypeID::GetSecondGroup() const
{
	return ((m_wTypeID & SECOND_GROUP_MASK) >> SECOND_GROUP_OFFSET);
}

BYTE STypeID::GetThirdGroup() const
{
	return ((m_wTypeID & THIRD_GROUP_MASK) >> THIRD_GROUP_OFFSET);
}

BYTE STypeID::GetFourthGroup() const
{
	return ((m_wTypeID & (WORD)FOURTH_GROUP_MASK) >> FOURTH_GROUP_OFFSET);
}


std::string STypeID::Dump()
{
	char buf[64];
	sprintf(buf, "%d %d %d %d", this->GetFirstGroup(), this->GetSecondGroup(), this->GetThirdGroup(), this->GetFourthGroup());
	return std::string(buf);
}