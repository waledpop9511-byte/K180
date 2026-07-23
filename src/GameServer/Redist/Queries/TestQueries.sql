USE SRO_VT_SHARD
SELECT CharID, CharName16, LatestRegion, PosX, PosY, PosZ FROM _Char

USE SR_ADDON_DB
INSERT INTO _InstantTeleportDelivery(CharID, WorldLayerID, WorldID, RegionID, PosX, PosY, PosZ)
	VALUES(6694, 1, 1, 25000, 950.4645, -32.60888, 1383.067)

INSERT INTO _InstantCharReloadDelivery(CharID) VALUES(6694)

INSERT INTO _InstantItemDelivery(CharID, StorageType, CodeName, Count, Plus)
	VALUES(6694, 0, 'ITEM_CH_TBLADE_01_A', 1, 3)
	
INSERT INTO _InstantMobSpawnNearPlayerDelivery(CharID, Type, Range, RefObjID) VALUES(6694, 3, 15.0, 1933)

INSERT INTO _InstantMobSpawnAtPosDelivery(ServerID, WorldLayerID, WorldID, RegionID, PosX, PosY, PosZ, MobType, Range, RefObjID)
	VALUES(1, 1, 1, 24744, 993.000, -8.497, 1396.000, 3, 5.0, 1933)


INSERT INTO _InstantHwanLevelDelivery(CharID, Level) VALUES(6694, 1)