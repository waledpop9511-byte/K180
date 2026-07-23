#include "pch.h"
#include "MyDropMgr.h"

CMyDropMgr g_MyDropMgr;
SDropRefDataContainer* g_DropRefDataContainer = reinterpret_cast<SDropRefDataContainer*>(0x00D16F78);

template<typename K, typename V>
void ResetMapValues(std::map<K, V*>& m)
{
	for (typename std::map<K, V*>::iterator it = m.begin(); it != m.end(); ++it)
		it->second = NULL;
}

template<typename T>
void ReassignMapValues(std::map<int, T*>& dst, const std::map<int, void*>& src)
{
	for (typename std::map<int, T*>::iterator it = dst.begin(); it != dst.end(); ++it)
	{
		std::map<int, void*>::const_iterator srcIt = src.find(it->first);
		if (srcIt != src.end())
			it->second = static_cast<T*>(srcIt->second);
		else
			it->second = NULL;
	}
}

bool SDropRefDataContainer::AssignOriginalDataOnLoad()
{
	//if not zero means its fully loaded
	if (m_mapRefDropClassSel_AlchemyAttrStone.size() == 0)
		return false;

	g_MyDropMgr.m_arrRefDropMaps[E_REF_ITEM_DROP_TABLE::REF_DROP_GOLD] = m_mapRefDropGold;
	g_MyDropMgr.m_arrRefDropMaps[E_REF_ITEM_DROP_TABLE::REF_DROP_OPT_LVL_SEL] = m_mapRefDropOptLvlSel;
	g_MyDropMgr.m_arrRefDropMaps[E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_EQUIP] = m_mapRefDropClassSel_Equip;
	g_MyDropMgr.m_arrRefDropMaps[E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_RARE_EQUIP] = m_mapRefDropClassSel_RareEquip;
	g_MyDropMgr.m_arrRefDropMaps[E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_RECOVER] = m_mapRefDropClassSel_Recover;
	g_MyDropMgr.m_arrRefDropMaps[E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_CURE] = m_mapRefDropClassSel_Cure;
	g_MyDropMgr.m_arrRefDropMaps[E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_AMMO] = m_mapRefDropClassSel_Ammo;
	g_MyDropMgr.m_arrRefDropMaps[E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_SCROLL] = m_mapRefDropClassSel_Scroll;
	g_MyDropMgr.m_arrRefDropMaps[E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_REINFORCE] = m_mapRefDropClassSel_Reinforce;
	g_MyDropMgr.m_arrRefDropMaps[E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_ALCHEMY_TABLET] = m_mapRefDropClassSel_AlchemyTablet;
	g_MyDropMgr.m_arrRefDropMaps[E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_ALCHEMY_MAGIC_STONE] = m_mapRefDropClassSel_AlchemyMagicStone;
	g_MyDropMgr.m_arrRefDropMaps[E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_ALCHEMY_ATTR_STONE] = m_mapRefDropClassSel_AlchemyAttrStone;
	return true;
}

void SDropRefDataContainer::Dump()
{
}

void SDropRefDataContainer::ResetMap(E_REF_ITEM_DROP_TABLE::Enum eMapType)
{
	switch (eMapType)
	{
	case E_REF_ITEM_DROP_TABLE::REF_DROP_GOLD:
		ResetMapValues(m_mapRefDropGold);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_OPT_LVL_SEL:
		ResetMapValues(m_mapRefDropOptLvlSel);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_EQUIP:
		ResetMapValues(m_mapRefDropClassSel_Equip);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_RARE_EQUIP:
		ResetMapValues(m_mapRefDropClassSel_RareEquip);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_RECOVER:
		ResetMapValues(m_mapRefDropClassSel_Recover);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_CURE:
		ResetMapValues(m_mapRefDropClassSel_Cure);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_AMMO:
		ResetMapValues(m_mapRefDropClassSel_Ammo);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_SCROLL:
		ResetMapValues(m_mapRefDropClassSel_Scroll);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_REINFORCE:
		ResetMapValues(m_mapRefDropClassSel_Reinforce);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_ALCHEMY_TABLET:
		ResetMapValues(m_mapRefDropClassSel_AlchemyTablet);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_ALCHEMY_MAGIC_STONE:
		ResetMapValues(m_mapRefDropClassSel_AlchemyMagicStone);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_ALCHEMY_ATTR_STONE:
		ResetMapValues(m_mapRefDropClassSel_AlchemyAttrStone);
		break;
	default:
		break;
	}
}

void SDropRefDataContainer::ReassignMap(E_REF_ITEM_DROP_TABLE::Enum eMapType)
{
	const std::map<int, void*>& srcMap = g_MyDropMgr.m_arrRefDropMaps[eMapType];

	switch (eMapType)
	{
	case E_REF_ITEM_DROP_TABLE::REF_DROP_GOLD:
		ReassignMapValues(m_mapRefDropGold, srcMap);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_OPT_LVL_SEL:
		ReassignMapValues(m_mapRefDropOptLvlSel, srcMap);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_EQUIP:
		ReassignMapValues(m_mapRefDropClassSel_Equip, srcMap);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_RARE_EQUIP:
		ReassignMapValues(m_mapRefDropClassSel_RareEquip, srcMap);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_RECOVER:
		ReassignMapValues(m_mapRefDropClassSel_Recover, srcMap);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_CURE:
		ReassignMapValues(m_mapRefDropClassSel_Cure, srcMap);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_AMMO:
		ReassignMapValues(m_mapRefDropClassSel_Ammo, srcMap);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_SCROLL:
		ReassignMapValues(m_mapRefDropClassSel_Scroll, srcMap);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_REINFORCE:
		ReassignMapValues(m_mapRefDropClassSel_Reinforce, srcMap);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_ALCHEMY_TABLET:
		ReassignMapValues(m_mapRefDropClassSel_AlchemyTablet, srcMap);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_ALCHEMY_MAGIC_STONE:
		ReassignMapValues(m_mapRefDropClassSel_AlchemyMagicStone, srcMap);
		break;
	case E_REF_ITEM_DROP_TABLE::REF_DROP_CLASS_SEL_ALCHEMY_ATTR_STONE:
		ReassignMapValues(m_mapRefDropClassSel_AlchemyAttrStone, srcMap);
		break;
	default:
		break;
	}
}

DWORD WINAPI DropDumpWorker(LPVOID lpParam)
{
	while (true)
	{
		Sleep(5000);
		if (g_DropRefDataContainer == NULL)
			continue;

		bool assigned = g_DropRefDataContainer->AssignOriginalDataOnLoad();
		if (assigned)
		{
			LOG_WRITE(LOG_WARNING, "Finish assign drop reference data");
			break;
		}
	}
	return 0;
}

void CMyDropMgr::Initialize()
{
	CreateThread(NULL, 0, DropDumpWorker, NULL, 0, NULL);
}