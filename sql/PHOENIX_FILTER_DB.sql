USE [PHOENIX_FILTER_DB]
GO
/****** Object:  UserDefinedFunction [dbo].[_GetAutoSysMsgs]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetAutoSysMsgs]()
RETURNS @Records TABLE
(
	Text NVARCHAR(128),
	Color BIGINT,
	FontSize INT
)
AS
BEGIN
	INSERT INTO @Records(Text, Color, FontSize) (SELECT Text, Color, FontSize FROM _AutoSysMsg)
	RETURN
END
GO
/****** Object:  UserDefinedFunction [dbo].[_GetAutoTopMsgs]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetAutoTopMsgs]()
RETURNS @Records TABLE
(
	Text NVARCHAR(128),
	Type TINYINT
)
AS
BEGIN
	INSERT INTO @Records(Text, Type) (SELECT Text, Type FROM _AutoTopMsg)
	RETURN
END
GO
/****** Object:  UserDefinedFunction [dbo].[_GetAutoTopMsgsByCharID]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetAutoTopMsgsByCharID]()
RETURNS @Records TABLE
(
	Text NVARCHAR(128),
	Type TINYINT,
	CharID INT
)
AS
BEGIN
	INSERT INTO @Records(Text, Type, CharID) (SELECT Text, Type, CharID FROM _AutoTopMsgByCharID)
	RETURN
END
GO
/****** Object:  UserDefinedFunction [dbo].[_GetDynamicRankings]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE FUNCTION [dbo].[_GetDynamicRankings]
(
	@RankingType TINYINT
)
RETURNS @Rankings TABLE
(
	Name VARCHAR(32),
	Guild VARCHAR(32),
	Points VARCHAR(64)
)
AS
BEGIN
	--INSERT INTO @Rankings(Name, Guild, Points) VALUES('Chernobyl2', 'SquirrelHood', 'test / xxx')
	
	IF @RankingType = 0
	BEGIN
		INSERT INTO @Rankings(Name, Guild, Points) SELECT CharName, GuildName, CONVERT(VARCHAR, Points,64) FROM _RankingEquipment ORDER BY [Rank] ASC
	END
	ELSE IF @RankingType = 1
	BEGIN
		INSERT INTO @Rankings(Name, Guild, Points) SELECT CharName, GuildName, CONCAT(CONVERT(VARCHAR, Points,64),'/',CONVERT(VARCHAR, Kills,64)) AS Point_Kills FROM _RankingUnique ORDER BY [Rank] ASC
	END
	ELSE IF @RankingType = 2
	BEGIN
		INSERT INTO @Rankings(Name, Guild, Points) SELECT GuildLeader, GuildName, CONVERT(VARCHAR, Points,64) FROM _RankingGuild ORDER BY [Rank] ASC
	END
	ELSE IF @RankingType = 3
	BEGIN
		INSERT INTO @Rankings(Name, Guild, Points) SELECT CharName, GuildName, CONCAT(CONVERT(VARCHAR, Points,64),'/',CONVERT(VARCHAR, Highscore,64) )FROM _RankingAlchemy ORDER BY [Rank] ASC
	END
	ELSE IF @RankingType = 4
	BEGIN
		INSERT INTO @Rankings(Name, Guild, Points) SELECT CharName, GuildName, CONVERT(VARCHAR, Points,64) FROM _RankingJobHunTra ORDER BY [Rank] ASC
	END
	ELSE IF @RankingType = 5
	BEGIN
		INSERT INTO @Rankings(Name, Guild, Points) SELECT CharName, GuildName, CONVERT(VARCHAR, Points,64) FROM _RankingJobThief ORDER BY [Rank] ASC
	END
--	ELSE IF @RankingType = 6
--	BEGIN
--		INSERT INTO @Rankings(Name, Guild, Points) SELECT CharName, GuildName, CONVERT(VARCHAR, Points,64) FROM _RankingHonor ORDER BY [Rank] ASC
--	END
	RETURN
END

GO
/****** Object:  UserDefinedFunction [dbo].[_GetItemBindingOptionInfo]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetItemBindingOptionInfo]
(	
	@ID64 BIGINT
) 
RETURNS @Result TABLE
(
	OptType TINYINT,
	Slot TINYINT,
	OptID INT,
	OptLvl TINYINT,
	OptValue INT,
	Param1 INT,
	Param2 INT
)
AS
BEGIN
	INSERT INTO @Result SELECT
		bOptType, nSlot, nOptID, nOptLvl, nOptValue, nParam1, nParam2 FROM SRO_VT_SHARD.dbo._BindingOptionWithItem
		WHERE (nOptID < > 0) AND (nItemDBID = @ID64) ORDER BY bOptType, nSlot
	RETURN
END
GO
/****** Object:  UserDefinedFunction [dbo].[_GetItemChestItemList]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetItemChestItemList]
(
	@CharID INT
)
RETURNS @Result TABLE
(
	[DBID] INT,
	[Name] VARCHAR(64),
	[Quantity] INT,
	[Date] DATE,
	[Type] VARCHAR(64),
	[CodeName] VARCHAR(128)
)
AS
BEGIN
	INSERT INTO @Result SELECT ID, Name, Quantity, Date, Type, CodeName FROM dbo._ItemChest WHERE CharID = @CharID
	RETURN
END
GO
/****** Object:  UserDefinedFunction [dbo].[_GetJobRankings]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetJobRankings]
(
	-- 0 = Merchant
	-- 1 = Thief
	-- 2 = Hunter
	@JobType INT
)
RETURNS @Rankings TABLE
(
	Name VARCHAR(32),
	Guild VARCHAR(32),
	Points INT
)
AS
BEGIN
	
	-- IF @JobType = 0 ...
	-- Add the SELECT statement with parameter references here
	IF @JobType = 0
	BEGIN
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[M] Chernobyl', 'SquirrelHood', 100)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[M] Chernobyl1', 'SquirrelHood', 101)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[M] Chernobyl2', 'SquirrelHood', 102)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[M] Chernobyl3', 'SquirrelHood', 103)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[M] Chernobyl4', 'SquirrelHood', 104)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[M] Chernobyl5', 'SquirrelHood', 105)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[M] Chernobyl6', 'SquirrelHood', 106)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[M] Chernobyl7', 'SquirrelHood', 107)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[M] Chernobyl8', 'SquirrelHood', 108)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[M] Chernobyl9', 'SquirrelHood', 109)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[M] Chernobyl10', 'SquirrelHood', 110)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[M] Chernobyl11', 'SquirrelHood', 111)
	END

	IF @JobType = 1
	BEGIN
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[T] Chernobyl', 'SquirrelHood', 100)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[T] Chernobyl1', 'SquirrelHood', 101)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[T] Chernobyl2', 'SquirrelHood', 102)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[T] Chernobyl3', 'SquirrelHood', 103)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[T] Chernobyl4', 'SquirrelHood', 104)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[T] Chernobyl5', 'SquirrelHood', 105)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[T] Chernobyl6', 'SquirrelHood', 106)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[T] Chernobyl7', 'SquirrelHood', 107)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[T] Chernobyl8', 'SquirrelHood', 108)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[T] Chernobyl9', 'SquirrelHood', 109)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[T] Chernobyl10', 'SquirrelHood', 110)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[AD] Chernobyl11', 'SquirrelHood', 111)
	END

	IF @JobType = 2
	BEGIN
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[H] Chernobyl', 'SquirrelHood', 100)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[H] Chernobyl1', 'SquirrelHood', 101)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[H] Chernobyl2', 'SquirrelHood', 102)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[H] Chernobyl3', 'SquirrelHood', 103)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[H] Chernobyl4', 'SquirrelHood', 104)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[H] Chernobyl5', 'SquirrelHood', 105)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[H] Chernobyl6', 'SquirrelHood', 106)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[H] Chernobyl7', 'SquirrelHood', 107)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[H] Chernobyl8', 'SquirrelHood', 108)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[H] Chernobyl9', 'SquirrelHood', 109)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[H] Chernobyl10', 'SquirrelHood', 110)
		INSERT INTO @Rankings(Name, Guild, Points) VALUES('[H] Chernobyl11', 'SquirrelHood', 111)
	END

	RETURN
END
GO
/****** Object:  UserDefinedFunction [dbo].[_GetNonCancellableBuffs]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetNonCancellableBuffs]
(	
)
RETURNS @RefSkillIDs TABLE
(
	RefSkillID INT
)
AS
BEGIN
	INSERT INTO @RefSkillIDs SELECT RefSkillID FROM _NonCancellableBuffs

	RETURN
END
GO
/****** Object:  UserDefinedFunction [dbo].[_GetPlayerAssignedTitles]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetPlayerAssignedTitles]()
RETURNS @Titles TABLE
(
	CharName VARCHAR(32),
	TitleText VARCHAR(64),
	ColorR TINYINT,
	ColorG TINYINT,
	ColorB TINYINT
)
AS
BEGIN

	-- Add the SELECT statement with parameter references here

	INSERT INTO @Titles(CharName, TitleText, ColorR, ColorG, ColorB) 
		SELECT CharName, TitleText, ColorR, ColorG, ColorB FROM [dbo].[_CharCurTitle]

	RETURN
END
GO
/****** Object:  UserDefinedFunction [dbo].[_GetRefObjectCommonData]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetRefObjectCommonData]()
RETURNS @result TABLE
(
	Service INT,
	ID INT,
	CodeName128 VARCHAR(129),
	ObjName128 VARCHAR(129),
	OrgObjCodeName128 VARCHAR(129),
	NameStrID128 VARCHAR(129),
	DescStrID128 VARCHAR(129),

	CashItem TINYINT,
	Bionic TINYINT,
	TypeID1 TINYINT,
	TypeID2 TINYINT,
	TypeID3 TINYINT,
	TypeID4 TINYINT,
	DecayTime INT,
	Country TINYINT,
	Rarity TINYINT,

	CanTrade TINYINT,
	CanSell TINYINT,
	CanBuy TINYINT,
	CanBorrow TINYINT,
	CanDrop TINYINT,
	CanPick TINYINT,
	CanRepair TINYINT,
	CanRevive TINYINT,
	CanUse TINYINT,
	CanThrow TINYINT,

	Price INT,
	CostRepair INT,
	CostRevive INT,
	CostBrorow INT,
	KeepingFee INT,
	SellPrice INT,
	ReqLevelType1 INT,
	ReqLevel1 TINYINT,
	ReqLevelType2 INT,
	ReqLevel2 TINYINT,
	ReqLevelType3 INT,
	ReqLevel3 TINYINT,
	ReqLevelType4 INT,
	ReqLevel4 TINYINT,
	MaxContain INT,

	RegionID SMALLINT,
	Dir SMALLINT,
	OffsetX SMALLINT,
	OffsetY SMALLINT,
	OffsetZ SMALLINT,
	Speed1 SMALLINT,
	Speed2 SMALLINT,
	Scale INT,
	BCHeight SMALLINT,
	BCRRadius SMALLINT,
	EventID INT,

	AssocFileObj128 VARCHAR(129),
	AssocFileDrop128 VARCHAR(129),
	AssocFileIcon128 VARCHAR(129),
	AssocFile1_128 VARCHAR(129),
	AssocFile2_128 VARCHAR(129),

	Link INT
)
AS
BEGIN
	INSERT INTO @Result SELECT * FROM SRO_VT_SHARD.dbo._RefObjCommon
	RETURN
END
GO
/****** Object:  UserDefinedFunction [dbo].[_GetRefObjects]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetRefObjects]
(	
)
RETURNS @RefObjects TABLE
(
	-- 0 = None
	-- 1 = Fellow pet
	ObjType INT,
	RefObjID INT
)
AS
BEGIN
/*
--COS_P_RABBIT
	INSERT INTO @RefObjects(ObjType, RefObjID) VALUES(1, 10369) --rabbit
	INSERT INTO @RefObjects(ObjType, RefObjID) VALUES(1, 2184) --horse (trans, first)
	*/

	/*
	ITEM_COS_P_MYOWON_SCROLL
	ITEM_COS_P_SEOWON_SCROLL
	*/
	INSERT INTO @RefObjects(ObjType, RefObjID) VALUES(1, 7493) --myawon
	--INSERT INTO @RefObjects(ObjType, RefObjID) VALUES(1, 9263)
	RETURN
END
GO
/****** Object:  UserDefinedFunction [dbo].[_GetRegionIDs]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO

-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetRegionIDs]
(
	@Type INT
)
RETURNS @RegionIDs TABLE
(
    RegionID SMALLINT
)
AS
BEGIN
	-- Fortress Region
	IF @Type = 1
	BEGIN
		INSERT INTO @RegionIDs(RegionID) SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] ---- Hotan Fortress war
											WHERE ContinentName LIKE '%FORT_HT%'
	END

	ELSE IF @Type = 2
	BEGIN
		INSERT INTO @RegionIDs(RegionID) SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] --   Jangan Fortress war
											WHERE ContinentName LIKE '%FORT_JA%'
	END

	ELSE IF @Type = 3
	BEGIN
		INSERT INTO @RegionIDs(RegionID) SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] --  Bandit Fortress war
											WHERE ContinentName LIKE '%FORT_BJ%'
	END
	
	ELSE IF @Type = 4
	BEGIN
		INSERT INTO @RegionIDs(RegionID) SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] --  Global fort area
											WHERE ContinentName LIKE '%FORT%'
	END

	-- battle arena regions
	ELSE IF @Type = 5
	BEGIN
		INSERT INTO @RegionIDs(RegionID) SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] -- Arena
											WHERE ContinentName LIKE '%ARENA%'
	END

	-- SafeZone regions
	ELSE IF @Type = 6
	BEGIN
		INSERT INTO @RegionIDs(RegionID) SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion]  -- Safezone
											WHERE IsBattleField = 0
	END

	-- Juipter regions
	ELSE IF @Type = 7
	BEGIN
		INSERT INTO @RegionIDs(RegionID) SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] -- Jupiter Area
											WHERE ContinentName LIKE '%JUPITER%'
	END

	-- Temple regions
	ELSE IF @Type = 8
	BEGIN
		INSERT INTO @RegionIDs(RegionID) SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] -- Temple Job
											WHERE ContinentName LIKE '%TEMPLE%'
	END

	-- Survivals regions
	ELSE IF @Type = 9
	BEGIN
		INSERT INTO @RegionIDs(RegionID) VALUES (25584)  -- Old Arabain unqiues Room

	END


	ELSE IF @Type = 10
	BEGIN
		INSERT INTO @RegionIDs(RegionID) VALUES (25589)  -- Camp Room Area
	END


	ELSE IF @Type = 11
	BEGIN
		INSERT INTO @RegionIDs(RegionID) VALUES (25580)  -- Survival Event Area

	END


	ELSE IF @Type = 12
	BEGIN
		INSERT INTO @RegionIDs(RegionID) VALUES (27091)  -- Event unqiues Area

	END

	ELSE IF @Type = 13
	BEGIN
		INSERT INTO @RegionIDs(RegionID) VALUES (29399)  -- Death bone STR Area
	END

	-- ---------------------------------------------------------------------------
	ELSE IF @Type = 14
	BEGIN
		INSERT INTO @RegionIDs(RegionID) VALUES (25789)  -- Bone Roc Area

	END

-- ---------------------------------------------------------------------------
	ELSE IF @Type = 15
	BEGIN
		INSERT INTO @RegionIDs(RegionID) VALUES (-32764)  -- Medusa Area

	END
	
	ELSE IF @Type = 16
	BEGIN
		INSERT INTO @RegionIDs(RegionID) VALUES (-32759)  -- Flag world
	END
	
	
	ELSE IF @Type = 17
	BEGIN
		INSERT INTO @RegionIDs(RegionID)
			SELECT wRegionID
			FROM SRO_VT_SHARD.dbo._RefRegion
			WHERE AreaName = 'Roc_Top'

		INSERT INTO @RegionIDs(RegionID) VALUES(23406)
		INSERT INTO @RegionIDs(RegionID) VALUES(23662)
		INSERT INTO @RegionIDs(RegionID) VALUES(23663)
	END
	--Survival Desert
	ELSE IF @Type = 18
	BEGIN
	INSERT INTO @RegionIDs(RegionID) VALUES(25328)
	INSERT INTO @RegionIDs(RegionID) VALUES(25329)
	INSERT INTO @RegionIDs(RegionID) VALUES(25584)
	INSERT INTO @RegionIDs(RegionID) VALUES(25585)
	END
	--Survival Palace
	ELSE IF @Type = 19
	BEGIN
	INSERT INTO @RegionIDs(RegionID) VALUES(25333)
	INSERT INTO @RegionIDs(RegionID) VALUES(25334)
	INSERT INTO @RegionIDs(RegionID) VALUES(25589)
	INSERT INTO @RegionIDs(RegionID) VALUES(25590)
	END
	--Survival arena (score)
	ELSE IF @Type = 20
	BEGIN
	INSERT INTO @RegionIDs(RegionID) VALUES(29396)
	INSERT INTO @RegionIDs(RegionID) VALUES(29397)
	INSERT INTO @RegionIDs(RegionID) VALUES(29398)
	INSERT INTO @RegionIDs(RegionID) VALUES(29399)
	INSERT INTO @RegionIDs(RegionID) VALUES(29652)
	INSERT INTO @RegionIDs(RegionID) VALUES(29653)
	INSERT INTO @RegionIDs(RegionID) VALUES(29654)
	INSERT INTO @RegionIDs(RegionID) VALUES(29655)
	INSERT INTO @RegionIDs(RegionID) VALUES(29910)
	END

	--Alchemy Dungeon
	ELSE IF @Type = 21
	BEGIN
	INSERT INTO @RegionIDs(RegionID) VALUES(-1)
	END
	--Downwhang Cave
	ELSE IF @Type = 22
	BEGIN
	INSERT INTO @RegionIDs(RegionID) VALUES(-32767)
	END
	RETURN
END

GO
/****** Object:  UserDefinedFunction [dbo].[_GetSkillChainCooldowns]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetSkillChainCooldowns]
(	
)
RETURNS @Result TABLE
(
	InitRefSkillID	INT,
	BlockRefSkillID INT,
	BlockRefItemID INT,
	BlockRefItemTypeID SMALLINT,
	SkillCooldownMs INT,
	ItemCooldownMs INT
)
AS
BEGIN
	INSERT INTO @Result SELECT InitRefSkillID, BlockRefSkillID, BlockRefItemID, BlockRefItemTypeID, SkillCooldownMs, ItemCooldownMs FROM _SkillChainCooldowns

	RETURN
END
GO
/****** Object:  UserDefinedFunction [dbo].[_GetTeleportTargets]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO


-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetTeleportTargets]
(
)
RETURNS @TeleportTargets TABLE
(
    RefTeleportID INT,
    RegionType INT
)
AS
BEGIN
	-- Get region type
	/*
		 None = 0,
        HotanFortress = 1,
        JanganFortress = 2,
        BanditFortress = 3,
        Fortress = 4,
        BattleArena = 5,
        SafeZone = 6,
        Jupiter = 7,
        Temple = 8,
        Survival = 9,
        CampRoom = 10,
        SurvivalEvent = 11,
        SurvivalUniques = 12,
        DeathBoneStr = 13,
        BoneRoc = 14,
        Medusa = 15,
        FlagWorld = 16,
        RocNest = 17,

        //Special event zones (managed). Remember to add to _GetRegionIDs() and _GetTeleportTargets()
        SurvivalDesert = 18,
        SurvivalPalace = 19,
        SurvivalArenaScore = 20,
        AlchemyDungeon = 21,
        DwCave = 22
	*/

	
	--Hotan = 153, 154, 155, 156
	--Jangan = 49, 50, 51
	--Bandit = 144, 145, 146
	----------------------------------------------------------------------------------
	--Hotan fort entry gates

    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 153,1 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_HT%')

	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 154,1 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_HT%')

	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
		 SELECT 155, 1 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_HT%')

	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
		 SELECT 156, 1 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_HT%')
	
	----------------------------------------------------------------------------------
	--Jangan fort entry gates
	 INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 49, 2 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_JA%')


	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 50, 2 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_JA%')

	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 51, 2 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_JA%')

	----------------------------------------------------------------------------------
	--Bandit fort entry gates

	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 144,3 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_BJ%')

	 INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 145,3 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_BJ%')

	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 146,3 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_BJ%')


	----------------------------------------------------------------------------------
	----------------------------------------------------------------------------------
	----------------------------------------------------------------------------------
	----------------------------------------------------------------------------------
	----------------------------------------------------------------------------------
	----------------------------------------------------------------------------------

	--Hotan fort entry gates (for global fort regions)
    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 153,4 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_HT%')

	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 154,4 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_HT%')

	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
		 SELECT 155, 4 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_HT%')

	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
		 SELECT 156, 4 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_HT%')
	
	----------------------------------------------------------------------------------
	--Jangan fort entry gates (for global fort regions)
	 INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 49, 4 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_JA%')

	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 50, 4 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_JA%')

	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 51, 4 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_JA%')

	----------------------------------------------------------------------------------
	--Bandit fort entry gates (for global fort regions)

	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 144,4 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_BJ%')

	 INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 145,4 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_BJ%')

	 INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT 146,4 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_BJ%')

	/*
    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,1 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_HT%')
	*/
	
	/*
    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,2 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_JA%')
	*/

	/*
    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,3 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT_BJ%')
	*/

	/*
    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,4 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%FORT%')
	*/

    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,5 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%ARENA%')

    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,6 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE IsBattleField = 0)

    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,7 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%JUIPTER%')

    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,8 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE ContinentName LIKE '%TEMPLE%')

    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,9 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (25584)

    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,10 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (25589)

    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,11 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (25580)

    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,12 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (27091)

    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,13 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (29399)

    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,14 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (25789)

    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,15 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (-32764)

    INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
        SELECT ID,16 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (-32759)

	
	--Roc entrance

	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) 
		SELECT 160,17 FROM [SRO_VT_SHARD].[dbo].[_RefTeleport] WHERE GenRegionID in (
			SELECT wRegionID FROM [SRO_VT_SHARD].[dbo].[_RefRegion] WHERE AreaName LIKE '%Roc_Top%')
	
	--Survival (desert)
	INSERT INTO @TeleportTargets (RefTeleportID, RegionType)
		VALUES(25328, 18)

	INSERT INTO @TeleportTargets (RefTeleportID, RegionType)
		VALUES(25329, 18)

	INSERT INTO @TeleportTargets (RefTeleportID, RegionType)
		VALUES(25584, 18)

	INSERT INTO @TeleportTargets (RefTeleportID, RegionType)
		VALUES(25585, 18)

	--Survival (palace)
	INSERT INTO @TeleportTargets (RefTeleportID, RegionType)
		VALUES(25333, 19)

	INSERT INTO @TeleportTargets (RefTeleportID, RegionType)
		VALUES(25334, 19)

	INSERT INTO @TeleportTargets (RefTeleportID, RegionType)
		VALUES(25589, 19)

	INSERT INTO @TeleportTargets (RefTeleportID, RegionType)
		VALUES(25590, 19)

	--Survival arena (score)
	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) VALUES(29396, 20)
	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) VALUES(29397, 20)
	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) VALUES(29398, 20)
	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) VALUES(29399, 20)
	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) VALUES(29652, 20)
	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) VALUES(29653, 20)
	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) VALUES(29654, 20)
	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) VALUES(29655, 20)
	INSERT INTO @TeleportTargets(RefTeleportID, RegionType) VALUES(29910, 20)


	--todo: add for alchemy dungeon (21), for dw cave (22)
	RETURN
END


GO
/****** Object:  UserDefinedFunction [dbo].[_GetUniqueMonsters]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO

-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetUniqueMonsters]()

RETURNS @UniqueInfo TABLE
(
    RefObjID         INT,
	UniqueName		 NVARCHAR(MAX)
)
AS
BEGIN
	--TEST
	INSERT INTO @UniqueInfo(RefObjID,UniqueName) SELECT B.ID,A.UniqueName
											FROM _UniqueInfo AS A
											INNER JOIN [SRO_VT_SHARD].[dbo].[_RefObjCommon] AS B
											ON A.CodeName128  = B.CodeName128  COLLATE Korean_Wansung_CI_AS
	RETURN
END

GO
/****** Object:  UserDefinedFunction [dbo].[_GetUniqueRankings]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetUniqueRankings]
(
	-- 0 = Global unique ranking
	-- 1 = Medusa ranking
	-- 2 = Death bone ranking
	@UniqueType INT
)
RETURNS @Rankings TABLE
(
	Name VARCHAR(32),
	Guild VARCHAR(32),
	Points INT,
	Kills INT
)
AS
BEGIN
	
	-- IF @UniqueType = 0 ...
	-- Add the SELECT statement with parameter references here

	IF @UniqueType = 0
	BEGIN
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[G] Chernobyl', 'SquirrelHood', 1, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[G] Chernobyl1', 'SquirrelHood', 2, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[G] Chernobyl2', 'SquirrelHood', 3, 4)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[G] Chernobyl3', 'SquirrelHood', 4, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[G] Chernobyl4', 'SquirrelHood', 5, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[G] Chernobyl5', 'SquirrelHood', 6, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[G] Chernobyl6', 'SquirrelHood', 7, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[G] Chernobyl7', 'SquirrelHood', 8, 5)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[G] Chernobyl8', 'SquirrelHood', 9, 6)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[G] Chernobyl9', 'SquirrelHood', 10, 7)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[G] Chernobyl10', 'SquirrelHood', 11, 8)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[G] Chernobyl11', 'SquirrelHood', 12, 9)
	END


	IF @UniqueType = 1
	BEGIN
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[M] Chernobyl', 'SquirrelHood', 1, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[M] Chernobyl1', 'SquirrelHood', 2, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[M] Chernobyl2', 'SquirrelHood', 3, 4)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[M] Chernobyl3', 'SquirrelHood', 4, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[M] Chernobyl4', 'SquirrelHood', 5, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[M] Chernobyl5', 'SquirrelHood', 6, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[M] Chernobyl6', 'SquirrelHood', 7, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[M] Chernobyl7', 'SquirrelHood', 8, 5)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[M] Chernobyl8', 'SquirrelHood', 9, 6)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[M] Chernobyl9', 'SquirrelHood', 10, 7)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[M] Chernobyl10', 'SquirrelHood', 11, 8)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[M] Chernobyl11', 'SquirrelHood', 12, 9)
	END

	IF @UniqueType = 2
	BEGIN
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[DB] Chernobyl', 'SquirrelHood', 1, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[DB] Chernobyl1', 'SquirrelHood', 2, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[DB] Chernobyl2', 'SquirrelHood', 3, 4)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[DB] Chernobyl3', 'SquirrelHood', 4, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[DB] Chernobyl4', 'SquirrelHood', 5, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[DB] Chernobyl5', 'SquirrelHood', 6, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[DB] Chernobyl6', 'SquirrelHood', 7, 3)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[DB] Chernobyl7', 'SquirrelHood', 8, 5)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[DB] Chernobyl8', 'SquirrelHood', 9, 6)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[DB] Chernobyl9', 'SquirrelHood', 10, 7)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[DB] Chernobyl10', 'SquirrelHood', 11, 8)
		INSERT INTO @Rankings(Name, Guild, Points, Kills) VALUES('[DB] Chernobyl11', 'SquirrelHood', 12, 9)
	END

	RETURN
END
GO
/****** Object:  Table [dbo].[_AccountLockCode]    Script Date: 4/6/2023 8:15:24 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_AccountLockCode](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[JID] [int] NOT NULL,
	[Password] [varchar](32) NOT NULL,
	[LastHwid] [varchar](128) NULL,
	[TrustLastHwid] [bit] NULL,
	[IsLocked] [bit] NULL,
 CONSTRAINT [PK__AccountLockCode] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_AutoBottomMsg]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_AutoBottomMsg](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Text] [nvarchar](128) NOT NULL,
	[DurationSec] [int] NOT NULL,
	[StartTime] [datetime] NOT NULL,
	[IsBroadcasted] [bit] NOT NULL,
 CONSTRAINT [PK__AutoBottomMsg] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_AutoSysMsg]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_AutoSysMsg](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Text] [nvarchar](128) NULL,
	[Color] [int] NULL,
	[FontSize] [int] NULL,
 CONSTRAINT [PK__AutoSysMsg] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_AutoTopMsg]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_AutoTopMsg](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Text] [nvarchar](128) NULL,
	[Type] [tinyint] NULL,
 CONSTRAINT [PK__AutoNotice] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_AutoTopMsgByCharID]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_AutoTopMsgByCharID](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Text] [nvarchar](128) NOT NULL,
	[Type] [tinyint] NOT NULL,
	[CharID] [int] NOT NULL,
 CONSTRAINT [PK__AutoTopMsgByCharID] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_AvailableTitles]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_AvailableTitles](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[Text] [varchar](64) NOT NULL,
 CONSTRAINT [PK__CustomTitles] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_CharCurTitle]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_CharCurTitle](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharName] [varchar](32) NOT NULL,
	[TitleText] [varchar](64) NOT NULL,
	[ColorR] [tinyint] NOT NULL,
	[ColorG] [tinyint] NOT NULL,
	[ColorB] [tinyint] NOT NULL,
 CONSTRAINT [PK__CharCurTitle] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_CharIconCharMappings]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_CharIconCharMappings](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharName] [varchar](64) NULL,
	[IconType] [tinyint] NULL,
	[RefIconID] [int] NULL,
 CONSTRAINT [PK__CharIconCharMappings] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_CharIconRefMappings]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_CharIconRefMappings](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[IconID] [int] NULL,
	[Type] [tinyint] NULL,
	[Path] [varchar](128) NULL,
 CONSTRAINT [PK__CharIconRefMappings] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_CharNameColors]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_CharNameColors](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharName] [varchar](16) NOT NULL,
	[ColorR] [tinyint] NOT NULL,
	[ColorG] [tinyint] NOT NULL,
	[ColorB] [tinyint] NOT NULL,
	[IsUpdated] [bit] NOT NULL,
 CONSTRAINT [PK__CharNameColors] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_ChatBlockByCharID]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_ChatBlockByCharID](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NULL,
	[BlockNormal] [bit] NULL,
	[BlockGlobal] [bit] NULL,
	[EndTime] [datetime] NULL,
 CONSTRAINT [PK__ChatBlock] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_ChatBlockByHwid]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_ChatBlockByHwid](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Hwid] [varchar](128) NULL,
	[BlockNormal] [bit] NULL,
	[BlockGlobal] [bit] NULL,
	[EndTime] [datetime] NULL,
 CONSTRAINT [PK__ChatBlockByHWID] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_DailyEventJoinCount]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_DailyEventJoinCount](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Hwid] [varchar](128) NULL,
	[EventType] [int] NOT NULL,
	[ChJoinCount] [int] NOT NULL,
	[EuJoinCount] [int] NOT NULL,
 CONSTRAINT [PK__DailyEventJoinCount] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_DevModeAccounts]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_DevModeAccounts](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Username] [varchar](32) NOT NULL,
 CONSTRAINT [PK__DevModeAccounts] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_EventWorldApplications]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_EventWorldApplications](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Hwid] [varchar](128) NULL,
	[EventType] [tinyint] NULL,
	[AppliedCount] [int] NULL,
 CONSTRAINT [PK__EventWorldApplications] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_EventWorldJoinStates]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_EventWorldJoinStates](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NULL,
	[EventType] [tinyint] NULL,
	[IsApplied] [bit] NULL,
 CONSTRAINT [PK__EventWorldFlagApplications] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_GuiEventSchedule]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_GuiEventSchedule](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Name] [varchar](64) NOT NULL,
	[Type] [tinyint] NOT NULL,
	[DayOfWeek] [varchar](16) NOT NULL,
	[StartTime] [datetime] NOT NULL,
	[DurationSec] [int] NOT NULL,
 CONSTRAINT [PK__GuiEventSchedules] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_HideClothRegionIDs]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_HideClothRegionIDs](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NULL,
 CONSTRAINT [PK__HideClothRegionIDs] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_HideMapRegionIDs]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_HideMapRegionIDs](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NOT NULL,
 CONSTRAINT [PK__HideMapRegionIDs] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_HidePlayerInfoRegions]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_HidePlayerInfoRegions](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NOT NULL,
 CONSTRAINT [PK__HidePlayerInfoRegions] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_HwidBlock]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_HwidBlock](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Hwid] [varchar](128) NULL,
	[BlockEndTime] [datetime] NULL,
 CONSTRAINT [PK__HwidBlock] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_HwidLog]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_HwidLog](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NULL,
	[Hwid] [varchar](128) NULL,
	[IP] [varchar](32) NULL,
	[Time] [datetime] NULL,
 CONSTRAINT [PK__HwidLog] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_IpLimitOverride]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_IpLimitOverride](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[IP] [varchar](32) NULL,
	[Limit] [int] NULL,
 CONSTRAINT [PK__IpLimitOverride] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_ItemAskBeforeUse]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_ItemAskBeforeUse](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RefItemID] [int] NOT NULL,
 CONSTRAINT [PK__ItemAskBeforeUse] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_ItemChest]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_ItemChest](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[Name] [varchar](64) NOT NULL,
	[Quantity] [int] NOT NULL,
	[Date] [date] NOT NULL,
	[Type] [varchar](64) NOT NULL,
	[CodeName] [varchar](128) NOT NULL,
 CONSTRAINT [PK__ItemChest] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_ItemRankPointDef]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_ItemRankPointDef](
	[CommonID] [int] NOT NULL,
	[CodeName128] [varchar](128) NOT NULL,
	[Points] [tinyint] NOT NULL
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_LastMsgDump]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_LastMsgDump](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NULL,
	[Time] [datetime] NULL,
	[ClientMsgID] [int] NULL,
	[ClientMsgDump] [varchar](max) NULL,
	[RemoteMsgID] [int] NULL,
	[RemoteMsgDump] [varchar](max) NULL,
 CONSTRAINT [PK__LastMsgBeforeDcDump] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY] TEXTIMAGE_ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_NonCancellableBuffs]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_NonCancellableBuffs](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RefSkillID] [int] NULL,
 CONSTRAINT [PK__NonCancellableBuffs] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_PartyRegionRestrictions]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_PartyRegionRestrictions](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NOT NULL,
	[OnlySameRace] [bit] NOT NULL,
	[MaxChPartyMembers] [tinyint] NOT NULL,
	[MaxEuPartyMembers] [tinyint] NOT NULL,
	[MinLevel] [tinyint] NOT NULL,
	[MaxLevel] [tinyint] NOT NULL,
 CONSTRAINT [PK__PartyRegionRestrictions] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_PlayerOnlineStates]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_PlayerOnlineStates](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[CharName] [varchar](64) NOT NULL,
	[IsOnline] [bit] NOT NULL,
 CONSTRAINT [PK__PlayerOnlineStates] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_RankingAlchemy]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_RankingAlchemy](
	[Rank] [int] NOT NULL,
	[CharName] [varchar](128) NOT NULL,
	[GuildName] [varchar](128) NOT NULL,
	[Points] [int] NOT NULL,
	[HighScore] [tinyint] NOT NULL
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_RankingEquipment]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_RankingEquipment](
	[Rank] [int] NOT NULL,
	[CharName] [varchar](128) NOT NULL,
	[GuildName] [varchar](128) NOT NULL,
	[Points] [int] NOT NULL,
	[TotalPlus] [int] NOT NULL
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_RankingGuild]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_RankingGuild](
	[Rank] [int] NOT NULL,
	[GuildLeader] [varchar](128) NOT NULL,
	[GuildName] [varchar](128) NOT NULL,
	[Points] [int] NOT NULL
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_RankingJobHunTra]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_RankingJobHunTra](
	[Rank] [int] NOT NULL,
	[CharName] [varchar](128) NOT NULL,
	[GuildName] [varchar](128) NOT NULL,
	[Points] [int] NOT NULL
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_RankingJobThief]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_RankingJobThief](
	[Rank] [int] NOT NULL,
	[CharName] [varchar](128) NOT NULL,
	[GuildName] [varchar](128) NOT NULL,
	[Points] [int] NOT NULL
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_RankingLevel]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_RankingLevel](
	[Rank] [int] NOT NULL,
	[CharName] [varchar](128) NOT NULL,
	[Datetime] [datetime] NOT NULL
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_RankingRewardItem]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_RankingRewardItem](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Rank] [int] NOT NULL,
	[RankType] [tinyint] NOT NULL,
	[ItemCodename128] [varchar](128) NOT NULL,
	[Quantity] [int] NOT NULL,
	[OptLvl] [tinyint] NOT NULL
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_RankingUnique]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_RankingUnique](
	[Rank] [int] NOT NULL,
	[CharName] [varchar](128) NOT NULL,
	[GuildName] [varchar](128) NOT NULL,
	[Points] [int] NOT NULL,
	[Kills] [int] NULL
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_ScheduleResetEventPlayTime]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_ScheduleResetEventPlayTime](
	[ID] [int] NOT NULL,
	[Hwid] [varchar](128) NOT NULL,
	[EventType] [tinyint] NOT NULL,
 CONSTRAINT [PK__ScheduleResetEventPlayTime] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_ShowEventTimer]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_ShowEventTimer](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NOT NULL,
	[DisplayTimeSec] [int] NOT NULL,
 CONSTRAINT [PK__ShowEventTimer] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_SilkPerHourData]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_SilkPerHourData](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NULL,
	[MinutesPlayed] [int] NULL,
 CONSTRAINT [PK__SilkPerHourData] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_SkillChainCooldowns]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_SkillChainCooldowns](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[InitRefSkillID] [int] NULL,
	[BlockRefSkillID] [int] NULL,
	[BlockRefItemID] [int] NULL,
	[BlockRefItemTypeID] [smallint] NULL,
	[SkillCooldownMs] [int] NULL,
	[ItemCooldownMs] [int] NULL,
 CONSTRAINT [PK__SkillChainCooldownInitSkills] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_TestInsertDB]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_TestInsertDB](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Text] [varchar](128) NULL,
 CONSTRAINT [PK__TestInsertDB] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_TopMsgPin]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_TopMsgPin](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Text] [nvarchar](128) NOT NULL,
	[StartTime] [datetime] NOT NULL,
	[EndTime] [datetime] NOT NULL,
	[IngameNotified] [bit] NULL,
 CONSTRAINT [PK__TopMsgPin] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_UniqueInfo]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_UniqueInfo](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CodeName128] [varchar](128) NULL,
	[UniqueName] [nvarchar](max) NULL,
	[Points] [int] NULL,
 CONSTRAINT [PK__UniqueInfo] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY] TEXTIMAGE_ON [PRIMARY]
GO
/****** Object:  Table [dbo].[_UserPin]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_UserPin](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Username] [varchar](16) NULL,
	[Pin] [varchar](8) NULL,
	[FailedAttempts] [tinyint] NULL,
	[IsBlocked] [bit] NULL,
	[BlockLiftTime] [datetime] NULL,
 CONSTRAINT [PK__UserPin] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]
GO
ALTER TABLE [dbo].[_AccountLockCode] ADD  CONSTRAINT [DF__AccountLockCode_TrustLastHwid]  DEFAULT ((0)) FOR [TrustLastHwid]
GO
ALTER TABLE [dbo].[_AccountLockCode] ADD  CONSTRAINT [DF__AccountLockCode_IsLocked]  DEFAULT ((0)) FOR [IsLocked]
GO
ALTER TABLE [dbo].[_ItemChest] ADD  CONSTRAINT [DF__ItemChest_Quantity]  DEFAULT ((1)) FOR [Quantity]
GO
ALTER TABLE [dbo].[_PartyRegionRestrictions] ADD  CONSTRAINT [DF__PartyRegionRestrictions_OnlySameRace]  DEFAULT ((0)) FOR [OnlySameRace]
GO
ALTER TABLE [dbo].[_PartyRegionRestrictions] ADD  CONSTRAINT [DF__PartyRegionRestrictions_MaxChPartyMembers]  DEFAULT ((8)) FOR [MaxChPartyMembers]
GO
ALTER TABLE [dbo].[_PartyRegionRestrictions] ADD  CONSTRAINT [DF__PartyRegionRestrictions_MaxEuPartyMembers]  DEFAULT ((8)) FOR [MaxEuPartyMembers]
GO
ALTER TABLE [dbo].[_PartyRegionRestrictions] ADD  CONSTRAINT [DF__PartyRegionRestrictions_MinLevel]  DEFAULT ((0)) FOR [MinLevel]
GO
ALTER TABLE [dbo].[_PartyRegionRestrictions] ADD  CONSTRAINT [DF__PartyRegionRestrictions_MaxLevel]  DEFAULT ((150)) FOR [MaxLevel]
GO
ALTER TABLE [dbo].[_SkillChainCooldowns] ADD  CONSTRAINT [DF__SkillChainCooldown_InitRefSkillID]  DEFAULT ((0)) FOR [InitRefSkillID]
GO
ALTER TABLE [dbo].[_SkillChainCooldowns] ADD  CONSTRAINT [DF__SkillChainCooldown_BlockRefSkillID]  DEFAULT ((0)) FOR [BlockRefSkillID]
GO
ALTER TABLE [dbo].[_SkillChainCooldowns] ADD  CONSTRAINT [DF__SkillChainCooldown_BlockRefItemID]  DEFAULT ((0)) FOR [BlockRefItemID]
GO
ALTER TABLE [dbo].[_SkillChainCooldowns] ADD  CONSTRAINT [DF__SkillChainCooldown_BlockRefItemTypeID]  DEFAULT ((0)) FOR [BlockRefItemTypeID]
GO
ALTER TABLE [dbo].[_SkillChainCooldowns] ADD  CONSTRAINT [DF__SkillChainCooldown_Milliseconds]  DEFAULT ((0)) FOR [SkillCooldownMs]
GO
ALTER TABLE [dbo].[_SkillChainCooldowns] ADD  CONSTRAINT [DF__SkillChainCooldowns_ItemCooldownMs]  DEFAULT ((0)) FOR [ItemCooldownMs]
GO
ALTER TABLE [dbo].[_TopMsgPin] ADD  CONSTRAINT [DF__TopMsgPin_IngameNotified]  DEFAULT ((0)) FOR [IngameNotified]
GO
/****** Object:  StoredProcedure [dbo].[_AccountLockDelete]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_AccountLockDelete]
	-- Add the parameters for the stored procedure here
	@AccountJID INT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	DELETE FROM _AccountLockCode WHERE JID = @AccountJID
END
GO
/****** Object:  StoredProcedure [dbo].[_AccountLockGetLastHwid]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_AccountLockGetLastHwid]
	-- Add the parameters for the stored procedure here
	@AccountJID INT,
	@LastHwid VARCHAR(128) OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	SET @LastHwid = (SELECT LastHwid FROM _AccountLockCode WHERE JID = @AccountJID)
	SET @LastHwid = ISNULL(@LastHwid, '')
END
GO
/****** Object:  StoredProcedure [dbo].[_AccountLockSetIsLocked]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_AccountLockSetIsLocked]
	-- Add the parameters for the stored procedure here
	@AccountJID INT,
	@IsLocked BIT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	UPDATE _AccountLockCode SET IsLocked = @IsLocked WHERE JID = @AccountJID
END
GO
/****** Object:  StoredProcedure [dbo].[_AccountLockSetPass]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_AccountLockSetPass]
	-- Add the parameters for the stored procedure here
	@AccountJID INT,
	@Password VARCHAR(32)
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	IF NOT EXISTS(SELECT * FROM _AccountLockCode WHERE JID = @AccountJID)
	BEGIN
		INSERT INTO _AccountLockCode(JID, Password) VALUES(@AccountJID, @Password) 
	END
	ELSE
	BEGIN
		UPDATE _AccountLockCode SET Password = @Password WHERE JID = @AccountJID
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_AccountLockUpdateLastHwid]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_AccountLockUpdateLastHwid]
	-- Add the parameters for the stored procedure here
	@AccountJID INT,
	@Hwid VARCHAR(128),
	@Trusted BIT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	UPDATE _AccountLockCode SET LastHwid = @Hwid, TrustLastHwid = @Trusted WHERE JID = @AccountJID
END
GO
/****** Object:  StoredProcedure [dbo].[_AccountLockVerify]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_AccountLockVerify]
	-- Add the parameters for the stored procedure here
	@AccountJID INT,
	@Password VARCHAR(32),
	@IsSet BIT OUTPUT,
	@IsValid BIT OUTPUT,
	@TrustLastHwid BIT OUTPUT,
	@IsLocked BIT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	IF NOT EXISTS(SELECT * FROM _AccountLockCode WHERE JID = @AccountJID)
	BEGIN
		SET @IsSet = 0
		SET @IsValid = 0
		SET @TrustLastHwid = 0
		SET @IsLocked = 1
		RETURN
	END

	IF (SELECT [Password] FROM _AccountLockCode WHERE JID = @AccountJID) = @Password
	BEGIN
		SET @IsSet = 1
		SET @IsValid = 1
		SET @TrustLastHwid = (SELECT TrustLastHwid FROM _AccountLockCode WHERE JID = @AccountJID)
		--SET @IsLocked = (SELECT IsLocked FROM _AccountLockCode WHERE JID = @AccountJID)
		--SET @IsLocked = ISNULL(@IsLocked, 0)
		SET @IsLocked = 1
		RETURN
	END

	SET @IsSet = 1
	SET @IsValid = 0
	SET @TrustLastHwid = (SELECT TrustLastHwid FROM _AccountLockCode WHERE JID = @AccountJID)
	SET @TrustLastHwid = ISNULL(@TrustLastHwid, 0)
	--SET @IsLocked = (SELECT IsLocked FROM _AccountLockCode WHERE JID = @AccountJID)
	--SET @IsLocked = ISNULL(@IsLocked, 0)
	SET @IsLocked = 1
END
GO
/****** Object:  StoredProcedure [dbo].[_AutoSysMsgAdd]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================

-- Type, 0 = Game master notice, 1 = Warning, 2 = Quest
CREATE PROCEDURE [dbo].[_AutoSysMsgAdd]
	-- Add the parameters for the stored procedure here
	@Text NVARCHAR(128),
	@Color BIGINT,
	@FontSize INT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	INSERT INTO _AutoSysMsg(Text, Color, FontSize) VALUES(@Text, @Color, @FontSize)
END
GO
/****** Object:  StoredProcedure [dbo].[_AutoSysMsgDeleteRecords]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_AutoSysMsgDeleteRecords]
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	TRUNCATE TABLE _AutoSysMsg
END
GO
/****** Object:  StoredProcedure [dbo].[_AutoTopMsgAdd]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================

-- Type, 0 = Game master notice, 1 = Warning, 2 = Quest
CREATE PROCEDURE [dbo].[_AutoTopMsgAdd]
	-- Add the parameters for the stored procedure here
	@Text NVARCHAR(128),
	@Type TINYINT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	INSERT INTO _AutoTopMsg(Text, Type) VALUES(@Text, @Type)
END
GO
/****** Object:  StoredProcedure [dbo].[_AutoTopMsgByCharIdAdd]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_AutoTopMsgByCharIdAdd]
	-- Add the parameters for the stored procedure here
	@Text NVARCHAR(128),
	@Type TINYINT,
	@CharID INT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	INSERT INTO dbo._AutoTopMsgByCharID(Text, Type, CharID) VALUES(@Text, @Type, @CharID)
END
GO
/****** Object:  StoredProcedure [dbo].[_AutoTopMsgByCharIdDeleteRecords]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_AutoTopMsgByCharIdDeleteRecords]
	-- Add the parameters for the stored procedure here
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	TRUNCATE TABLE dbo._AutoTopMsgByCharID
END
GO
/****** Object:  StoredProcedure [dbo].[_AutoTopMsgDeleteRecords]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_AutoTopMsgDeleteRecords]
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	TRUNCATE TABLE _AutoTopMsg
END
GO
/****** Object:  StoredProcedure [dbo].[_CertifyForDevMode]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_CertifyForDevMode]
	-- Add the parameters for the stored procedure here
	@Username VARCHAR(32),
	@Allowed BIT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	SET @Allowed = 0
	IF EXISTS(SELECT * FROM _DevModeAccounts WHERE Username = @Username)
	BEGIN
		SET @Allowed = 1
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_CertifyUser]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_CertifyUser]
	-- Add the parameters for the stored procedure here
	@Username VARCHAR(32),
	@Password VARCHAR(32), --md5
	@IsValid BIT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	SET @IsValid = 0

	DECLARE @JID INT
	SET @JID = (SELECT TOP 1 JID FROM [SRO_VT_ACCOUNT].[dbo].[TB_User] WHERE 
		StrUserID = @Username AND password = @Password)

	IF @JID > 0
	BEGIN
		SET @IsValid = 1
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_CharNameColorSet]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_CharNameColorSet]
	-- Add the parameters for the stored procedure here
	@CharName16 VARCHAR(16),
	@ColorR TINYINT,
	@ColorG TINYINT,
	@ColorB TINYINT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	IF NOT EXISTS(SELECT * FROM _CharNameColors WHERE CharName = @CharName16)
	BEGIN
		INSERT INTO _CharNameColors(CharName, ColorR, ColorG, ColorB, IsUpdated)
			VALUES(@CharName16, @ColorR, @ColorG, @ColorB, 0)
	END
	ELSE
	BEGIN
		UPDATE _CharNameColors SET ColorR = @ColorR, ColorG = @ColorG, ColorB = @ColorB, IsUpdated = 0
			WHERE CharName = @CharName16
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_ChatBlockByCharIDGetInfo]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_ChatBlockByCharIDGetInfo]
	-- Add the parameters for the stored procedure here
	@CharID	INT,
	@BlockNormal BIT OUTPUT,
	@BlockGlobal BIT OUTPUT,
	@EndTime DATETIME OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	SET @BlockNormal = 0
	SET @BlockGlobal = 0
	SET @EndTime = GETDATE()
    -- Insert statements for procedure here
	SELECT @BlockNormal = BlockNormal, @BlockGlobal = BlockGlobal, @EndTime = EndTime 
		FROM _ChatBlockByCharID WHERE CharID = @CharID AND EndTime > GETDATE()
END
GO
/****** Object:  StoredProcedure [dbo].[_ChatBlockByCharIDUpdate]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_ChatBlockByCharIDUpdate]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@BlockNormal BIT,
	@BlockGlobal BIT,
	@EndTime DATETIME
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	IF NOT EXISTS(SELECT * FROM _ChatBlockByCharID WHERE CharID = @CharID)
	BEGIN
		INSERT INTO _ChatBlockByCharID(CharID, BlockNormal, BlockGlobal, EndTime)
			VALUES(@CharID, @BlockNormal, @BlockGlobal, @EndTime)
	END
	ELSE
	BEGIN
		UPDATE _ChatBlockByCharID SET BlockNormal = @BlockNormal, BlockGlobal = @BlockGlobal, EndTime = @EndTime
			WHERE CharID = @CharID
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_ChatBlockByHwidGetInfo]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_ChatBlockByHwidGetInfo]
	-- Add the parameters for the stored procedure here
	@Hwid VARCHAR(128),
	@BlockNormal BIT OUTPUT,
	@BlockGlobal BIT OUTPUT,
	@EndTime DATETIME OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	SET @BlockNormal = 0
	SET @BlockGlobal = 0
	SET @EndTime = GETDATE()

	SELECT @BlockNormal = BlockNormal, @BlockGlobal = BlockGlobal, @EndTime = EndTime 
		FROM _ChatBlockByHwid WHERE Hwid = @Hwid AND EndTime > GETDATE()
END
GO
/****** Object:  StoredProcedure [dbo].[_ChatBlockByHwidUpdate]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_ChatBlockByHwidUpdate]
	-- Add the parameters for the stored procedure here
	@Hwid VARCHAR(128),
	@BlockNormal BIT,
	@BlockGlobal BIT,
	@EndTime DATETIME
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

  -- Insert statements for procedure here
	IF NOT EXISTS(SELECT * FROM _ChatBlockByHwid WHERE Hwid = @Hwid)
	BEGIN
		INSERT INTO _ChatBlockByHwid(Hwid, BlockNormal, BlockGlobal, EndTime)
			VALUES(@Hwid, @BlockNormal, @BlockGlobal, @EndTime)
	END
	ELSE
	BEGIN
		UPDATE _ChatBlockByHwid SET BlockNormal = @BlockNormal, BlockGlobal = @BlockGlobal, EndTime = @EndTime
			WHERE Hwid = @Hwid
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_ChatCmdBanmExecute]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_ChatCmdBanmExecute]
	-- Add the parameters for the stored procedure here
	@ExecutorCharID INT,
	@TargetCharID INT,
	@TargetHwid VARCHAR(128),
	@DurationMinutes INT,
	@ConsumedItemCodeName128 VARCHAR(128)

AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here

	DECLARE @CurTime DATETIME = GETDATE()

	DECLARE @EndTimeForCharIdBlock DATETIME
	DECLARE @EndTimeForHwidBlock DATETIME


	DECLARE @OldCharBlockByCharIDEndTime DATETIME
	SELECT @OldCharBlockByCharIDEndTime = EndTime FROM dbo._ChatBlockByCharID WHERE CharID = @TargetCharID

	DECLARE @OldCharBlockByHwidEndTime DATETIME
	SELECT @OldCharBlockByHwidEndTime = EndTime FROM dbo._ChatBlockByHwid WHERE Hwid = @TargetHwid


	IF @OldCharBlockByCharIDEndTime > @CurTime
	BEGIN
		--Increase old block time
		SET @EndTimeForCharIdBlock = DATEADD(minute, @DurationMinutes, @OldCharBlockByCharIDEndTime)
	END
	ELSE 
	BEGIN
		--No old record or outdated, update with new time..
		SET @EndTimeForCharIdBlock = DATEADD(minute, @DurationMinutes, @CurTime)
	END

	-- ------------------------------------------------------------------------------------------------------

	IF @EndTimeForHwidBlock > @CurTime
	BEGIN
		--Increase old block time
		SET @EndTimeForHwidBlock = DATEADD(minute, @DurationMinutes, @OldCharBlockByHwidEndTime)
	END
	ELSE 
	BEGIN
		--No old record or outdated, update with new time..
		SET @EndTimeForHwidBlock = DATEADD(minute, @DurationMinutes, @CurTime)
	END


	--Update target char blcok info
	EXEC dbo._ChatBlockByCharIDUpdate @TargetCharID, 1, 1, @EndTimeForCharIdBlock
	EXEC dbo._ChatBlockByHwidUpdate @TargetHwid, 1, 1, @EndTimeForHwidBlock
	

	--Take the item required from executor char
	INSERT INTO SR_ADDON_DB.dbo._InstantItemDeleteDelivery(CharID, CodeName128, Count)
		VALUES(@ExecutorCharID, @ConsumedItemCodeName128, 1)

	--Refresh char chat of which we just blocked
	INSERT INTO SR_ADDON_DB.dbo._InstantCharReloadDelivery(CharID) 
		VALUES(@TargetCharID)
END
GO
/****** Object:  StoredProcedure [dbo].[_ChatLinkGetPetInfoFirst]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_ChatLinkGetPetInfoFirst]
	@ID INT,

	@State INT OUTPUT,
	@RefCharID INT OUTPUT,
	@RentTime INT OUTPUT,
	@PetName VARCHAR(32) OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	SELECT TOP 1 
	@State = State,
	@RefCharID = RefCharID, 
	@RentTime = CONVERT(int, DATEDIFF(SECOND, GETDATE(), RentEndTime)),
	@PetName = CharName
	FROM SRO_VT_SHARD.dbo._CharCOS WHERE ID=@ID
END
GO
/****** Object:  StoredProcedure [dbo].[_DebugAddLastMsgDump]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_DebugAddLastMsgDump]
	-- Add the parameters for the stored procedure here
	-- Msg ids stored as int coz unsigned short..
	@CharID			INT,
	@ClientMsgID	INT,
	@ClientMsgDump  VARCHAR(MAX),
	@RemoteMsgID	INT,
	@RemoteMsgDump	VARCHAR(MAX)
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	INSERT INTO dbo._LastMsgDump(CharID, Time, ClientMsgID, ClientMsgDump, RemoteMsgID, RemoteMsgDump)
		VALUES(@CharID, GETDATE(), @ClientMsgID, @ClientMsgDump, @RemoteMsgID, @RemoteMsgDump)
END
GO
/****** Object:  StoredProcedure [dbo].[_EventWorldGetApplicationCount]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_EventWorldGetApplicationCount]
	-- Add the parameters for the stored procedure here
	@Hwid VARCHAR(128),
	@EventType TINYINT,
	@AppliedCount INT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	IF NOT EXISTS(SELECT * FROM _EventWorldApplications WHERE Hwid = @Hwid AND EventType = @EventType)
	BEGIN
		SET @AppliedCount = 0
		RETURN
	END
	ELSe
	BEGIN
		SET @AppliedCount = (SELECT AppliedCount FROM _EventWorldApplications WHERE Hwid = @Hwid AND EventType = @EventType)
		RETURN
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_EventWorldGetJoinState]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_EventWorldGetJoinState]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@EventType TINYINT,
	@IsApplied BIT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	IF NOT EXISTS(SELECT * FROM _EventWorldJoinStates WHERE CharID = @CharID AND EventType = @EventType)
	BEGIN
		SET @IsApplied = 0
	END
	ELSE
	BEGIN
		SET @IsApplied = (SELECT IsApplied FROM _EventWorldJoinStates WHERE CharID = @CharID AND EventType = @EventType)
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_EventWorldRegisterApplication]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_EventWorldRegisterApplication]
	@Hwid		VARCHAR(128),
	@EventType	TINYINT
	-- Add the parameters for the stored procedure here
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	IF NOT EXISTS(SELECT ID FROM _EventWorldApplications WHERE Hwid = @Hwid AND EventType = @EventType)
	BEGIN
		INSERT INTO _EventWorldApplications(Hwid, EventType, AppliedCount) 
			VALUES(@Hwid, @EventType, 1)
	END
	ELSE
	BEGIN
		UPDATE _EventWorldApplications SET AppliedCount += 1 WHERE Hwid = @Hwid AND EventType = @EventType
	END	
END
GO
/****** Object:  StoredProcedure [dbo].[_EventWorldResetApplications]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_EventWorldResetApplications]
	-- Add the parameters for the stored procedure here
	@EventType TINYINT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	--DELETE FROM _EventWorldApplications WHERE EventType = @EventType
	UPDATE _EventWorldApplications SET AppliedCount = 0 WHERE EventType = @EventType
END
GO
/****** Object:  StoredProcedure [dbo].[_EventWorldResetJoinStates]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_EventWorldResetJoinStates]
	-- Add the parameters for the stored procedure here
	@EventType TINYINT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	--DELETE FROM _EventWorldJoinStates WHERE EventType = @EventType
	UPDATE _EventWorldJoinStates SET IsApplied = 0 WHERE EventType = @EventType
END
GO
/****** Object:  StoredProcedure [dbo].[_EventWorldSetJoinState]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_EventWorldSetJoinState]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@EventType TINYINT,
	@IsApplied BIT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	IF NOT EXISTS(SELECT * FROM _EventWorldJoinStates WHERE CharID = @CharID AND EventType = @EventType)
	BEGIN
		INSERT INTO _EventWorldJoinStates (CharID, EventType, IsApplied) 
			VALUES(@CharID, @EventType, @IsApplied)
	END
	ELSE
	BEGIN
		UPDATE _EventWorldJoinStates SET IsApplied = @IsApplied WHERE CharID = @CharID AND EventType = @EventType
	END	
END
GO
/****** Object:  StoredProcedure [dbo].[_EventWorldUnregisterApplication]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_EventWorldUnregisterApplication]
	-- Add the parameters for the stored procedure here
	@Hwid VARCHAR(128),
	@EventType TINYINT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	IF (SELECT AppliedCount FROM _EventWorldApplications WHERE Hwid = @Hwid AND EventType = @EventType) >= 1
	BEGIN
		UPDATE _EventWorldApplications SET AppliedCount -= 1 WHERE Hwid = @Hwid AND EventType = @EventType
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_EvLuckyPartyGiveReward]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_EvLuckyPartyGiveReward]
	-- Add the parameters for the stored procedure here
	@CharID INT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	-- Do stuff here
END
GO
/****** Object:  StoredProcedure [dbo].[_FindItemInInventory]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO

CREATE PROCEDURE [dbo].[_FindItemInInventory]
@CharID    INT,
@CodeName128 VARCHAR(128),
@HasItem BIT OUTPUT,
@Count INT OUTPUT
AS
BEGIN
	SET NOCOUNT ON;

	SET @Count = 0

    SELECT DISTINCT ROC.CodeName128 
    FROM SRO_VT_SHARD.dbo._Inventory I
    JOIN SRO_VT_SHARD.dbo._Items IT ON IT.ID64 = I.ItemID
    JOIN SRO_VT_SHARD.dbo._RefObjCommon ROC ON ROC.ID = IT.RefItemID
    WHERE I.CharID = @CharID and CodeName128 = @CodeName128



    IF (@@ROWCOUNT > 0)
        SET @HasItem = 1
    ELSE 
        SET @HasItem = 0
END
GO
/****** Object:  StoredProcedure [dbo].[_GetBasicItemInfo]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_GetBasicItemInfo]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@SlotIndex TINYINT,
	@IsAvatar BIT,

	@ID64 BIGINT OUTPUT,
	@RefItemID INT OUTPUT,
	@OptLevel TINYINT OUTPUT,
	@Variance BIGINT OUTPUT,
	@Data INT OUTPUT,
	@MagParamNum TINYINT OUTPUT,
	@MagParam1 BIGINT OUTPUT,
	@MagParam2 BIGINT OUTPUT,
	@MagParam3 BIGINT OUTPUT,
	@MagParam4 BIGINT OUTPUT,
	@MagParam5 BIGINT OUTPUT,
	@MagParam6 BIGINT OUTPUT,
	@MagParam7 BIGINT OUTPUT,
	@MagParam8 BIGINT OUTPUT,
	@MagParam9 BIGINT OUTPUT,
	@MagParam10 BIGINT OUTPUT,
	@MagParam11 BIGINT OUTPUT,
	@MagParam12 BIGINT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	
	DECLARE @InvItemID BIGINT = 0
	IF @IsAvatar = 0
	BEGIN
		SET @InvItemID = (SELECT ItemID FROM SRO_VT_SHARD.dbo._Inventory WHERE CharID = @CharID AND Slot = @SlotIndex)
	END
	ELSE

	BEGIN
		SET @InvItemID = (SELECT ItemID FROM SRO_VT_SHARD.dbo._InventoryForAvatar WHERE CharID = @CharID AND Slot = @SlotIndex)
	END


	--could happen in db but msg wouldnt be sent coz null item
	--SET @InvItemID = 0

	SELECT 

	@ID64 =			ISNULL(ID64, 0),
	@RefItemID =	ISNULL(RefItemID, 0),
	@OptLevel =		ISNULL(OptLevel, 0),
	@Variance =		ISNULL(Variance, 0),
	@Data =			ISNULL([Data], 0),
	@MagParamNum =	ISNULL(MagParamNum, 0),
	@MagParam1 =	ISNULL(MagParam1, 0),
	@MagParam2 =	ISNULL(MagParam2, 0),
	@MagParam3 =	ISNULL(MagParam3, 0),
	@MagParam4 =	ISNULL(MagParam4, 0),
	@MagParam5 =	ISNULL(MagParam5, 0),
	@MagParam6 =	ISNULL(MagParam6, 0),
	@MagParam7 =	ISNULL(MagParam7, 0),
	@MagParam8 =	ISNULL(MagParam8, 0),
	@MagParam9 =	ISNULL(MagParam9, 0),
	@MagParam10 =	ISNULL(MagParam10, 0),
	@MagParam11 =	ISNULL(MagParam11, 0),
 	@MagParam12 =	ISNULL(MagParam12, 0)

		FROM SRO_VT_SHARD.dbo._Items WHERE ID64 = @InvItemID

END
GO
/****** Object:  StoredProcedure [dbo].[_GetCharDataRecord]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_GetCharDataRecord]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@IsGameMaster BIT OUTPUT,
	@IsGuildMaster BIT OUTPUT,
	@IsOnJob BIT OUTPUT,
	@IsHavingJobPetAndGoods BIT OUTPUT,
	@GuildMemberCount INT OUTPUT,
	@UnionMemberCount INT OUTPUT,
	@LoggedInCharCount INT OUTPUT,
	@LoggedInCharCountOnJob INT OUTPUT,
	@CurRegionID SMALLINT OUTPUT,
	@CurLevel TINYINT OUTPUT,
	@RefObjID INT OUTPUT,
	@NickName VARCHAR(32) OUTPUT,
	@AccountJID INT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	-- =============================================
	-- TODO: Check if the player is a game master.


	-- =============================================
	-- Set variables to defaults, just to be sure.
	SET @IsGameMaster = 0
	SET @IsGuildMaster = 0
	SET @IsOnJob = 0
	SET @IsHavingJobPetAndGoods = 0
	SET @GuildMemberCount = 0
	SET @UnionMemberCount = 0
	SET @LoggedInCharCount = 0
	SET @LoggedInCharCountOnJob = 0
	SET @CurLevel = 0
	SET @RefObjID = 0
	SET @NickName = ''
	SET @AccountJID = 0

	-- =============================================
	-- Check if the player is guild master.
	DECLARE @GuildPermission INT = (SELECT TOP 1 Permission FROM [SRO_VT_SHARD].[dbo].[_GuildMember] WHERE CharID = @CharID)

	IF (@GuildPermission = -1) 
	BEGIN 
		SET @IsGuildMaster = 1 
	END

	-- =============================================
	-- Check if the player is wearing a job suit.
	DECLARE @SlotItemID BIGINT = (SELECT TOP 1 ItemID FROM [SRO_VT_SHARD].[dbo].[_Inventory] WHERE CharID = @CharID AND Slot = 8)
	DECLARE @RefItemID INT = (SELECT TOP 1 RefItemID FROM [SRO_VT_SHARD].[dbo].[_Items] WHERE ID64 = @SlotItemID AND ID64 > 0)
	IF (@SlotItemID > 0 AND @RefItemID NOT IN (SELECT ID FROM [SRO_VT_SHARD].[dbo].[_RefObjCommon] WHERE CodeName128 LIKE '%PVP%'))
	BEGIN
		SET @IsOnJob = 1
	END

	-- =============================================
	-- Check if the player has a job pet equiped and it has goods in its inventory.
	IF (@IsOnJob = 1)
	BEGIN
		DECLARE @ItemID BIGINT

		SELECT TOP 1 @ItemID = ItemID FROM [SRO_VT_SHARD].[dbo].[_InvCOS] WHERE COSID = (
		           SELECT TOP 1 ID FROM [SRO_VT_SHARD].[dbo].[_CharCOS] WHERE OwnerCharID = @CharID) AND ItemID > 0

		IF (@ItemID > 0)
		BEGIN
			SET @IsHavingJobPetAndGoods = 1
		END
	END

	-- =============================================
	-- Get the player guild member count.
	SET @GuildMemberCount = (SELECT Count(Guild.CharID) From [SRO_VT_SHARD].[dbo].[_GuildMember] Guild INNER JOIN [SRO_VT_SHARD].[dbo].[_Char] Player
		ON Guild.GuildID = Player.GuildID Where Player.CharID = @CharID)

	-- =============================================
	-- Get the player guild member count.
	BEGIN
		Declare @UnionID Int = 0, @Ally1 int = 0, @Ally2 int = 0, @Ally3 int = 0, @Ally4 int = 0, @Ally5 int = 0,
		@Ally6 int = 0, @Ally7 int = 0, @Ally8 int = 0
		Set @UnionID = (Select G.Alliance From [SRO_VT_SHARD].[dbo].[_Guild] G Inner Join [SRO_VT_SHARD].[dbo].[_Char] C
		ON G.ID = C.GuildID Where C.CharID = @CharID)
		IF @UnionID > 0
		Begin
		Set @UnionMemberCount = 0
		Select @Ally1 = Ally1, @Ally2 = Ally2, @Ally3 = Ally3, @Ally4 = Ally4,  @Ally5 = Ally5, @Ally6 = Ally6, @Ally7 = Ally7, @Ally8 = Ally8
		From [SRO_VT_SHARD].[dbo].[_AlliedClans] Where ID = @UnionID
		IF(@Ally1 > 0)
		  Set @UnionMemberCount += 1;
		IF(@Ally2 > 0)
		  Set @UnionMemberCount += 1;
		IF(@Ally3 > 0)
		  Set @UnionMemberCount += 1;
		IF(@Ally4 > 0)
		  Set @UnionMemberCount += 1;
		IF(@Ally5 > 0)
		  Set @UnionMemberCount += 1;
		IF(@Ally6 > 0)
		  Set @UnionMemberCount += 1;
		IF(@Ally7 > 0)
		  Set @UnionMemberCount += 1;
		IF(@Ally8 > 0)
		  Set @UnionMemberCount += 1;
		End
			END

	
	-- =============================================
	-- Get the player guild member count.

	SET @CurRegionID = (SELECT TOP 1 LatestRegion FROM [SRO_VT_SHARD].[dbo].[_Char] WHERE CharID = @CharID)

	-- Get the player level.
	SET @CurLevel = (SELECT TOP 1 CurLevel FROM [SRO_VT_SHARD].[dbo].[_Char] WHERE CharID = @CharID)

	-- =============================================
	-- TODO: HWID system.
	SET @LoggedInCharCount = 0
	SET @LoggedInCharCountOnJob = 0

	-- Get the ref object id.
	SET @RefObjID = (SELECT RefObjID FROM SRO_VT_SHARD.dbo._Char WHERE CharID=@CharID)

	SET @NickName = IsNull((SELECT TOP 1 NickName16 FROM [SRO_VT_SHARD].[dbo]._Char WHERE CharID = @CharID), '')

	SET @AccountJID = (SELECT UserJID FROM SRO_VT_SHARD.dbo._User WHERE CharID = @CharID)
END
GO
/****** Object:  StoredProcedure [dbo].[_GetCharDBID]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_GetCharDBID]
	-- Add the parameters for the stored procedure here
	@CharName VARCHAR(32),
	@CharID INT OUTPUT 
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	SET @CharID = (SELECT TOP 1 CharID FROM [SRO_VT_SHARD].[dbo]._Char WHERE CharName16 = @CharName)
END
GO
/****** Object:  StoredProcedure [dbo].[_GetCharInvEmptySlotCount]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_GetCharInvEmptySlotCount]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@SlotCount INT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	DECLARE @TotalSlots INT = CAST((SELECT InventorySize FROM SRO_VT_SHARD.dbo._Char WHERE CharID = @CharID) AS INT)
	SET @SlotCount = (SELECT count(*) FROM SRO_VT_SHARD.dbo._Inventory WHERE CharID = @CharID and ItemID = 0 and Slot < @TotalSlots and Slot > 12)
END
GO
/****** Object:  StoredProcedure [dbo].[_GetCharMiscInfo]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_GetCharMiscInfo]
@CharID INT,
@HasPremium BIT OUTPUT,
@TelRegion SMALLINT OUTPUT,
@DiedRegion SMALLINT OUTPUT

AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	-- Defaults, for explicitness.
	SET @HasPremium = 0
	SET @TelRegion = 0
	SET @DiedRegion = 0

	IF EXISTS (SELECT * FROM SRO_VT_SHARD.dbo._TimedJob WHERE CharID = @CharID AND Category = 0 AND JobID = 5412)
	BEGIN
		SET @HasPremium =1
	END

	SELECT @TelRegion = TelRegion, @DiedRegion = DiedRegion FROM SRO_VT_SHARD.dbo._Char WHERE CharID=@CharID
END
GO
/****** Object:  StoredProcedure [dbo].[_GetCharNameByCharID]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_GetCharNameByCharID]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@CharName VARCHAR(32) OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	SET @CharName = (SELECT TOP 1 CharName16 FROM [SRO_VT_SHARD].[dbo].[_Char] WHERE CharID = @CharID)
END
GO
/****** Object:  StoredProcedure [dbo].[_GetCurrentCharTitle]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_GetCurrentCharTitle]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@HasTitle BIT OUTPUT,
	@Text VARCHAR(64) OUTPUT,
	@ColorR TINYINT OUTPUT,
	@ColorG TINYINT OUTPUT,
	@ColorB TINYINT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	DECLARE @CharName VARCHAR(32)

	EXEC _GetCharNameByCharID @CharID, @CharName OUTPUT

	SELECT @Text = TitleText, @ColorR = ColorR, @ColorG = ColorG, @ColorB = ColorB 
		FROM PHOENIX_FILTER_DB.dbo._CharCurTitle WHERE CharName = @CharName
	
	IF @Text IS NULL
	BEGIN
		SET @HasTitle = 0
	END
	ELSE
	BEGIN
		SET @HasTitle = 1
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_GetCustomAcademyRankInfo]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_GetCustomAcademyRankInfo]
	-- Add the parameters for the stored procedure here
	@CharName VARCHAR(64),
	@NickName VARCHAR(64) OUTPUT,
	@Points INT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	SELECT TOP (1) 
	@NickName = IsNull(C.NickName16, '<None>'), @Points = TC.EvaluationPoint FROM SRO_VT_SHARD.dbo._Char C 
	JOIN SRO_VT_SHARD.dbo._TrainingCampMember TCM ON C.CharID = TCM.CharID 
	JOIN SRO_VT_SHARD.dbo._TrainingCamp TC ON TCM.CampID = TC.ID 
	WHERE C.CharName16 = @CharName AND MemberClass = 0

END
GO
/****** Object:  StoredProcedure [dbo].[_GetDailyEventJoinCount]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_GetDailyEventJoinCount]
	-- Add the parameters for the stored procedure here
	@Hwid VARCHAR(128),

	/*
    public enum CustomIngameEventType : byte
    {
        AlchemyDungeon,
        LuckyParty,
        SurvivalDesert,
        DownhangCave,
        SurvivalPalace,
        SurvivalArenaScore
    }
	*/
	@EventType INT,

	@ChJoinCount INT OUTPUT,
	@EuJoinCount INT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	SET @ChJoinCount = 0
	SET @EuJoinCount = 0

	IF EXISTS(SELECT * FROM dbo._DailyEventJoinCount WHERE Hwid = @Hwid AND EventType = @EventType)
	BEGIN
		SELECT @ChJoinCount = ChJoinCount, @EuJoinCount = EuJoinCount
			FROM dbo._DailyEventJoinCount WHERE Hwid = @Hwid AND EventType = @EventType
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_GetItemInfo]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_GetItemInfo]
	-- Add the parameters for the stored procedure here
    @CharID INT,
    @SlotIndex TINYINT,
	@RefItemID INT OUTPUT,
    @PlusValue TINYINT OUTPUT,
    @CodeName VARCHAR(128) OUTPUT,
	@IsJobSuit BIT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;


	-- =============================================
	-- Set variables to defaults, just to be sure.
	SET @PlusValue = 0
	SET @RefItemID = 0
	SET @CodeName = ''
	SET @IsJobSuit = 0
	-- =============================================
	-- Get item info

	SELECT TOP 1 @PlusValue = I.OptLevel,@RefItemID = I.RefItemID FROM [SRO_VT_SHARD].[dbo].[_Items] I INNER JOIN [SRO_VT_SHARD].[dbo].[_Inventory] V
	ON I.ID64 = V.ItemID INNER JOIN [SRO_VT_SHARD].[dbo].[_Char] C ON V.CharID = C.CharID WHERE V.Slot = @SlotIndex 
	AND V.CharID = @CharID

	SELECT TOP 1 @CodeName = CodeName128 FROM [SRO_VT_SHARD].[dbo].[_RefObjCommon] WHERE ID = @RefItemID

	DECLARE @SlotItemID BIGINT = (SELECT TOP 1 ItemID FROM [SRO_VT_SHARD].[dbo].[_Inventory] WHERE CharID = @CharID AND Slot = @SlotIndex)
	DECLARE @RefItemID2 INT = (SELECT TOP 1 RefItemID FROM [SRO_VT_SHARD].[dbo].[_Items] WHERE ID64 = @SlotItemID AND ID64 > 0)
	IF (@SlotItemID > 0 AND @RefItemID2 IN 
	(SELECT ID FROM [SRO_VT_SHARD].[dbo].[_RefObjCommon] 
	WHERE
	CodeName128 
	LIKE 
	'ITEM_%_%_TRADE_TRADER%'					AND Service=1	OR
	CodeName128 LIKE 'ITEM_%_%_TRADE_HUNTER%'	AND Service=1 OR 
	CodeName128 LIKE 'ITEM_%_%_TRADE_THIEF%'	AND Service = 1
	
	))
	BEGIN
		SET @IsJobSuit = 1
	END

	SET @PlusValue = ISNULL(@PlusValue, 0)
	SET @RefItemID = ISNULL(@RefItemID, 0)
	SET @CodeName = ISNULL(@CodeName, '');
	SET @IsJobSuit = ISNULL(@IsJobSuit, 0)
	/*
	DECLARE @ItemID INT = 0
	SELECT TOP 1 @ItemID = ItemID FROM [SRO_VT_SHARD].[dbo].[_Inventory] WHERE CharID = @CharID AND Slot = @SlotIndex
    AND ItemID NOT IN (SELECT ItemID FROM [SRO_VT_SHARD].[dbo].[_Items] WHERE RefItemID NOT IN (SELECT ID FROM [SRO_VT_SHARD].[dbo].[_RefObjCommon] WHERE CodeName128 LIKE '%PVP%') AND ID64 > 0)
	
	IF (@ItemID > 0)
	BEGIN
		SET @IsJobSuit = 1
	END
	ELSE
	BEGIN
		SET @IsJobSuit = 0
	END
	*/
END
GO
/****** Object:  StoredProcedure [dbo].[_GetPetRentInfo]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_GetPetRentInfo]
	-- Add the parameters for the stored procedure here
	@PetID INT,

	@State INT OUTPUT,
	@RefCharID INT OUTPUT,
	@RentEndTime INT OUTPUT,
	@PetName VARCHAR(32) OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	SELECT 
		@State = State,
		@RefCharID = RefCharID,
		@RentEndTime = DATEDIFF(SECOND,GETDATE(), RentEndTime),
		@PetName = IsNull(CharName, '')

		FROM SRO_VT_SHARD.dbo._CharCOS WHERE ID = @PetID

END
GO
/****** Object:  StoredProcedure [dbo].[_HwidAddBlock]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_HwidAddBlock]
	-- Add the parameters for the stored procedure here
	@Hwid VARCHAR(128),
	@BlockEndTime DATETIME
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	IF NOT EXISTS(SELECT * FROM _HwidBlock WHERE Hwid = @Hwid)
	BEGIN
		INSERT INTO _HwidBlock(Hwid, BlockEndTime)
			VALUES(@Hwid, @BlockEndTime)
	END
	ELSE
	BEGIN
		UPDATE _HwidBlock SET BlockEndTime = @BlockEndTime WHERE Hwid = @HWID
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_HwidAddLog]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_HwidAddLog]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@Hwid	VARCHAR(128),
	@IP		VARCHAR(32)
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	INSERT INTO _HwidLog (CharID, Hwid, IP, Time)
		VALUES(@CharID, @Hwid, @IP, GETDATE())
END
GO
/****** Object:  StoredProcedure [dbo].[_HwidGetBlock]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_HwidGetBlock]
	-- Add the parameters for the stored procedure here
	@Hwid VARCHAR(128),
	@IsBlocked BIT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	SET @IsBlocked = 0

    -- Insert statements for procedure here
	IF (SELECT BlockEndTime FROM _HwidBlock WHERE Hwid = @Hwid) > GETDATE()
	BEGIN
		SET @IsBlocked = 1
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_HwidGetCharInfoHash]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_HwidGetCharInfoHash]
	@CharID INT,
	@Hash VARCHAR(32) OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	DECLARE @FullText VARCHAR(256)

	SELECT @FullText = 

	CONCAT(RefObjID, Scale, CurLevel, MaxLevel, ExpOffset, SExpOffset, RemainGold,
	RemainSkillPoint, RemainStatPoint, RemainHwanCount, GatheredExpPoint)
	FROM SRO_VT_SHARD.dbo._Char WHERE CharID = @CharID
	--double md5, just to possibly annoy bit more possibly haha
	SET @Hash = CONVERT(VARCHAR(32), HASHBYTES('MD5', @FullText), 2)
END
GO
/****** Object:  StoredProcedure [dbo].[_HwidRemoveBlock]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_HwidRemoveBlock]
	-- Add the parameters for the stored procedure here
	@Hwid VARCHAR(128)
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	DELETE FROM _HwidBlock WHERE Hwid = @Hwid
END
GO
/****** Object:  StoredProcedure [dbo].[_IpLimitGetOverrideInfo]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_IpLimitGetOverrideInfo]
	-- Add the parameters for the stored procedure here
	@IP VARCHAR(32),
	@IsOverriden BIT OUTPUT,
	@Limit INT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	SET @IsOverriden = 0
	SET @Limit = 0

    -- Insert statements for procedure here
	IF EXISTS(SELECT * FROM _IpLimitOverride WHERE IP = @IP)
	BEGIN
		SET @IsOverriden = 1
		SET @Limit = (SELECT Limit FROM _IpLimitOverride WHERE IP = @IP)
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_IpLimitUpdateOverride]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_IpLimitUpdateOverride]
	-- Add the parameters for the stored procedure here
	@IP VARCHAR(32),
	@Limit INT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	IF NOT EXISTS(SELECT * FROM _IpLimitOverride WHERE IP = @IP)
	BEGIN
		INSERT INTO _IpLimitOverride(IP, Limit)
			VALUES(@IP, @Limit)
	END
	ELSE
	BEGIN
		UPDATE _IpLimitOverride SET Limit = @Limit WHERE IP = @IP
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_ItemChestTakeItem]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_ItemChestTakeItem]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@ChestRecordID INT,
	@IsSuccess BIT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	IF NOT EXISTS(SELECT * FROM dbo._ItemChest WHERE CharID = @CharID AND ID = @ChestRecordID)
	BEGIN
		SET @IsSuccess = 0
		RETURN
	END

	-- Check if the player has enough space in his inventory
	DECLARE @EmptySlotCount INT
	EXEC _GetCharInvEmptySlotCount @CharID, @EmptySlotCount OUTPUT

	IF @EmptySlotCount = 0
	BEGIN
		SET @IsSuccess = 0
		RETURN
	END

	DECLARE @ItemCodename VARCHAR(128)
	DECLARE @Quantity INT

	SELECT @Quantity = Quantity, @ItemCodename = CodeName FROM dbo._ItemChest WHERE CharID = @CharID AND ID = @ChestRecordID

	INSERT INTO SR_ADDON_DB.dbo._InstantItemDelivery(CharID, StorageType, CodeName, Count, Plus, VarianceRand, AddMagParams, MagParams)
		VALUES(@CharID, 0, @ItemCodename, @Quantity, 1, 0, 0, '')

	DELETE FROM _ItemChest WHERE ID = @ChestRecordID

	SET @IsSuccess = 1
END
GO
/****** Object:  StoredProcedure [dbo].[_OnChatCommand]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_OnChatCommand]
	@CharID INT,
	@Message VARCHAR(128)
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	--INSERT INTO _TestInsertDB(Text) VALUES(@Message)
END
GO
/****** Object:  StoredProcedure [dbo].[_OnTeleportCheckCanEnterGate]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_OnTeleportCheckCanEnterGate]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@GateID INT,
	@CanEnter BIT OUTPUT,
	@RestrictedMsg VARCHAR(128) OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	--To prevent null
	SET @RestrictedMsg = ''

	SET @RestrictedMsg = 'Cannot enter because... idk why lol'
	SET @CanEnter = 1
END
GO
/****** Object:  StoredProcedure [dbo].[_PinChange]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_PinChange]
	-- Add the parameters for the stored procedure here
@Username		VARCHAR(16),
@Pin			VARCHAR(8),
@IsSuccess		BIT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	SET @IsSuccess = 0

	IF EXISTS (SELECT ID FROM [dbo].[_UserPin] WHERE Username = @Username)
	BEGIN
		SET @IsSuccess = 1
		UPDATE [dbo].[_UserPin] SET Pin = @Pin WHERE Username = @Username
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_PinCreate]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_PinCreate]
	-- Add the parameters for the stored procedure here
	@Username	VARCHAR(16),
	@Pin		VARCHAR(8),
	@IsSuccess	BIT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	SET @IsSuccess = 0

    -- Insert statements for procedure here
	IF NOT EXISTS(SELECT ID FROM [dbo].[_UserPin] WHERE Username = @Username)
	BEGIN
		SET @IsSuccess = 1
		INSERT INTO [dbo].[_UserPin](Username, Pin, FailedAttempts, IsBlocked, BlockLiftTime)
			VALUES(@Username, @Pin, 0, 0, GETDATE())
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_PinGetInfo]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_PinGetInfo]
	-- Add the parameters for the stored procedure here
@Username			VARCHAR(16),
@RecordExists		BIT OUTPUT,
@Pin				VARCHAR(8) OUTPUT,
@FailedAttempts		TINYINT OUTPUT,
@IsBlocked			BIT OUTPUT,
@BlockLiftTime		DATETIME OUTPUT

AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	-- Done to prevent DBNull
	SET @RecordExists = 0
	SET @Pin = ''
	SET @FailedAttempts = 0
	SET @IsBlocked = 0
	SET @BlockLiftTime = GETDATE()

    -- Insert statements for procedure here
	IF EXISTS(SELECT ID FROM _UserPin WHERE Username = @Username)
	BEGIN
		SET @RecordExists = 1
		SELECT
			@Username = Username,
			@Pin = Pin,
			@FailedAttempts = FailedAttempts,
			@IsBlocked = IsBlocked,
			@BlockLiftTime = BlockLiftTime
		FROM [dbo].[_UserPin] WHERE Username = @Username
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_PinRegisterInvalidEntry]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_PinRegisterInvalidEntry]
	-- Add the parameters for the stored procedure here
@Username		VARCHAR(16),
@IsSuccess		BIT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	SET @IsSuccess = 0

	IF EXISTS(SELECT ID FROM [dbo].[_UserPin] WHERE Username = @Username)
	BEGIN
		SET @IsSuccess = 1

		DECLARE @OldFailedAttempts INT
		DECLARE @BlockLiftTime DATETIME = DATEADD(minute, 30, GETDATE())
	
		SELECT 
			@OldFailedAttempts = FailedAttempts
		FROM [dbo].[_UserPin] WHERE Username = @Username

		DECLARE @NewFailedAttempts INT = (@OldFailedAttempts + 1)

		--DECLARE @OldFailedAttempts INT = (SELECT FailedAttempts FROM [dbo].[_UserPin] WHERE @Username = @Username)
		UPDATE [dbo].[_UserPin] SET FailedAttempts = (@NewFailedAttempts) WHERE Username = @Username

		IF @NewFailedAttempts >= 5
		BEGIN
			UPDATE [dbo].[_UserPin] SET IsBlocked = 1, BlockLiftTime = @BlockLiftTime WHERE Username = @Username
		END
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_PinResetBlock]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_PinResetBlock]
	-- Add the parameters for the stored procedure here
@Username		VARCHAR(16),
@IsSuccess		BIT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	SET @IsSuccess = 0
	IF EXISTS (SELECT ID FROM [dbo].[_UserPin] WHERE Username = @Username)
	BEGIN
		SET @IsSuccess = 1
		UPDATE [dbo].[_UserPin] SET FailedAttempts = 0, IsBlocked = 0 WHERE Username = @Username
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_RankingReward]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO


CREATE PROCEDURE [dbo].[_RankingReward] 
AS 
BEGIN


BEGIN TRANSACTION

/*
 public enum DynamicRankingType : int
    {
        Gear = 0,
        Uniques = 1,
        Guild = 2,
        Alchemy = 3,
        JobTrader = 4,
        JobThief = 5,
        Honor = 6
		.... let space for other ranks
		...
		TopMaxLevel = 10    -- gifts rewards directly on levelup so in order to that there is no gifting needed in THIS procedure!
    }
*/
INSERT INTO [dbo].[_ItemChest]
           ([CharID]
           ,[Name]
           ,[Quantity]
           ,[Date]
           ,[Type]
           ,[CodeName])
   
SELECT  CharID ,'Equipment Rank',rri.Quantity, CONVERT(date, GETDATE()), CONCAT('Rank: ',CONVERT(VARCHAR,rri.[Rank],4)),  rri.ItemCodename128 FROM SRO_VT_SHARD.._Char cr JOIN _RankingEquipment re ON re.CharName  = cr.CharName16 collate Cyrillic_General_CI_AS JOIN dbo._RankingRewardItem rri ON rri.Rank = re.Rank WHERE rri.RankType = 0
UNION 
SELECT  CharID ,'Unique Rank',rri.Quantity, CONVERT(date, GETDATE()),  CONCAT('Rank: ',CONVERT(VARCHAR,rri.[Rank],4)),  rri.ItemCodename128 FROM SRO_VT_SHARD.._Char cr JOIN _RankingUnique ru ON ru.CharName = cr.CharName16 collate Cyrillic_General_CI_AS JOIN dbo._RankingRewardItem rri ON rri.Rank = ru.Rank WHERE rri.RankType =1
UNION 
SELECT  CharID ,'Guild Rank',rri.Quantity, CONVERT(date, GETDATE()),  CONCAT('Rank: ',CONVERT(VARCHAR,rri.[Rank],4)),  rri.ItemCodename128 FROM SRO_VT_SHARD.._Char cr JOIN _RankingGuild rg ON rg.GuildLeader = cr.CharName16 collate Cyrillic_General_CI_AS JOIN dbo._RankingRewardItem rri ON rri.Rank = rg.Rank WHERE rri.RankType =2
UNION 
SELECT  CharID ,'Alchemy Rank',rri.Quantity, CONVERT(date, GETDATE()),  CONCAT('Rank: ',CONVERT(VARCHAR,rri.[Rank],4)),  rri.ItemCodename128 FROM SRO_VT_SHARD.._Char cr JOIN _RankingAlchemy ra ON ra.CharName = cr.CharName16 collate Cyrillic_General_CI_AS JOIN dbo._RankingRewardItem rri ON rri.Rank = ra.Rank WHERE rri.RankType =3
UNION 
SELECT  CharID ,'Trader Rank',rri.Quantity, CONVERT(date, GETDATE()),  CONCAT('Rank: ',CONVERT(VARCHAR,rri.[Rank],4)),  rri.ItemCodename128 FROM SRO_VT_SHARD.._Char cr JOIN _RankingJobHunTra rjtr ON rjtr.CharName = cr.CharName16 collate Cyrillic_General_CI_AS  JOIN dbo._RankingRewardItem rri ON rri.Rank = rjtr.Rank WHERE rri.RankType =4
UNION 
SELECT  CharID ,'Thief Rank',rri.Quantity, CONVERT(date, GETDATE()),  CONCAT('Rank: ',CONVERT(VARCHAR,rri.[Rank],4)),  rri.ItemCodename128 FROM SRO_VT_SHARD.._Char cr JOIN _RankingJobThief rjth ON rjth.CharName = cr.CharName16 collate Cyrillic_General_CI_AS JOIN dbo._RankingRewardItem rri ON rri.Rank = rjth.Rank WHERE rri.RankType =5


IF(@@ERROR<>0)
	BEGIN
		ROLLBACK TRANSACTION
		RETURN -1
	END

COMMIT TRANSACTION

RETURN 0

END
GO
/****** Object:  StoredProcedure [dbo].[_RankUpdateAlchemy]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO

-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_RankUpdateAlchemy]
AS
BEGIN
	SET NOCOUNT ON;
	--Cleanup old Ranking
	TRUNCATE TABLE _RankingAlchemy


	
	--Prepare environment for the Top Alchemists
	DECLARE @AlchemyPointTable TABLE
	(
	CharName varchar(64),
	Guild varchar(64),
	Points int		
	)

	DECLARE @MaxRankDisplayCount smallint = 50
	--Adds the Top(XXX) to temp table
	INSERT INTO @AlchemyPointTable ( CharName, Guild, Points)
	SELECT  DISTINCT TOP(@MaxRankDisplayCount) c.CharName16 , g.Name AS GName, SUM(lei.Plus) AS PlusCount from Log_DB..PlusLog lei 
			join SRO_VT_SHARD.._User u on u.CharID = lei.CharID 
			JOIN SRO_VT_SHARD.._Char c ON c.CharID = u.CharID
			join SRO_VT_ACCOUNT..TB_User tu on tu.JID = u.UserJID 
			LEFT outer join SRO_VT_SHARD.._GuildMember gm on gm.CharID = u.CharID 
			LEFT outer join SRO_VT_SHARD.._Guild g on g.ID = gm.GuildID 
			WHERE sec_content = 3 and sec_primary = 3 AND lei.CodeName LIKE '%_11_%'
			GROUP BY c.CharName16, g.Name
			ORDER BY PlusCount DESC

	--Thinking of smarter method of Guild without declaration in fetch
	UPDATE @AlchemyPointTable SET Guild= '<no guild>' WHERE Guild IS NULL
			
	--Preparing rank fetch ordered desc
	DECLARE curser CURSOR for 
		SELECT  CharName  FROM @AlchemyPointTable
			ORDER BY Points DESC

	DECLARE @CharName varchar(64), @rank tinyint = 1, @highScore SMALLINT = 0
	
	open curser
	fetch next from curser into @CharName
	while(@@FETCH_STATUS=0)
		BEGIN
		Select @highScore = MAX(Plus) FROM  Log_DB..PlusLog WHERE CodeName LIKE '%_11_%' AND CharID =(SELECT CharID FROM SRO_VT_SHARD.._Char WHERE CharName16 = @CharName)

		IF(@highScore IS NULL)
			BEGIN
				SET @highScore = 0
			END
			INSERT INTO dbo._RankingAlchemy	([Rank],CharName,GuildName,Points,HighScore)
				SELECT @rank, @CharName, Guild, Points, @highScore FROM @AlchemyPointTable WHERE CharName = @CharName 
			
			SET @rank +=1;
			fetch next from curser into @CharName
		END
	CLOSE curser 
	DEALLOCATE curser


	--filling missing slots of the ranking with dummy
	WHILE(@rank<=@MaxRankDisplayCount)
		BEGIN
			INSERT INTO _RankingAlchemy ([Rank],CharName, GuildName, Points, HighScore) 
				SELECT @rank,'<empty>', '<no guild>',0,0
			SET @rank +=1
		END
END
GO
/****** Object:  StoredProcedure [dbo].[_RankUpdateEquipment]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO


--EXEC _RankUpdateEquipment

CREATE PROCEDURE [dbo].[_RankUpdateEquipment] 

AS
BEGIN
	
	
	TRUNCATE TABLE [_RankingEquipment]

	DECLARE @EquipRankTab TABLE 
	(
	CharName16 VARCHAR(128),
	GuildName VARCHAR(128),
	Points INT 
	)


	INSERT INTO @EquipRankTab	(CharName16, GuildName, Points)
		SELECT  TOP(50) 
		CharName16, 
		guild.Name,	
		ISNULL((sum(ISNULL(Bindingz.nOptValue, 0)) + sum(ISNULL(OptLevel, 0))+ sum(ISNULL(ipdef.Points, 0))), 0) as ItemPoints -->here we can add additional Table for Points or smthing extra
			FROM [SRO_VT_SHARD].[dbo].[_Inventory] as inventory
			join [SRO_VT_SHARD].[dbo]._Char cha on cha.CharID = inventory.CharID
			join [SRO_VT_SHARD].[dbo]._Items as Items on Items.ID64  = inventory.ItemID
			join [SRO_VT_SHARD].[dbo]._RefObjCommon as Common on Items.RefItemId  = Common.ID
			join [SRO_VT_SHARD].[dbo]._RefObjItem as Itm on Itm.ID  = Common.Link
			JOIN _ItemRankPointDef ipdef ON ipdef.CommonID = Items.RefItemID
			left outer join SRO_VT_SHARD.._Guild guild on guild.ID = cha.GuildID
			left join [SRO_VT_SHARD].[dbo]._BindingOptionWithItem as Bindingz on Bindingz.nItemDBID = Items.ID64
			join SRO_VT_SHARD.._User u on u.CharID = cha.CharID 
			JOIN SRO_VT_ACCOUNT..TB_User tu on tu.JID = u.UserJID 
		where
			inventory.slot < 13 AND
			inventory.slot != 8 AND
			inventory.slot != 7 AND
            sec_content =3 AND sec_primary = 3
		group by CharName16 , guild.Name
		order by ItemPoints 
	DESC


	--TODO think of better way to dummyname the guilds except doing in fetch itself
	UPDATE @EquipRankTab SET GuildName = '<no guild>' WHERE GuildName = 'dummy' OR GuildName IS NULL



	DECLARE @rank  int , @GuildName varchar(64), @ItemPoints int
	
	INSERT INTO _RankingEquipment  (CharName, GuildName, Points, TotalPlus, [Rank]) SELECT CharName16, GuildName , Points, 0, ROW_NUMBER() OVER (ORDER BY Points DESC) Ranking FROM @EquipRankTab
	SET @rank = @@ROWCOUNT+1


	WHILE(@rank<=50)
		BEGIN
			INSERT INTO _RankingEquipment ([Rank],CharName, GuildName, Points, TotalPlus) 
				SELECT @rank,'<empty>', '<no guild>',0,0
			SET @rank +=1
		END
END
GO
/****** Object:  StoredProcedure [dbo].[_RankUpdateGuild]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO


--EXEC [_RankUpdateGuild]

CREATE PROCEDURE [dbo].[_RankUpdateGuild] 

AS
BEGIN
	
	
	TRUNCATE TABLE [_RankingGuild]

	DECLARE @EquipRankTab TABLE 
	(
	CharName16 VARCHAR(128),
	GuildName VARCHAR(128),
	Points INT 
	)


	INSERT INTO @EquipRankTab	(CharName16, GuildName, Points)
		SELECT
		CharName16, 
		guild.Name,	
		ISNULL((sum(ISNULL(Bindingz.nOptValue, 0)) + sum(ISNULL(OptLevel, 0))+ sum(ISNULL(ipdef.Points, 0))), 0) as ItemPoints -->here we can add additional Table for Points or smthing extra
			FROM [SRO_VT_SHARD].[dbo].[_Inventory] as inventory
			join [SRO_VT_SHARD].[dbo]._Char cha on cha.CharID = inventory.CharID
			join [SRO_VT_SHARD].[dbo]._Items as Items on Items.ID64  = inventory.ItemID
			join [SRO_VT_SHARD].[dbo]._RefObjCommon as Common on Items.RefItemId  = Common.ID
			join [SRO_VT_SHARD].[dbo]._RefObjItem as Itm on Itm.ID  = Common.Link
			JOIN _ItemRankPointDef ipdef ON ipdef.CommonID = Items.RefItemID
			inner join SRO_VT_SHARD.._Guild guild on guild.ID = cha.GuildID
			left join [SRO_VT_SHARD].[dbo]._BindingOptionWithItem as Bindingz on Bindingz.nItemDBID = Items.ID64
			join SRO_VT_SHARD.._User u on u.CharID = cha.CharID 
			JOIN SRO_VT_ACCOUNT..TB_User tu on tu.JID = u.UserJID 
		where
			inventory.slot < 13 AND
			inventory.slot != 8 AND
			inventory.slot != 7 AND
            sec_content =3 AND sec_primary = 3 AND GuildID <> 0
		group by CharName16 , guild.Name
		order by ItemPoints 
	DESC



	DECLARE @GuildRankTab TABLE 
	(
	Guildleader VARCHAR(128),
	GuildName VARCHAR(128),
	Points INT 
	)
	
	INSERT INTO @GuildRankTab (GuildName,Guildleader,Points) SELECT DISTINCT TOP(50) GuildName,gm.CharName AS GuildMaster, SUM(Points) GPoint FROM @EquipRankTab e JOIN SRO_VT_SHARD.._Guild g ON g.Name COLLATE Cyrillic_General_CI_AS = e.GuildName  JOIN SRO_VT_SHARD.dbo._GuildMember gm ON gm.GuildID = g.ID WHERE gm.MemberClass = 0 GROUP BY GuildName, gm.CharName ORDER BY GPoint DESC
	
	

	DECLARE @rank  int


INSERT INTO [dbo].[_RankingGuild] ([Rank],[GuildLeader],[GuildName],[Points]) 
	SELECT ROW_NUMBER() OVER (ORDER BY Points DESC), Guildleader, GuildName, Points FROM @GuildRankTab 


	SET @rank = @@ROWCOUNT


	WHILE(@rank<=50)
		BEGIN
			INSERT INTO _RankingGuild ([Rank],GuildLeader, GuildName, Points) 
				SELECT @rank,'<empty>', '<no guild>',0
			SET @rank +=1
		END
END
GO
/****** Object:  StoredProcedure [dbo].[_RankUpdateJob]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO

CREATE PROCEDURE [dbo].[_RankUpdateJob] 

AS
BEGIN
/*
JobType = 1 = Trader
JobType = 2 = Hunter
JobType = 3 = thief

  EXEC [_RankUpdateJob]

*/
DECLARE @TraderRankTable TABLE (
CharName16 VARCHAR(64), 
GuildName varchar(128),
Contribution bigint
)
DECLARE @ThiefRankTable TABLE (
CharName16 VARCHAR(64), 
GuildName varchar(128),
Contribution bigint
)

	INSERT INTO @TraderRankTable  (CharName16, GuildName ,Contribution ) 
	SELECT TOP(50) CharName16 , g.Name, SUM(lc.Contribution) AS ContributionPoints  FROM SRO_VT_SHARD.._Char cr 
		join SRO_VT_SHARD.._CharTrijob ctj on ctj.CharID = cr.CharID 
		join Log_DB..[_LogContributionHWID] lc on lc.CharID = cr.CharID 
		LEFT OUTER JOIN SRO_VT_SHARD.._Guild g ON g.ID = cr.GuildID
	where ctj.JobType =1  and lc.EventTime > DATEADD(day,-7,GETDATE())  GROUP BY CharName16, g.Name ORDER by ContributionPoints DESC 

	INSERT INTO @ThiefRankTable  (CharName16, GuildName ,Contribution ) 
	SELECT TOP(50) CharName16 , g.Name, SUM(lc.Contribution) AS ContributionPoints  FROM SRO_VT_SHARD.._Char cr 
		join SRO_VT_SHARD.._CharTrijob ctj on ctj.CharID = cr.CharID 
		join Log_DB..[_LogContributionHWID] lc on lc.CharID = cr.CharID 
		LEFT OUTER JOIN SRO_VT_SHARD.._Guild g ON g.ID = cr.GuildID
	where ctj.JobType =3  and lc.EventTime > DATEADD(day,-7,GETDATE())  GROUP BY CharName16, g.Name ORDER by ContributionPoints DESC 

	UPDATE @TraderRankTable SET GuildName = '<no guild>' WHERE GuildName = 'dummy' OR GuildName IS NULL
	UPDATE @ThiefRankTable SET GuildName = '<no guild>' WHERE GuildName = 'dummy' OR GuildName IS NULL

	

	--On refreshing Ranking cleaning entired Table
	TRUNCATE TABLE [_RankingJobHunTra]
	TRUNCATE TABLE [_RankingJobThief]

	DECLARE @rank1  INT, @rank2 int
	
	INSERT INTO dbo._RankingJobHunTra (CharName, GuildName, Points, [Rank])
		SELECT CharName16, GuildName, Contribution, ROW_NUMBER() OVER (ORDER BY Contribution DESC) Ranking FROM @TraderRankTable 
	SET @rank1 = @@ROWCOUNT

	INSERT INTO dbo._RankingJobThief(CharName, GuildName, Points, [Rank])
		SELECT CharName16, GuildName, Contribution, ROW_NUMBER() OVER (ORDER BY Contribution DESC) Ranking FROM @ThiefRankTable 
	SET @rank2 = @@ROWCOUNT
		

	--Filling Rank with empty Dummy informations
	WHILE(@rank1<=50)
			BEGIN
				INSERT INTO [_RankingJobHunTra] ([Rank],CharName, GuildName, [Points]) 
					SELECT @rank1,'<no name>', '<no guild>',0
				SET @rank1 +=1
			END
	WHILE(@rank2<=50)
			BEGIN
				INSERT INTO [_RankingJobThief] ([Rank],CharName, GuildName, [Points]) 
					SELECT @rank2,'<no name>', '<no guild>',0
				SET @rank2 +=1
			END


END
GO
/****** Object:  StoredProcedure [dbo].[_RankUpdateLevel]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO

CREATE PROCEDURE [dbo].[_RankUpdateLevel] 
@CharID INT,
@Level TINYINT -- obsolet
AS
BEGIN

/*
whoever reads this don´ judge me :D 

exec _RankUpdateLevel @CharName, @Data2
*/
	--since no identity using Count 
	DECLARE @NextRank INT , @CharName VARCHAR(64)
	SELECT @NextRank = COUNT([Rank])+1 FROM [_RankingLevel]
	SELECT @CharName = CharName16 FROM SRO_VT_SHARD.._Char WHERE CharID = @CharID

	BEGIN TRANSACTION
	-- i don´ know if it is even nesseccary WHEN using the right operationID.. 
	IF NOT EXISTS(SELECT CharName FROM dbo._RankingLevel WHERE CharName = @CharName )
		BEGIN

			INSERT INTO dbo._RankingLevel( Rank, CharName, Datetime) VALUES
				(@NextRank, @CharName, GETDATE() )

			IF (@@ERROR<>0)
				BEGIN
					ROLLBACK TRANSACTION
					RETURN -1
				END


			INSERT INTO [dbo].[_ItemChest]([CharID],[Name],[Quantity],[Date],[Type],[CodeName])
				SELECT  CharID ,'Top Level Rank',rri.Quantity, CONVERT(date, GETDATE()), CONCAT('Rank: ',CONVERT(VARCHAR,@NextRank,4)),  rri.ItemCodename128 FROM SRO_VT_SHARD.._Char cr JOIN _RankingLevel rl ON rl.CharName = cr.CharName16 COLLATE Cyrillic_General_CI_AS JOIN dbo._RankingRewardItem rri ON rri.Rank = rl.Rank WHERE rri.RankType = 10 AND rri.Rank = @NextRank
			
			IF (@@ERROR<>0)
				BEGIN
					ROLLBACK TRANSACTION
					RETURN -2
				END

				-- Put notice to the player or all players here. 
				DECLARE @message VARCHAR(255)

				SET  @message = CONCAT(@CharName, ' successfully reached lvl. 110. [',CONVERT(VARCHAR,@NextRank,4),'/100]')
				EXEC [PHOENIX_FILTER_DB].[dbo].[_AutoTopMsgAdd] @message, 0
				EXEC PHOENIX_FILTER_DB.._AutoSysMsgAdd @message ,0,0
				--INSERT INTO _AutoNotice???
				-- This procedure needs to be execute on Log _AddLogEventChar

		END
	COMMIT TRANSACTION
END
GO
/****** Object:  StoredProcedure [dbo].[_RankUpdateUnique]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_RankUpdateUnique]
AS
BEGIN
	-- exec  [dbo].[_RankUpdateUnique]

	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	TRUNCATE TABLE _RankingUnique

	DECLARE curser CURSOR for 
		Select DISTINCT KillerName from SR_ADDON_DB.._LogUniqueKilled where Time >  DATEADD(day,-7,GETDATE())
		
		DECLARE @UniquePointTable TABLE
		(
		CharName varchar(64),
		Points int,
		Kills int
		)

		DECLARE @KillerName varchar(64)

		open curser
		fetch next from curser into @KillerName
		while(@@FETCH_STATUS=0)
			BEGIN
				INSERT INTO @UniquePointTable 
					SELECT @KillerName,SUM(Points), COUNT(KillerName) from _UniqueInfo u join SR_ADDON_DB.._LogUniqueKilled uk on uk.UniqueName = u.CodeName128 where KillerName = @KillerName
				fetch next from curser into @KillerName
			END
		CLOSE curser 
		DEALLOCATE curser
		--TODO replace cursor2 with ROW_NUMBER()

		DECLARE @rank tinyint = 1, @GuildName varchar(128), @Points int, @Kills int
		DECLARE curser2 cursor for 
			Select TOP(50) CharName from @UniquePointTable ORDER BY Points DESC
		open curser2
		fetch next from curser2 into @KillerName
		while(@@FETCH_STATUS=0)
			BEGIN
			SELECT @GuildName = g.Name, @Points = SUM(Points) from _UniqueInfo u join SR_ADDON_DB.._LogUniqueKilled uk on uk.UniqueName = u.CodeName128 left outer join SRO_VT_SHARD.._GuildMember gm on gm.CharName  COLLATE Cyrillic_General_CI_AS  = uk.KillerName  left outer join SRO_VT_SHARD.._Guild g on g.ID = gm.GuildID  where KillerName = @KillerName group by g.Name
			IF(@GuildName IS NULL)
				SET @GuildName = '<no guild>'

			INSERT INTO _RankingUnique ([Rank],CharName, GuildName, Points, Kills) 
			SELECT  @rank, CharName,@GuildName, Points, Kills from @UniquePointTable where CharName = @KillerName
			SET @rank +=1
			fetch next from curser2 into @KillerName
			END
		CLOSE curser2 
		DEALLOCATE curser2

		WHILE(@rank<=50)
			BEGIN
				INSERT INTO _RankingUnique ([Rank],CharName, GuildName, Points, Kills) 
			SELECT @rank,'none', '<no guild>',0,0
			SET @rank +=1
			END
END
GO
/****** Object:  StoredProcedure [dbo].[_RefreshDynamicRankings]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_RefreshDynamicRankings] 
	-- Add the parameters for the stored procedure here
	@RankingType TINYINT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	EXEC _RankUpdateAlchemy
	EXEC _RankUpdateEquipment
	EXEC _RankUpdateJob
	EXEC _RankUpdateUnique
	EXEC _RankUpdateGuild



    -- Insert statements for procedure here
	SELECT 1
END
GO
/****** Object:  StoredProcedure [dbo].[_ResetDailyEventJoinCount]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_ResetDailyEventJoinCount]
	-- Add the parameters for the stored procedure here
	
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	TRUNCATE TABLE dbo._DailyEventJoinCount
END
GO
/****** Object:  StoredProcedure [dbo].[_ResetDynamicRankings]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_ResetDynamicRankings]
	-- Add the parameters for the stored procedure here
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	SELECT 1
END
GO
/****** Object:  StoredProcedure [dbo].[_SilkPerHourAddSilk]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_SilkPerHourAddSilk]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@SilkOwn INT,
	@SilkGift INT,
	@SilkPoint INT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

	DECLARE @JID INT
	SET @JID = (SELECT UserJID FROM [SRO_VT_SHARD].[dbo].[_User] WHERE CharID = @CharID)


	IF NOT EXISTS(SELECT * FROM [SRO_VT_ACCOUNT].[dbo].[SK_Silk] WHERE JID=@JID)
	BEGIN
		INSERT INTO [SRO_VT_ACCOUNT].[dbo].[SK_Silk](JID, silk_own, silk_gift, silk_point)
			VALUES(@JID, @SilkOwn, @SilkGift, @SilkPoint)
	END
	ELSE
	BEGIN
		UPDATE [SRO_VT_ACCOUNT].[dbo].[SK_Silk] SET silk_own += @SilkOwn, silk_gift += @SilkGift, silk_point += @SilkPoint 
			WHERE JID = @JID
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_SilkPerHourGetPlayTime]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_SilkPerHourGetPlayTime]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@MinutesPlayed INT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	SET @MinutesPlayed = 0

	IF EXISTS(SELECT ID FROM _SilkPerHourData WHERE CharID = @CharID)
	BEGIN
		SET @MinutesPlayed = (SELECT MinutesPlayed FROM _SilkPerHourData WHERE CharID = @CharID)
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_SilkPerHourResetPlayTime]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_SilkPerHourResetPlayTime]
	-- Add the parameters for the stored procedure here
	@CharID INT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	DELETE FROM _SilkPerHourData WHERE CharID = @CharID
END
GO
/****** Object:  StoredProcedure [dbo].[_SilkPerHourUpdatePlayTime]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_SilkPerHourUpdatePlayTime]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@AddMinutes INT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	IF EXISTS(SELECT ID FROM _SilkPerHourData WHERE CharID = @CharID)
	BEGIN
		UPDATE _SilkPerHourData SET MinutesPlayed += @AddMinutes WHERE CharID = @CharID
	END
	ELSE
	BEGIN
		INSERT INTO _SilkPerHourData(CharID, MinutesPlayed)
			VALUES(@CharID, @AddMinutes)
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_UpdateCurPosToLastRecallPoint]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_UpdateCurPosToLastRecallPoint]
	-- Add the parameters for the stored procedure here
	@CharID INT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    DECLARE @RecallRegionID SMALLINT
	DECLARE @RecallPosX FLOAT
	DECLARE @RecallPosY FLOAT
	DECLARE @RecallPosZ FLOAT

	SELECT @RecallRegionID = TelRegion, @RecallPosX = TelPosX, @RecallPosY = TelPosY, @RecallPosZ = TelPosZ 
		FROM SRO_VT_SHARD.dbo._Char WHERE CharID = @CharID

	UPDATE SRO_VT_SHARD.dbo._Char SET LatestRegion = @RecallRegionID, PosX = @RecallPosX, PosY = @RecallPosY, PosZ = @RecallPosZ 
		WHERE CharID = @CharID
END
GO
/****** Object:  StoredProcedure [dbo].[_UpdateCurrentCharTitle]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_UpdateCurrentCharTitle]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@TitleText VARCHAR(64),
	@ColorR TINYINT,
	@ColorG TINYINT,
	@ColorB TINYINT,

	@IsSuccess BIT OUTPUT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here

	DECLARE @ID INT
	SET @ID = (SELECT TOP 1 ID FROM _AvailableTitles WHERE CharID = @CharID AND Text = @TitleText)

	-- Player is trying to assign title which he does not own.
	IF @ID IS NULL
	BEGIN
		SET @IsSuccess = 0
		RETURN
	END

	DECLARE @CharName VARCHAR(32)
	EXEC _GetCharNameByCharID @CharID, @CharName OUTPUT

	-- Can be simply updated.
	IF EXISTS (SELECT TOP 1 * FROM _CharCurTitle WHERE CharName = @CharName)
	BEGIN
		UPDATE _CharCurTitle SET TitleText = @TitleText, ColorR = @ColorR, ColorG = @ColorG, ColorB = @ColorB
			WHERE CharName = @CharName
	END
	ELSE
	BEGIN
		INSERT INTO _CharCurTitle(CharName, TitleText, ColorR, ColorG, ColorB)
			VALUES(@CharName, @TitleText, @ColorR, @ColorG, @ColorB)
	END

	SET @IsSuccess = 1
END
GO
/****** Object:  StoredProcedure [dbo].[_UpdateDailyEventJoinCount]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_UpdateDailyEventJoinCount]
	-- Add the parameters for the stored procedure here
	@Hwid VARCHAR(128),

	@EventType INT,

	--It's either china or euro
	@IsChina BIT,
	@IsEuro BIT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	IF NOT EXISTS(SELECT * FROM dbo._DailyEventJoinCount WHERE Hwid = @Hwid AND EventType = @EventType)
	BEGIN
		IF @IsChina = 1
		--China insert
		BEGIN
			INSERT INTO dbo._DailyEventJoinCount(Hwid, EventType, ChJoinCount, EuJoinCount) 
				VALUES(@Hwid, @EventType, 1, 0)
		END
		ELSE
		--Europe insert
		BEGIN
			INSERT INTO dbo._DailyEventJoinCount(Hwid, EventType, ChJoinCount, EuJoinCount) 
				VALUES(@Hwid, @EventType, 0, 1)
		END
	END
	ELSE
	BEGIN
		--China update
		IF @IsChina = 1
		BEGIN
			UPDATE dbo._DailyEventJoinCount SET ChJoinCount = ChJoinCount + 1 WHERE Hwid = @Hwid AND EventType = @EventType
		END
		ELSE
		--Europe update
		BEGIN
			UPDATE dbo._DailyEventJoinCount SET EuJoinCount = EuJoinCount + 1 WHERE Hwid = @Hwid AND EventType = @EventType
		END
	END
END
GO
/****** Object:  StoredProcedure [dbo].[_UpdatePlayerOnlineState]    Script Date: 4/6/2023 8:15:25 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_UpdatePlayerOnlineState]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@CharName VARCHAR(64),
	@IsOnline BIT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	IF NOT EXISTS(SELECT * FROM _PlayerOnlineStates WHERE CharID = @CharID)
	BEGIN
		INSERT INTO dbo._PlayerOnlineStates(CharID, CharName, IsOnline) 
			VALUES(@CharID, @CharName, @IsOnline)
	END
	ELSE
	BEGIN
		UPDATE dbo._PlayerOnlineStates SET IsOnline = @IsOnline WHERE CharID = @CharID
	END
END
GO
