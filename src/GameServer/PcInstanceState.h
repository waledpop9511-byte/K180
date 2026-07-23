#pragma once
#include "pch.h"

struct E_PC_INSTANCE_STATE_INT
{
	enum Enum
	{
		CREATE_TIME_STAMP = 0,
		TODAY_TRADE_COUNT_PER_HWID = 1, //global, hwid
		TODAY_TRADE_COUNT_FOR_CHARID = 2, //per char id
		LAST_USED_GLOBAL_CHAT_ITEM_REF_ID = 3,
		LAST_GUILD_RECALL_GUILD_TIMESTAMP = 4,
		COUNT
	};
};

struct E_PC_INSTANCE_STATE_BOOL
{
	enum Enum
	{
		IS_USING_EXTERNAL_TOOL		= 0,
		HAS_PREMIUM_SUBSCRIPTION	= 1,
		IS_USING_MACRO_TOOL			= 2, // Example for ISRO
		BLOCK_DROPS_FROM_MOBS		= 3,
		STALLNET_BLOCK_STALL_TALK_ACK	= 4,
		IS_REGISTERED_FOR_CONSIGNMENT_CARAVAN = 5,
		COUNT 
	};
};

struct E_PC_INSTANCE_STATE_STRING
{
	enum Enum
	{
		HWID = 0,
		LAST_GUILD_RECALL_CALLER_NAME = 1,
		COUNT
	};
};

class CAutoPotManager;

class CPcInstanceState
{
private:
	int m_arrInts[E_PC_INSTANCE_STATE_INT::COUNT];
	bool m_arrBools[E_PC_INSTANCE_STATE_BOOL::COUNT];
	std::string m_arrStrings[E_PC_INSTANCE_STATE_STRING::COUNT];
	CAutoPotManager* m_pAutoPotManager;

public:
	CPcInstanceState();
	~CPcInstanceState();

	int GetInt(E_PC_INSTANCE_STATE_INT::Enum eType);
	void SetInt(E_PC_INSTANCE_STATE_INT::Enum eType, int nValue);
	void SetString(E_PC_INSTANCE_STATE_STRING::Enum eType, std::string strValue);

	bool GetBool(E_PC_INSTANCE_STATE_BOOL::Enum eType);
	void SetBool(E_PC_INSTANCE_STATE_BOOL::Enum eType, bool bValue);
	const std::string& GetString(E_PC_INSTANCE_STATE_STRING::Enum eType);


	void SetAutoPotManager(CAutoPotManager* pManager);
	CAutoPotManager* GetAutoPotManager() const;
};