USE [SR_ADDON_DB]
GO
/****** Object:  UserDefinedFunction [dbo].[_GetUniqueHistory]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE FUNCTION [dbo].[_GetUniqueHistory]()
RETURNS @UniqueHistory TABLE
(
	UniqueName VARCHAR(128),
	KillerName VARCHAR(64),
	Status	   VARCHAR(64)
	)
AS
BEGIN
 INSERT INTO @UniqueHistory(UniqueName, KillerName, Status) 
    SELECT 
        y.UniqueName, 
        CASE WHEN z.[Time] > y.[Time] THEN '' ELSE y.KillerName END,
        CASE WHEN z.[Time] > y.[Time] THEN CONVERT(VARCHAR, 'ALIVE') ELSE CONVERT(VARCHAR, y.[Time]) END
    FROM 
        (SELECT UniqueName, MAX([Time]) AS [Time] FROM _LogUniqueKilled GROUP BY UniqueName) AS x
    JOIN 
        _LogUniqueKilled AS y ON y.UniqueName = x.UniqueName AND y.Time = x.Time
    LEFT OUTER JOIN 
        (SELECT [Name], MAX([Time]) AS [Time] FROM _LogUniqueEntered GROUP BY [Name]) AS z ON y.UniqueName = z.[Name]
    UNION
    SELECT 
        z.[Name], 
        '', 
        'ALIVE' 
    FROM 
        (SELECT [Name], MAX([Time]) AS [Time] FROM _LogUniqueEntered GROUP BY [Name]) AS z
    WHERE 
        NOT EXISTS (SELECT 1 FROM _LogUniqueKilled WHERE UniqueName = z.[Name])

    RETURN
END

GO
/****** Object:  Table [dbo].[_AutoPvpStateRegions]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_AutoPvpStateRegions](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NOT NULL,
	[PvpMode] [tinyint] NULL,
 CONSTRAINT [PK__AutoPvpStateRegions] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_BattleArenaRank]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_BattleArenaRank](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharName16] [varchar](32) NULL,
	[PointCount] [int] NULL,
 CONSTRAINT [PK__BattleArenaRank] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_BattleArenaRegionIDs]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_BattleArenaRegionIDs](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NOT NULL,
 CONSTRAINT [PK__BattleArenaRegionIDs] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_BlockNpcInteractionByTime]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_BlockNpcInteractionByTime](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CodeName] [varchar](128) NOT NULL,
	[StartHour] [int] NOT NULL,
	[StartMinute] [int] NOT NULL,
	[EndHour] [int] NOT NULL,
	[EndMinute] [int] NOT NULL,
 CONSTRAINT [PK__BlockNpcInteractionByTime] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_CustomExpRateRegions]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_CustomExpRateRegions](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NOT NULL,
	[ExpRate] [float] NOT NULL,
	[SpRate] [float] NOT NULL,
	[GoldRate] [float] NOT NULL,
	[DropRate] [float] NOT NULL,
 CONSTRAINT [PK__CustomExpGainRegions] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_CustomNpcInteraction]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_CustomNpcInteraction](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CodeName128] [varchar](128) NOT NULL,
	[InteractionID] [int] NOT NULL,
 CONSTRAINT [PK__CustomNpcInteraction] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_DisabledItems]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_DisabledItems](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[ItemCodeName] [varchar](128) NOT NULL,
	[DisableOnFortress] [bit] NULL,
	[DisableOnJob] [bit] NULL,
	[DisableOnBA] [bit] NULL,
	[DisableOnCTF] [bit] NULL,
	[DisableOutsideTown] [bit] NULL,
	[DisableOnEventWorld] [bit] NULL,
	[MinLevelReq] [tinyint] NULL,
	[MaxLevelReq] [tinyint] NULL,
	[ReqEmptyInvSlot] [tinyint] NULL,
	[ReqChRace] [bit] NULL,
	[ReqEuRace] [bit] NULL,
 CONSTRAINT [PK__DisabledItems] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_DisableNpcBuyByCond]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_DisableNpcBuyByCond](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CodeName128] [varchar](128) NOT NULL,
	[IfUsingExtTool] [bit] NOT NULL,
 CONSTRAINT [PK__DisableNpcBuyByCond] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_DisableNpcInteractionModes]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_DisableNpcInteractionModes](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CodeName128] [varchar](128) NULL,
	[InteractionID] [int] NULL,
 CONSTRAINT [PK__DisableNpcInteractionMode] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_EventWorldRegionIDs]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_EventWorldRegionIDs](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NOT NULL,
 CONSTRAINT [PK__EventWorldRegionIDs] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_ExtraItemDropOnDeath]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_ExtraItemDropOnDeath](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RefMobID] [int] NOT NULL,
	[ItemCodename128] [varchar](128) NOT NULL,
	[Count] [int] NOT NULL,
 CONSTRAINT [PK__ExtraItemDropOnDeath] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_FlagWorldRegionIDs]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_FlagWorldRegionIDs](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NOT NULL,
 CONSTRAINT [PK__FlagWorldRegionIDs] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_FortressRegionIDs]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_FortressRegionIDs](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NOT NULL,
 CONSTRAINT [PK__FortressRegionIDs] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_GlobalBlockSkillsByCond]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_GlobalBlockSkillsByCond](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RefSkillID] [int] NOT NULL,
	[BlockIfJobOff] [bit] NOT NULL,
	[BlockIfJobOn] [bit] NOT NULL,
 CONSTRAINT [PK__GlobalBlockSkillByCond] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_GlobalChatDef]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_GlobalChatDef](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RefItemID] [int] NOT NULL,
	[Color] [bigint] NOT NULL,
	[IsMultiShard] [bit] NOT NULL,
 CONSTRAINT [PK__GlobalChatDef] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_HideClothRegions]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_HideClothRegions](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NULL,
 CONSTRAINT [PK__HideClothRegions] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_HideNameRegions]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_HideNameRegions](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NOT NULL,
 CONSTRAINT [PK__HideNameRegions] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantBuffsDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_InstantBuffsDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[CodeName128] [varchar](128) NOT NULL,
 CONSTRAINT [PK__InstantBuffsDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_InstantCharReloadDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantCharReloadDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
 CONSTRAINT [PK__InstantCharReloadDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantDisconnectDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantDisconnectDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
 CONSTRAINT [PK__InstantDisconnectDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantDmgDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantDmgDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NULL,
	[ReasonMask] [int] NULL,
	[Amount] [int] NULL,
 CONSTRAINT [PK__InstantDmgDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantExperienceDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantExperienceDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[LevelExperience] [bigint] NOT NULL,
	[SkillExperience] [bigint] NOT NULL,
 CONSTRAINT [PK__InstantExperienceDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantGoldDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantGoldDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[Amount] [int] NULL,
	[ShowDeliveryMsg] [bit] NULL,
 CONSTRAINT [PK__InstantGoldDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantGrantNameDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_InstantGrantNameDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[Name] [varchar](12) NOT NULL,
 CONSTRAINT [PK__InstantGrantNameDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_InstantHwanLevelDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantHwanLevelDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[Level] [tinyint] NOT NULL,
 CONSTRAINT [PK__InstantHwanLevel] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantItemDeleteDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_InstantItemDeleteDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NULL,
	[CodeName128] [varchar](128) NULL,
	[Count] [int] NULL,
 CONSTRAINT [PK__InstantItemDeleteDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_InstantItemDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_InstantItemDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[StorageType] [tinyint] NULL,
	[CodeName] [varchar](128) NOT NULL,
	[Count] [int] NULL,
	[Plus] [tinyint] NOT NULL,
	[VarianceRand] [bit] NULL,
	[AddMagParams] [bit] NULL,
	[MagParams] [varchar](512) NULL,
 CONSTRAINT [PK__InstantItemDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_InstantItemMagParamDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantItemMagParamDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NULL,
	[ItemID64] [bigint] NULL,
	[ParamValue] [int] NULL,
	[ParamType] [int] NULL,
 CONSTRAINT [PK__InstantItemMagParamDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantItemMutationDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_InstantItemMutationDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NULL,
	[SlotIndex] [int] NULL,
	[NewCodeName] [varchar](128) NULL,
 CONSTRAINT [PK__InstantItemMutationDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_InstantItemPlusDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantItemPlusDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NULL,
	[ItemID64] [bigint] NULL,
	[Append] [bit] NOT NULL,
	[Value] [tinyint] NOT NULL,
 CONSTRAINT [PK__InstantItemPlusDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantItemRandOptionDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantItemRandOptionDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NULL,
	[ItemID64] [bigint] NULL,
	[Count] [int] NULL,
 CONSTRAINT [PK__InstantItemRandOptionDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantItemRandOptionValueDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantItemRandOptionValueDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NULL,
	[ItemID64] [bigint] NULL,
 CONSTRAINT [PK__InstantItemRandOptionValueDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantMobSpawnAtPosDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantMobSpawnAtPosDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[ServerID] [int] NOT NULL,
	[WorldLayerID] [smallint] NOT NULL,
	[WorldID] [smallint] NOT NULL,
	[RegionID] [smallint] NOT NULL,
	[PosX] [float] NOT NULL,
	[PosY] [float] NOT NULL,
	[PosZ] [float] NOT NULL,
	[MobType] [tinyint] NOT NULL,
	[Range] [float] NOT NULL,
	[RefObjID] [int] NOT NULL,
 CONSTRAINT [PK__InstantMobSpawnAtPosDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantMobSpawnNearPlayerDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantMobSpawnNearPlayerDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[Type] [tinyint] NOT NULL,
	[Range] [float] NOT NULL,
	[RefObjID] [int] NOT NULL,
 CONSTRAINT [PK__InstantMobSpawnNearPlayerDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantPvpStateDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantPvpStateDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[State] [tinyint] NOT NULL,
 CONSTRAINT [PK__InstantPvpStateDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantSilkDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantSilkDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[Silk] [int] NOT NULL,
	[SilkGift] [int] NOT NULL,
	[SilkPoint] [int] NOT NULL,
	[SendPacket] [bit] NULL,
 CONSTRAINT [PK__InstantSilkDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantSkillPointDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantSkillPointDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[Amount] [int] NOT NULL,
 CONSTRAINT [PK__InstantSkillPointDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantStatPointDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantStatPointDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[FreeStatPoints] [smallint] NOT NULL,
	[Str] [smallint] NOT NULL,
	[Int] [smallint] NOT NULL,
 CONSTRAINT [PK__InstantFreeStatPointDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantStatPointResetDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantStatPointResetDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
 CONSTRAINT [PK__InstantStatPointResetDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantTeleportAllToTownDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantTeleportAllToTownDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NOT NULL,
 CONSTRAINT [PK__InstantTeleportAllToTownDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantTeleportDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantTeleportDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[WorldLayerID] [smallint] NOT NULL,
	[WorldID] [smallint] NOT NULL,
	[RegionID] [smallint] NOT NULL,
	[PosX] [float] NOT NULL,
	[PosY] [float] NOT NULL,
	[PosZ] [float] NOT NULL,
 CONSTRAINT [PK__InstantTeleportDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantTeleportToTownDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantTeleportToTownDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NULL,
 CONSTRAINT [PK__InstantTeleportToTownDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_InstantZerkDelivery]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_InstantZerkDelivery](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CharID] [int] NOT NULL,
	[Points] [int] NOT NULL,
 CONSTRAINT [PK__InstantZerkDelivery] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_LogGameServerStarted]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_LogGameServerStarted](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[ServerID] [int] NOT NULL,
	[Time] [datetime] NOT NULL,
 CONSTRAINT [PK__LogGameServerStarted] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_LogUniqueEntered]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_LogUniqueEntered](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Name] [varchar](128) NOT NULL,
	[Time] [datetime] NOT NULL,
 CONSTRAINT [PK__LogUniqueEntered] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_LogUniqueKilled]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_LogUniqueKilled](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[UniqueName] [varchar](128) NOT NULL,
	[KillerName] [varchar](32) NOT NULL,
	[Time] [datetime] NOT NULL,
 CONSTRAINT [PK__LogUniqueKilled] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_MagicOptRandom]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_MagicOptRandom](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[TypeID1] [tinyint] NULL,
	[TypeID2] [tinyint] NULL,
	[TypeID3] [tinyint] NULL,
	[TypeID4] [tinyint] NULL,
	[OptID] [int] NULL,
	[OptMinValue] [int] NULL,
	[OptMaxValue] [int] NULL,
 CONSTRAINT [PK__MagicOptRandom] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_RegionAttackRestrictions]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_RegionAttackRestrictions](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NULL,
	[CanAttackOtherPcOffJob] [bit] NULL,
	[CanAttackOtherPcOnJob] [bit] NULL,
	[CanAttackMob] [bit] NULL,
 CONSTRAINT [PK__RegionAttackRestrictions] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_RegionBlockSkills]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_RegionBlockSkills](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NOT NULL,
	[RefSkillID] [int] NOT NULL,
	[BlockIfJobOff] [bit] NOT NULL,
	[BlockIfJobOn] [bit] NOT NULL,
 CONSTRAINT [PK__RegionBlockedSkills] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_RegionMobAttackRestrictions]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_RegionMobAttackRestrictions](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NULL,
	[CodeName] [varchar](128) NULL,
	[OnlyOnJob] [bit] NULL,
 CONSTRAINT [PK__RegionMobAttackRestrictions] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_TeleportLayerRedirect]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_TeleportLayerRedirect](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[TargetWorldID] [smallint] NOT NULL,
	[TargetLayerID] [smallint] NOT NULL,
	[TargetRegionID] [smallint] NOT NULL,
	[NewLayerID] [smallint] NOT NULL,
 CONSTRAINT [PK__TeleportLayerRedirect] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_TeleportRegionJobLayerRedirect]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_TeleportRegionJobLayerRedirect](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NOT NULL,
	[JobType] [tinyint] NOT NULL,
	[RedirLayerID] [smallint] NOT NULL,
	[RedirRegionID] [smallint] NOT NULL,
	[RedirPosX] [float] NOT NULL,
	[RedirPosY] [float] NOT NULL,
	[RedirPosZ] [float] NOT NULL,
 CONSTRAINT [PK__TeleportRegionJobLayerRedirect] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_TeleportRegionLvlLayerRedirect]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_TeleportRegionLvlLayerRedirect](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RegionID] [smallint] NOT NULL,
	[LevelMin] [tinyint] NOT NULL,
	[LevelMax] [tinyint] NOT NULL,
	[RedirLayerID] [smallint] NOT NULL,
 CONSTRAINT [PK__TeleportRegionLvlLayerRedirect] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_TimedItemPlus]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_TimedItemPlus](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[ItemID64] [bigint] NOT NULL,
	[AddPlus] [tinyint] NOT NULL,
	[EndTime] [int] NOT NULL,
 CONSTRAINT [PK__TimedItemPlus] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[_UniqueInfo]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
SET ANSI_PADDING ON
GO
CREATE TABLE [dbo].[_UniqueInfo](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[CodeName128] [varchar](129) NOT NULL,
	[UniqueName] [varchar](max) NOT NULL,
	[CommonID] [int] NULL,
	[Points] [tinyint] NOT NULL,
	[ShowHistory] [bit] NULL,
 CONSTRAINT [PK__UniqueInfo] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY] TEXTIMAGE_ON [PRIMARY]

GO
SET ANSI_PADDING OFF
GO
/****** Object:  Table [dbo].[_UniqueMonsters]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_UniqueMonsters](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[RefObjID] [int] NOT NULL,
	[UniqueName] [nvarchar](128) NOT NULL,
 CONSTRAINT [PK__UniqueMonsters] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
/****** Object:  Table [dbo].[TestTime]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[TestTime](
	[ID] [int] IDENTITY(1,1) NOT NULL,
	[Time] [datetime] NULL,
 CONSTRAINT [PK_TestTime] PRIMARY KEY CLUSTERED 
(
	[ID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON) ON [PRIMARY]
) ON [PRIMARY]

GO
ALTER TABLE [dbo].[_DisabledItems] ADD  CONSTRAINT [DF__DisabledItems_DisableOnFortress]  DEFAULT ((0)) FOR [DisableOnFortress]
GO
ALTER TABLE [dbo].[_DisabledItems] ADD  CONSTRAINT [DF__DisabledItems_DisableOnJob]  DEFAULT ((0)) FOR [DisableOnJob]
GO
ALTER TABLE [dbo].[_DisabledItems] ADD  CONSTRAINT [DF__DisabledItems_DisableOnBA]  DEFAULT ((0)) FOR [DisableOnBA]
GO
ALTER TABLE [dbo].[_DisabledItems] ADD  CONSTRAINT [DF__DisabledItems_DisableOnCTF]  DEFAULT ((0)) FOR [DisableOnCTF]
GO
ALTER TABLE [dbo].[_DisabledItems] ADD  CONSTRAINT [DF__DisabledItems_DisableOutsideTown]  DEFAULT ((0)) FOR [DisableOutsideTown]
GO
ALTER TABLE [dbo].[_DisabledItems] ADD  CONSTRAINT [DF__DisabledItems_DisalbeOnEventWorld]  DEFAULT ((0)) FOR [DisableOnEventWorld]
GO
ALTER TABLE [dbo].[_DisabledItems] ADD  CONSTRAINT [DF__DisabledItems_MinLevelReq]  DEFAULT ((0)) FOR [MinLevelReq]
GO
ALTER TABLE [dbo].[_DisabledItems] ADD  CONSTRAINT [DF__DisabledItems_MaxLevelReq]  DEFAULT ((0)) FOR [MaxLevelReq]
GO
ALTER TABLE [dbo].[_DisabledItems] ADD  CONSTRAINT [DF__DisabledItems_ReqEmptyInvSlot]  DEFAULT ((0)) FOR [ReqEmptyInvSlot]
GO
ALTER TABLE [dbo].[_DisabledItems] ADD  CONSTRAINT [DF__DisabledItems_ReqChRace]  DEFAULT ((0)) FOR [ReqChRace]
GO
ALTER TABLE [dbo].[_DisabledItems] ADD  CONSTRAINT [DF__DisabledItems_ReqEuRace]  DEFAULT ((0)) FOR [ReqEuRace]
GO
ALTER TABLE [dbo].[_HideNameRegions] ADD  CONSTRAINT [DF__HideNameRegions_RegionID]  DEFAULT ((25000)) FOR [RegionID]
GO
ALTER TABLE [dbo].[_InstantGoldDelivery] ADD  CONSTRAINT [DF__InstantGoldDelivery_Amount]  DEFAULT ((1000)) FOR [Amount]
GO
ALTER TABLE [dbo].[_InstantGoldDelivery] ADD  CONSTRAINT [DF__InstantGoldDelivery_ShowDeliveryMsg]  DEFAULT ((1)) FOR [ShowDeliveryMsg]
GO
ALTER TABLE [dbo].[_InstantItemDelivery] ADD  CONSTRAINT [DF__InstantItemDelivery_StorageType]  DEFAULT ((0)) FOR [StorageType]
GO
ALTER TABLE [dbo].[_InstantItemDelivery] ADD  CONSTRAINT [DF__InstantItemDelivery_ItemCount]  DEFAULT ((1)) FOR [Count]
GO
ALTER TABLE [dbo].[_InstantItemDelivery] ADD  CONSTRAINT [DF__InstantItemDelivery_Plus]  DEFAULT ((0)) FOR [Plus]
GO
ALTER TABLE [dbo].[_InstantItemPlusDelivery] ADD  CONSTRAINT [DF__InstantItemPlusDelivery_NewPlus]  DEFAULT ((1)) FOR [Append]
GO
ALTER TABLE [dbo].[_InstantItemPlusDelivery] ADD  CONSTRAINT [DF__InstantItemPlusDelivery_AddPlus]  DEFAULT ((-1)) FOR [Value]
GO
ALTER TABLE [dbo].[_InstantPvpStateDelivery] ADD  CONSTRAINT [DF__InstantPvpStateDelivery_PvpState]  DEFAULT ((1)) FOR [State]
GO
ALTER TABLE [dbo].[_InstantSkillPointDelivery] ADD  CONSTRAINT [DF__InstantSkillPointDelivery_Amount]  DEFAULT ((0)) FOR [Amount]
GO
ALTER TABLE [dbo].[_InstantTeleportDelivery] ADD  CONSTRAINT [DF__InstantTeleportDelivery_WorldLayerID]  DEFAULT ((1)) FOR [WorldLayerID]
GO
ALTER TABLE [dbo].[_InstantTeleportDelivery] ADD  CONSTRAINT [DF__InstantTeleportDelivery_WorldID]  DEFAULT ((1)) FOR [WorldID]
GO
/****** Object:  StoredProcedure [dbo].[_GetTodayTradeCountByCharID]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_GetTodayTradeCountByCharID]
	-- Add the parameters for the stored procedure here
	@CharID INT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;
	
    -- Insert statements for procedure here
	SELECT 5

END

GO
/****** Object:  StoredProcedure [dbo].[_GetTodayTradeCountByHwid]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_GetTodayTradeCountByHwid]
	-- Add the parameters for the stored procedure here
	@Hwid VARCHAR(128)
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;
	
    -- Insert statements for procedure here
	SELECT 3

END

GO
/****** Object:  StoredProcedure [dbo].[_OnBattleArenaGiveReward]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_OnBattleArenaGiveReward]
	-- Add the parameters for the stored procedure here
	@CharID INT,
	@PointCount INT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	DECLARE @CharName VARCHAR(32) = (SELECT CharName16 FROM dbo.SRO_VT_SHARD WHERE CharID = @CharID)

	IF NOT EXISTS(SELECT * FROM dbo.SR_ADDON_DB._BattleArenaRank WHERE CharName16 = @CharName)
	BEGIN
		INSERT INTO dbo.SR_ADDON_DB._BattleArenaRank(CharName16, PointCount) VALUES (@CharName, @PointCount)
	END
	ELSE
	BEGIN
		UPDATE dbo.SR_ADDON_DB._BattleArenaRank SET PointCount += @PointCount WHERE CharName16 = @CharName
	END

END

GO
/****** Object:  StoredProcedure [dbo].[_OnGameServerStarted]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_OnGameServerStarted]
	-- Add the parameters for the stored procedure here
	@ServerID int
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	INSERT INTO _LogGameServerStarted(ServerID, Time) VALUES(@ServerID, GETDATE())
END

GO
/****** Object:  StoredProcedure [dbo].[_OnUniqueEntered]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_OnUniqueEntered]
	-- Add the parameters for the stored procedure here
	--@Name varchar(128)  
	@ObjCommonID int
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;


	DECLARE @UniqueName VARCHAR(64) 
	SELECT @UniqueName = UniqueName FROM SR_ADDON_DB.dbo._UniqueInfo WHERE CommonID = @ObjCommonID

	IF EXISTS(SELECT CodeName128 FROM SR_ADDON_DB.._UniqueInfo WHERE CommonID = @ObjCommonID)
		INSERT INTO _LogUniqueEntered(Name, Time) SELECT @UniqueName , GETDATE() FROM SR_ADDON_DB.._UniqueInfo WHERE CommonID = @ObjCommonID

	
END

GO
/****** Object:  StoredProcedure [dbo].[_OnUniqueKilled]    Script Date: 5/6/2024 11:12:50 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[_OnUniqueKilled]
	-- Add the parameters for the stored procedure here
	@UniqueID int,
	@KillerName varchar(32)
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;
	DECLARE 
	@UniqueName varchar(128)

	SELECT @UniqueName = CodeName128 FROM SR_ADDON_DB.._UniqueInfo WHERE CommonID= @UniqueID

	IF EXISTS(SELECT CodeName128 FROM SR_ADDON_DB.._UniqueInfo WHERE CommonID = @UniqueID)
    -- Insert statements for procedure here
	INSERT INTO _LogUniqueKilled(UniqueName, KillerName, Time) 
		SELECT UniqueName, @KillerName, GETDATE() FROM SR_ADDON_DB.._UniqueInfo WHERE CommonID = @UniqueID

		--Deleting existing Unique on the History.. 
		--Take note that customn spawned uniques can remain double on the history 
		--which makes it difficult to identify which of them got killed first :(
		DELETE TOP(1) from _LogUniqueEntered where Name = @UniqueName  
END

GO
