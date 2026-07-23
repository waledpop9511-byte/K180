using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.FilterApp.Agent
{
    class AgentMsgID
    {
        #region Client -> Server

        public static class Client
        {
            #region Custom


            #endregion

            #region FlagWorld

            /// <summary>
            /// <para>CLIENT -> SERVER 0x74B2</para>
            /// Player requests to register at CTF.
            /// </summary>
            public static readonly MessageID FlagWorldJoinLeaveRequest =
                new(0x74B2);

            #endregion

            #region Battle arena

            /// <summary>
            /// <para>CLIENT -> SERVER 0x74D3</para>
            /// Player requests to register / unregister at arena.
            /// </summary>
            public static readonly MessageID BattleArenaJoinLeaveRequest =
                new(0x74D3);

            #endregion

            #region Auth

            /// <summary>
            /// <para>Encrypted, CLIENT -> SERVER 0x6103</para>
            /// Client requests user authentication.
            /// </summary>
            public static readonly MessageID AuthRequest =
                new(0x6103);

            /// <summary>
            /// <param>CLIENT -> SERVER 0x3012</param>
            /// Client tells server the game is ready.
            /// </summary>
            public static readonly MessageID GameReady =
                new(0x3012);

            #endregion

            #region Item

            /// <summary>
            /// <para>Encrypted, CLIENT -> SERVER 0x704C</para>
            /// Client requests item usage.
            /// </summary>
            public static readonly MessageID ItemUseRequest =
                new(0x704C);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7034</para>
            /// Client requests to performa a action with a item. This one is also used for dropping them.
            /// </summary>
            public static readonly MessageID ItemActionRequest =
                new(0x7034);

            #endregion

            #region Chat

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7025</para>
            /// Player sends a chat message.
            /// </summary>
            public static readonly MessageID ChatRequest =
                new(0x7025);

            #endregion

            #region Char Selection

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7001</para>
            /// Player selects a char on his account.
            /// </summary>
            public static readonly MessageID CharSelectionEnterGameRequest =
                new(0x7001);

            #endregion

            #region Exchange system

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7081</para>
            /// Player invites another player for a exchange session.
            /// </summary>
            public static readonly MessageID ExchangeStartRequest =
                new(0x7081);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7083</para>
            /// Player approves exchange request.
            /// </summary>
            public static readonly MessageID ExchangeApproveRequest =
                new(0x7083);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7082</para>
            /// Player confirms exchange.
            /// </summary>
            public static readonly MessageID ExchangeConfirmRequest =
                new(0x7082);

            #endregion

            #region Stall system

            /// <summary>
            /// <para>CLIENT -> SERVER 0x70B1</para>
            /// Player requests stall creation.
            /// </summary>
            public static readonly MessageID StallCreateRequest =
                new(0x70B1);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x70BA</para>
            /// Player requests his stall update.
            /// </summary>
            public static readonly MessageID StallUpdateRequest =
                new(0x70BA);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x70B4</para>
            /// Player requests to buy item from stall.
            /// </summary>
            public static readonly MessageID StallItemBuyRequest =
               new MessageID(0x70B4);

            #endregion

            #region Guild and union system

            /// <summary>
            /// <para>CLIENT -> SERVER 0x70F3</para>
            /// Player invites another player to join his guild.
            /// </summary>
            public static readonly MessageID GuildInviteRequest =
                new(0x70F3);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x70FB</para>
            /// Player invites another player (guild master?) to join his union.
            /// </summary>
            public static readonly MessageID UnionInviteRequest =
                new(0x70FB);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x705E.</para>
            /// Player requests for fortresss manager NPC interaction.
            /// </summary>
            public static readonly MessageID FortressManagerActionRequest =
                new(0x705E);

            #endregion

            #region COS

            /// <summary>
            /// <para>CLIENT -> SERVER 0x70C6</para>
            /// Player requests COS termination.
            /// </summary>
            public static readonly MessageID CosTerminationRequest =
                new(0x70C6);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x70CB</para>
            /// Client sends COS mount state change req.
            /// </summary>
            public static readonly MessageID CosUpdateMountState =
                new(0x70CB);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7116</para>
            /// Client sends cos unsummon request.
            /// </summary>
            public static readonly MessageID CosUnsummonRequest =
                new(0x7116);

            #endregion

            #region Movement (teleports etc too)

            /// <summary>
            /// <para>CLIENT -> SERVER 0x705A</para>
            /// Player requests for teleportation.
            /// </summary>
            public static readonly MessageID TeleportRequest =
                new(0x705A);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7021</para>
            /// Player requests movement.
            /// </summary>
            public static readonly MessageID MovementRequest =
                new(0x7021);

            #endregion

            #region Logout

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7005</para>
            /// Player requests logout/restart.
            /// </summary>
            public static readonly MessageID LogoutRequest =
                new(0x7005);

            #endregion

            #region Skill system

            /// <summary>
            /// <para>CLIENT -> SERVER 0x70A2</para>
            /// Player levels up a skill mastery.
            /// </summary>
            public static readonly MessageID SkillMasteryLearnRequest =
                new(0x70A2);

            #endregion

            #region Misc / uncatergorized

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7074</para>
            /// Player requests for object interaction (action).
            /// </summary>
            public static readonly MessageID ObjectActionRequest =
                new(0x7074);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x70A7</para>
            /// Player requests body mode change (for example zerk, or gm invicible cmd).
            /// </summary>
            public static readonly MessageID ChangeBodyModeRequest =
                new(0x70A7);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x70E3</para>
            /// Player requests to check (if used by someone else) or register his job alias.
            /// </summary>
            public static readonly MessageID JobCheckOrCreateAliasRequest =
                new(0x70E3);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7050</para>
            /// Player requests to increase his strength by stat point.
            /// </summary>
            public static readonly MessageID AddStrengthStatRequest =
                new(0x7050);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7051</para>
            /// Player requests to increase his intellect by stat point.
            /// </summary>
            public static readonly MessageID AddIntellectStatRequest =
                new MessageID(0x7051);

            #endregion

            #region Academy

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7470</para>
            /// Player requests to create academy.
            /// </summary>
            public static readonly MessageID AcademyCreateRequest =
                new(0x7470);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7272</para>
            /// Player requests other player to join his academy.
            /// NOTE: Not 100% sure about this description.
            /// </summary>
            public static readonly MessageID AcademyInviteRequest =
                new(0x7472);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7474</para>
            /// Player requests to join somebodys academy through academy matching.
            /// </summary>
            public static readonly MessageID AcademyMatchingJoinRequest =
                new(0x747E);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x747A</para>
            /// Player requests to register academy to matching system.
            /// </summary>
            public static readonly MessageID AcademyMatchingCreateRequest =
                new(0x747A);


            /// <summary>
            /// <para>CLIENT -> SERVER 0x747B</para>
            /// Player requests to modify academy registered to matching system.
            /// </summary>
            public static readonly MessageID AcademyMatchingUpdateRequest =
                new(0x747B);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7477</para>
            /// Player request to update his academy comment.
            /// </summary>
            public static readonly MessageID AcademyUpdateCommentRequest =
                new(0x7477);


            #endregion

            /// <summary>
            /// <para>CLIENT -> SERVER 0x2002</para>
            /// Client requests for ping.
            /// </summary>
            public static readonly MessageID PingRequest =
                new(0x2002);



            #region Alchemy

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7150</para>
            /// Player requests item reinforcement.
            /// </summary>
            public static readonly MessageID AlchemyReinforceRequest =
                new(0x7150);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7155</para>
            /// Player requests to disjoint.
            /// </summary>
            public static readonly MessageID AlchemyDisjoinRequest =
                new(0x7155);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7157</para>
            /// Player requests dismantle.
            /// </summary>
            public static readonly MessageID AlchemyDismantleRequest =
                new(0x7157);
            #endregion

            #region Magic option (blacksmith)

            /// <summary>
            /// <para>CLIENT -> SERVER 0x34A9</para>
            /// Player requests to grant magic option on a item.
            /// </summary>
            public static readonly MessageID MagicOptionGrantRequest =
                new(0x34A9);

            #endregion

            #region Party

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7060</para>
            /// Player requests to create a party.
            /// </summary>
            public static readonly MessageID PartyCreateRequest =
                new(0x7060);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7062</para>
            /// Player requests another player to join his party.
            /// </summary>
            public static readonly MessageID PartyInviteRequest =
                new(0x7062);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7061</para>
            /// Player requets to leave party.
            /// </summary>
            public static readonly MessageID PartyLeaveRequest =
                new(0x7061);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7069</para>
            /// Player requests to register a party in party matching.
            /// </summary>
            public static readonly MessageID PartyMatchingFormRequest =
                new(0x7069);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x706A</para>
            /// Player requests to change the party info on matching.
            /// </summary>
            public static readonly MessageID PartyMatchingChangeRequest =
                new(0x706A);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x706D</para>
            /// Player requests to join party through party matching.
            /// </summary>
            public static readonly MessageID PartyMatchingJoinRequest =
                new(0x706D);

            public static readonly MessageID PartyMatchingDeleteRequest =
                new(0x706B);


            #endregion

            #region Guild

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7256</para>
            /// Player requests to change his grant name.
            /// </summary>
            public static readonly MessageID GuildChangeGrantNameRequest =
                new(0x7256);

            /// <summary>
            /// <para>CLIENT -> SERVER 0x70F9</para>
            /// Player requests to update his guild comment.
            /// </summary>
            public static readonly MessageID GuildUpdateMasterNoticeRequest =
                new(0x70F9);

            #endregion

            #region Premium (gold time)

            /// <summary>
            /// <para>CLIENT -> SERVER 0x715F</para>
            /// Player requests for timed action like premium reverse scroll or hwan blue pot.
            /// </summary>
            public static readonly MessageID ItemTimedUseRequest =
                new(0x715F);

            #endregion

            #region Community

            /// <summary>
            /// <para>CLIENT -> SERVER 0x7309</para>
            /// Player requests to send message to other player (u-> community -> send msg).
            /// </summary>
            public static readonly MessageID CommunitySendMemoRequest =
                new(0x7309);

            #endregion
        }
        #endregion

        #region Server -> Client


        public static class Remote
        {
            #region Auth

            /// <summary>
            /// <para>Encrypted, SERVER -> CLIENT 0x6103</para>
            /// Response from agent after user auth requested. Encrypted.
            /// </summary>
            public static readonly MessageID AuthResponse =
                new(0xA103);

            #endregion

            #region Char Selection

            /// <summary>
            /// <para>SERVER -> CLIENT 0xB001</para>
            /// Response from agent about to enter the game with selected char.
            /// </summary>
            public static readonly MessageID CharSelectionEnterGameResponse =
                new(0xB001);

            /// <summary>
            /// <para>SERVER -> CLIENT 0xB007</para>
            /// Server sends char selection response to player.
            /// </summary>
            public static readonly MessageID CharSelectionResponse =
                new(0xB007);

            #endregion

            #region Community

            /// <summary>
            /// <para>SERVER -> CLIENT 0x3305</para>
            /// Server sends player information about his friends.
            /// </summary>
            public static readonly MessageID CommunityFriendInfo =
                new(0x3305);


            #endregion

            #region Chat

            /// <summary>
            /// <para>SERVER -> CLIENT 0x3026</para>
            /// Server sends chat update packet.
            /// </summary>
            public static readonly MessageID ChatUpdate =
                new(0x3026);

            /// <summary>
            /// <para>SERVER -> CLIENT 0xB025</para>
            /// Server sends chat 'error' code.
            /// </summary>
            public static readonly MessageID ChatResponse =
                new(0xB025);

            #endregion

            #region Guild

            /// <summary>
            /// <para>SERVER -> CLIENT 0x3101</para>
            /// Server sends players guild info.
            /// </summary>
            public static readonly MessageID GuildInfo =
                new(0x3101);

            /// <summary>
            /// <para>SERVER -> CLIENT 0x38F5</para>
            /// Server sends player guild info update.
            /// </summary>
            public static readonly MessageID GuildUpdate =
                new(0x38F5);

            /// <summary>
            /// <para>SERVER -> CLIENT 0x3102</para>
            /// Server sends player union info.
            /// </summary>
            public static readonly MessageID UnionInfo =
                new(0x3102);

            /// <summary>
            /// <para>SERVER -> CLIENT 0xB0F0</para>
            /// Server sends player info about his newly created guild.
            /// </summary>
            public static readonly MessageID GuildCreateResponse =
                new(0xB0F0);

            #endregion

            #region Academy

            /// <summary>
            /// <para>SERVER -> CLIENT 0xB478</para>
            /// </summary>
            public static readonly MessageID AcademyRankingInfo =
                new(0xB478);

            /// <summary>
            /// <para>SERVER -> CLIENT 0x3C81</para>
            /// </summary>
            public static readonly MessageID AcademyInfo =
                new(0x3C81);

            /// <summary>
            /// <para>SERVER -> CLIENT 0x3C80</para>
            /// Server sends academy update.
            /// </summary>
            public static readonly MessageID AcademyUpdate =
                new(0x3C80);

            /// <summary>
            /// <para>SERVER -> CLIENT 0xB474</para>
            /// Server sends academy leave response.
            /// </summary>
            public static readonly MessageID AcademyLeaveResponse =
                new(0xB474);
            #endregion

            #region Fortress

            /// <summary>
            /// <para>SERVER -> CLIENT 0x385F</para>
            /// Server sends fortress state change notification.
            /// </summary>
            public static readonly MessageID FortressStateChangeNotify =
                new(0x385F);

            #endregion

            /// <summary>
            /// <para>SERVER -> CLIENT 0x3020</para>
            /// Server sends char celestial position update.
            /// </summary>
            public static readonly MessageID CharUpdateCelestialPosition =
                new(0x3020);

            /// <summary>
            /// <para>SERVER -> CLIENT 0x3028</para>
            /// Server sends entity position update.
            /// </summary>
            public static readonly MessageID EntityUpdatePosition =
                new(0x3028);

            /// <summary>
            /// <para>SERVER -> CLIENT 0x30BF</para>
            /// Server sends entity status update (like dead or alive etc).
            /// </summary>
            public static readonly MessageID EntityUpdateState =
                new(0x30BF);

            /// <summary>
            /// <para>SERVER -> CLIENT 0x3057</para>
            /// Server sends entity status update (like damage etc).
            /// </summary>
            public static readonly MessageID EntityUpdateStatus =
                new(0x3057);

            /// <summary>
            /// <para>SERVER -> CLIENT 0xB070</para>
            /// Server sends entity action response (info).
            /// </summary>
            public static readonly MessageID EntityAction =
                new(0xB070);

            /// <summary>
            /// SERVER -> CLIENT 0xB024
            /// Server sends entity angle update info (moving by arrows)
            /// </summary>
            public static readonly MessageID EntityUpdateAngle =
                new(0xB024);

            /// <summary>
            /// SERVER -> CLIENT 0xB023
            /// Server sends entity position update (moving by arrows)
            /// </summary>
            public static readonly MessageID EntityUpdatePositionByArrowMovement =
                new(0xB023);

            /// <summary>
            /// <para>SERVER -> CLIENT 0x3015</para>
            /// Server sends single entity spawn msg.
            /// </summary>
            public static readonly MessageID EntitySpawnSingle =
                new(0x3015);

            /// <summary>
            /// <para>SERVER -> CLIENT 0xB021</para>
            /// Server sends movement response.
            /// </summary>
            public static readonly MessageID MovementResponse =
                new(0xB021);

            /// <summary>
            /// <para>SERVER -> CLIENT 0x3013</para>
            /// Server sends char own data.
            /// </summary>
            public static readonly MessageID CharData =
                new(0x3013);

            /// <summary>
            /// <para>SERVER -> CLIENT 0x34B5</para>
            /// Server informs client about region that he will teleport to (matching teleport image).
            /// </summary>
            public static readonly MessageID CharacterReset =
                new(0x34B5);

            #region Battle Arena

            /// <summary>
            /// <para>SERVER -> CLIENMT 0x34D2</para>
            /// Server sends battle arena state update.
            /// </summary>
            public static readonly MessageID BattleArenaUpdateState =
                new(0x34D2);

            #endregion

            #region Flag World


            /// <summary>
            /// <para>SERVER -> CLIENT 0x34B1</para>
            /// Server sends flag world state update.
            /// </summary>
            public static readonly MessageID FlagWorldUpdateState =
                new(0x34B1);

            #endregion

            #region Party 

            /// <summary>
            /// <para>SERVER -> CLIENT 0xB069</para>
            /// Server sends party matching form result.
            /// </summary>
            public static readonly MessageID PartyMatchingFormResponse =
                new(0xB069);


            /// <summary>
            /// <para>SERVER -> CLIENT 0x3065</para>
            /// Server sends info to player after he joins some party (TODO: Ensure naming is OK).
            /// </summary>
            public static readonly MessageID PartyCreateFromMatching =
                new(0x3065);

            /// <summary>
            /// <para>SERVER -> CLIENT 0x3864</para>
            /// Server sends party update info.
            /// </summary>
            public static readonly MessageID PartyUpdate =
                new(0x3864);

            /// <summary>
            /// <para>SERVER -> CLIENT 0x3865</para>
            /// Server sends packet to player (on join or pt create?)
            /// </summary>
            public static readonly MessageID PartyCreate =
                new(0x3865);

            /// <summary>
            /// <para>SERVER -> CLIENT 0xB06B</para>
            /// Server notifies player with matching record deletion result.
            /// </summary>
            public static readonly MessageID PartyMatchingDeleteResponse =
                new(0xB06B);

            #endregion

            #region COS

            /// <summary>
            /// <para>SERVER -> CLIENT 0xB0CB</para>
            /// Server sends mount state update response to layer.
            /// </summary>
            public static readonly MessageID CosUpdateMountState =
                new(0xB0CB);

            #endregion

            #region Stall

            /// <summary>
            /// <para>SERVER -> CLIENT 0xB0B3</para>
            /// Server sends stall talk response to client.
            /// </summary>
            public static readonly MessageID StallTalkResponse = 
                new MessageID(0xB0B3);

            /// <summary>
            /// <para>SERVER -> CLIENT 0x30B7</para>
            /// Server sends stall action info (like enter/leave stall for ex).
            /// </summary>
            public static readonly MessageID StallActionUpdate =
                new MessageID(0x30B7);

            /// <summary>
            /// <para>SERVER -> CLIENT 0x30B8</para>
            /// Server sends stall create 'response'.
            /// </summary>
            public static readonly MessageID StallCreate =
                new MessageID(0x30B8);

            /// <summary>
            /// <para>SERVER -> CLIENT 0xB0B5</para>
            /// Server sends stall leave response.
            /// </summary>
            public static readonly MessageID StallLeaveResponse =
                new MessageID(0xB0B5);

            /// <summary>
            /// <para>SERVER -> CLIENT 0x30B9</para>
            /// Server sends stall destroy notify/response.
            /// </summary>
            public static readonly MessageID StallDestroy =
                new MessageID(0x30B9);

            /// <summary>
            /// <para>SERVER -> CLIENT 0xB0B1</para>
            /// Server sends stall create response to player.
            /// </summary>
            public static readonly MessageID StallCreateResponse = 
                new MessageID(0xB0B1);

            #endregion

            /// <summary>
            /// <para>SERVER -> CLIENT 0xB034</para>
            /// Server sends item action response to player.
            /// </summary>
            public static readonly MessageID ItemActionResponse =
                new MessageID(0xB034);
        }

        #endregion


    }
}