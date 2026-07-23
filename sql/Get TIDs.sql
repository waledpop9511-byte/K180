SELECT CodeName128, CashItem, Bionic, TypeID1, TypeID2, TypeID3, TypeID4 FROM _RefObjCommon WHERE CodeName128 like '%GLOBAL_CHAT%' AND Service=1

SELECT CodeName128, CashItem, Bionic, TypeID1, TypeID2, TypeID3, TypeID4 FROM  _RefObjCommon WHERE CodeName128 LIKE '%HWAN%'
	AND CodeName128 NOT LIKE '%QNO%' AND CodeName128 NOT LIKE '%TIME%' AND CodeName128 NOT LIKE '%STONE%' AND Service=1

SELECT CodeName128, CashItem, Bionic, TypeID1, TypeID2, TypeID3, TypeID4 FROM  _RefObjCommon WHERE CodeName128 LIKE '%MONSTERSCROLL%' AND Service=1


SELECT CodeName128, CashItem, Bionic, TypeID1, TypeID2, TypeID3, TypeID4 FROM  _RefObjCommon WHERE CodeName128 = 'ITEM_QNO_RM_FLYSHIP2_2_02' AND Service=1

