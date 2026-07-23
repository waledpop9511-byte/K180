#pragma once
#include "pch.h"

class CRefDropGold;
class CRefDropOptLvlSel;
class CRefDropClassSel_Equip;
class CRefDropClassSel_RareEquip;
class CRefDropClassSel_Recover;
class CRefDropClassSel_Cure;
class CRefDropClassSel_Ammo;
class CRefDropClassSel_Scroll;
class CRefDropClassSel_Reinforce;
class CRefDropClassSel_AlchemyTablet;
class CRefDropClassSel_AlchemyMagicStone;
class CRefDropClassSel_AlchemyAttrStone;

struct E_REF_ITEM_DROP_TABLE
{
	enum Enum
	{
		REF_DROP_GOLD,
		REF_DROP_OPT_LVL_SEL,
		REF_DROP_CLASS_SEL_EQUIP,
		REF_DROP_CLASS_SEL_RARE_EQUIP,
		REF_DROP_CLASS_SEL_RECOVER,
		REF_DROP_CLASS_SEL_CURE,
		REF_DROP_CLASS_SEL_AMMO,
		REF_DROP_CLASS_SEL_SCROLL,
		REF_DROP_CLASS_SEL_REINFORCE,
		REF_DROP_CLASS_SEL_ALCHEMY_TABLET,
		REF_DROP_CLASS_SEL_ALCHEMY_MAGIC_STONE,
		REF_DROP_CLASS_SEL_ALCHEMY_ATTR_STONE,
		COUNT 
	};
};

struct SDropRefDataContainer
{
#if 0
	std::map<int, CRefDropGold*> m_mapRefDropGold;
	std::map<int, CRefDropOptLvlSel*> m_mapRefDropOptLvlSel;
	std::map<int, CRefDropClassSel_Equip*> m_mapRefDropClassSel_Equip;
	std::map<int, CRefDropClassSel_RareEquip*> m_mapRefDropClassSel_RareEquip;
	std::map<int, CRefDropClassSel_Recover*> m_mapRefDropClassSel_Recover;
	std::map<int, CRefDropClassSel_Cure*> m_mapRefDropClassSel_Cure;
	std::map<int, CRefDropClassSel_Ammo*> m_mapRefDropClassSel_Ammo;
	std::map<int, CRefDropClassSel_Scroll*> m_mapRefDropClassSel_Scroll;
	std::map<int, CRefDropClassSel_Reinforce*> m_mapRefDropClassSel_Reinforce;
	std::map<int, CRefDropClassSel_AlchemyTablet*> m_mapRefDropClassSel_AlchemyTablet;
	std::map<int, CRefDropClassSel_AlchemyMagicStone*> m_mapRefDropClassSel_AlchemyMagicStone;
	std::map<int, CRefDropClassSel_AlchemyAttrStone*> m_mapRefDropClassSel_AlchemyAttrStone;
#endif

	std::map<int, void*> m_mapRefDropGold;
	std::map<int, void*> m_mapRefDropOptLvlSel;
	std::map<int, void*> m_mapRefDropClassSel_Equip;
	std::map<int, void*> m_mapRefDropClassSel_RareEquip;
	std::map<int, void*> m_mapRefDropClassSel_Recover;
	std::map<int, void*> m_mapRefDropClassSel_Cure;
	std::map<int, void*> m_mapRefDropClassSel_Ammo;
	std::map<int, void*> m_mapRefDropClassSel_Scroll;
	std::map<int, void*> m_mapRefDropClassSel_Reinforce;
	std::map<int, void*> m_mapRefDropClassSel_AlchemyTablet;
	std::map<int, void*> m_mapRefDropClassSel_AlchemyMagicStone;
	std::map<int, void*> m_mapRefDropClassSel_AlchemyAttrStone;

	bool AssignOriginalDataOnLoad();
	void Dump();

	void ResetMap(E_REF_ITEM_DROP_TABLE::Enum eMapType);

	void ReassignMap(E_REF_ITEM_DROP_TABLE::Enum eMapType);

};


class CMyDropMgr
{
public:
	void Initialize();

	//Original data loaded on gs startup
	std::map<int, void*> m_arrRefDropMaps[E_REF_ITEM_DROP_TABLE::COUNT];
};

extern CMyDropMgr g_MyDropMgr;
extern SDropRefDataContainer* g_DropRefDataContainer;