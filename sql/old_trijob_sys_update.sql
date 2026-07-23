USE [SRO_VT_SHARD]
GO
/****** Object:  Table [dbo].[_OldTrijob]    Script Date: 9/24/2025 6:15:44 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
CREATE TABLE [dbo].[_OldTrijob](
	[CharID] [int] NOT NULL,
	[JobLvl_Trader] [tinyint] NOT NULL,
	[Trader_Exp] [int] NOT NULL,
	[Trader_Contribution] [int] NOT NULL,
	[Trader_Reward] [int] NOT NULL,
	[JobLvl_Robber] [tinyint] NOT NULL,
	[Robber_Exp] [int] NOT NULL,
	[Robber_Contribution] [int] NOT NULL,
	[Robber_Reward] [int] NOT NULL,
	[JobLvl_Hunter] [tinyint] NOT NULL,
	[Hunter_Exp] [int] NOT NULL,
	[Hunter_Contribution] [int] NOT NULL,
	[Hunter_Reward] [int] NOT NULL,
 CONSTRAINT [PK__OldTrijob] PRIMARY KEY CLUSTERED 
(
	[CharID] ASC
)WITH (PAD_INDEX = OFF, STATISTICS_NORECOMPUTE = OFF, IGNORE_DUP_KEY = OFF, ALLOW_ROW_LOCKS = ON, ALLOW_PAGE_LOCKS = ON, FILLFACTOR = 90, OPTIMIZE_FOR_SEQUENTIAL_KEY = OFF) ON [PRIMARY]
) ON [PRIMARY]
GO
/****** Object:  StoredProcedure [dbo].[__RestoreOldTrijobToCurrentTrijobData]    Script Date: 9/24/2025 6:15:45 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[__RestoreOldTrijobToCurrentTrijobData]
	-- Add the parameters for the stored procedure here
	@CharID	 INT,
	@JobType TINYINT

AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	DECLARE @Level			TINYINT
	DECLARE @Exp			INT
	DECLARE @Contribution	INT
	DECLARE @Reward			INT

	IF @JobType = 1
	BEGIN
		SELECT 
			@Level = JobLvl_Trader, @Exp = Trader_Exp, @Contribution = Trader_Contribution, @Reward = Trader_Reward 
		FROM _OldTrijob 
			WHERE CharID = @CharID

			UPDATE _CharTrijob SET Level = @Level, Exp = @Exp, Contribution = @Contribution, Reward = @Reward WHERE CharID = @CharID
	END
	IF @JobType = 2
	BEGIN
		SELECT 
			@Level = JobLvl_Robber, @Exp = Robber_Exp, @Contribution = Robber_Contribution, @Reward = Robber_Reward 
		FROM _OldTrijob 
			WHERE CharID = @CharID

		UPDATE _CharTrijob SET Level = @Level, Exp = @Exp, Contribution = @Contribution, Reward = @Reward WHERE CharID = @CharID
	END
	IF @JobType = 3
	BEGIN
		SELECT 
			@Level = JobLvl_Hunter, @Exp = Hunter_Exp, @Contribution = Hunter_Contribution, @Reward = Hunter_Reward 
		FROM _OldTrijob 
			WHERE CharID = @CharID

		UPDATE _CharTrijob SET Level = @Level, Exp = @Exp, Contribution = @Contribution, Reward = @Reward WHERE CharID = @CharID
	END
END
GO
/****** Object:  StoredProcedure [dbo].[__SaveCurTrijobToOldTrijobData]    Script Date: 9/24/2025 6:15:45 PM ******/
SET ANSI_NULLS ON
GO
SET QUOTED_IDENTIFIER ON
GO
-- =============================================
-- Author:		<Author,,Name>
-- Create date: <Create Date,,>
-- Description:	<Description,,>
-- =============================================
CREATE PROCEDURE [dbo].[__SaveCurTrijobToOldTrijobData] 
	-- Add the parameters for the stored procedure here
	@CharID INT
AS
BEGIN
	-- SET NOCOUNT ON added to prevent extra result sets from
	-- interfering with SELECT statements.
	SET NOCOUNT ON;

    -- Insert statements for procedure here
	DECLARE @JobType		TINYINT
	DECLARE @Level			TINYINT
	DECLARE @Exp			INT
	DECLARE @Contribution	INT
	DECLARE @Reward			INT

	SELECT
		@JobType = JobType, @Level = Level, @Exp = [Exp], @Contribution = Contribution, @Reward = Reward
	FROM _CharTrijob WHERE CharID = @CharID

	IF NOT EXISTS (SELECT * FROM _OldTrijob WHERE CharID = @CharID)
	BEGIN
		-- Insert case
		--Trader
		IF @JobType = 1 
		BEGIN
			INSERT INTO _OldTrijob(CharID, 
			JobLvl_Trader, Trader_Exp, Trader_Contribution, Trader_Reward,
			JobLvl_Robber, Robber_Exp, Robber_Contribution, Robber_Reward,
			JobLvl_Hunter, Hunter_Exp, Hunter_Contribution, Hunter_Reward) 
				VALUES(
				@CharID,
				@Level, @Exp, @Contribution, @Reward,
				1, 0, 0, 0,
				1, 0, 0 ,0
				)
		END

		--Thief
		IF @JobType = 2 
		BEGIN
			INSERT INTO _OldTrijob(CharID, 
			JobLvl_Trader, Trader_Exp, Trader_Contribution, Trader_Reward,
			JobLvl_Robber, Robber_Exp, Robber_Contribution, Robber_Reward,
			JobLvl_Hunter, Hunter_Exp, Hunter_Contribution, Hunter_Reward) 
				VALUES
				(
				@CharID,
				1, 0, 0, 0,
				@Level, @Exp, @Contribution, @Reward,
				1, 0, 0 ,0
				)
		END

		--Hunter
		IF @JobType = 3 
		BEGIN
			INSERT INTO _OldTrijob(CharID, 
			JobLvl_Trader, Trader_Exp, Trader_Contribution, Trader_Reward,
			JobLvl_Robber, Robber_Exp, Robber_Contribution, Robber_Reward,
			JobLvl_Hunter, Hunter_Exp, Hunter_Contribution, Hunter_Reward) 
				VALUES(
				@CharID,
				1, 0, 0, 0,
				1, 0, 0, 0,
				@Level, @Exp, @Contribution, @Reward
				)
		END


	END	
	ELSE 
	BEGIN
	--Update case
		IF @JobType = 1
		BEGIN
			UPDATE _OldTrijob SET 
			JobLvl_Trader = @Level, Trader_Exp = @Exp, Trader_Contribution = @Contribution, Trader_Reward = @Reward
				WHERE CharID = @CharID
			
		END

		IF @JobType = 2
		BEGIN
			UPDATE _OldTrijob SET 
			JobLvl_Robber = @Level, Robber_Exp = @Exp, Robber_Contribution = @Contribution, Robber_Reward = @Reward
				WHERE CharID = @CharID
			
		END

		IF @JobType = 3
		BEGIN
			UPDATE _OldTrijob SET 
			JobLvl_Hunter = @Level, Hunter_Exp = @Exp, Hunter_Contribution = @Contribution, Hunter_Reward = @Reward
				WHERE CharID = @CharID
			
		END
	END
END
GO
