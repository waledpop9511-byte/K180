USE SR_ADDON_DB
DECLARE @Counter int
SET @Counter = 500
TRUNCATE TABLE _InstantDmgDelivery
WHILE @Counter > 0
BEGIN

INSERT INTO _InstantDmgDelivery(CharID, ReasonMask, Amount) VALUES(6694, 1024, 1)
SET @Counter = (@Counter - 1)
END