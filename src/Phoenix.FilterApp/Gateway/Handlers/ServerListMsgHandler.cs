using System;
using System.Collections.Generic;
using System.Linq;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Gateway;
using Phoenix.Data.Config.GUI;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.FilterApp.Gateway.Session;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Gateway.Handlers
{
    class ServerListMsgHandler : GatewayNetMsgHandler
    {
        #region User auth / agent redirection

        private enum LoginResponseResultCode : byte
        {
            Success = 0x01,
            Error = 0x02,
        }

        #endregion

        private struct FarmInfo
        {
            public byte Index;
            public byte OperationType;
            public string OperationName;

            public FarmInfo(byte index, Message msg)
            {
                Index = index;

                msg.Read(out OperationType);
                OperationName = msg.ReadStringASCII();
            }

            public void ToMessage(in Message msg)
            {
                msg.Write(OperationType);
                msg.WriteStringASCII(OperationName);
            }
        }

        private struct ShardInfo
        {
            public ushort ID;
            public string Name;
            public ushort CurUsers;
            public ushort MaxUsers;
            public bool IsOperating;
            public byte FarmID;

            public ShardInfo(Message msg)
            {
                msg.Read(out ID);
                Name = msg.ReadStringASCII();
                msg.Read(out CurUsers);
                msg.Read(out MaxUsers);
                msg.Read(out IsOperating);
                msg.Read(out FarmID);
            }

            public void ToMessage(in Message msg)
            {
                msg.Write(ID);
                msg.WriteStringASCII(Name);
                msg.Write(CurUsers);
                msg.Write(MaxUsers);
                msg.Write(IsOperating);
                msg.Write(FarmID);
            }
        }

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();
        private static readonly Random Random = new((int)DateTime.Now.Ticks);

        public ServerListMsgHandler(GatewayNetEngine engine) :
            base(engine)
        {
            //Client -> Remote
            engine.MsgHandlerManager.SetHandler(
                this,
                GatewayMsgID.Remote.ServerListResponse,
                GatewayMsgID.Remote.LoginResponse,
                GatewayMsgID.Remote.CaptchaChallenge,
                GatewayMsgID.Client.AuthRequest,
                GatewayMsgID.Remote.ShardListPingResponse
                );
        }

        public override ProxyMsgResult Execute(ProxyEndpoint source, GatewaySession session, Message msg)
        {
            if (msg.ID == GatewayMsgID.Remote.ServerListResponse)
                return HandleServerListResponse(session, msg);

            if (msg.ID == GatewayMsgID.Remote.LoginResponse)
                return HandleLoginResponse(msg, session);

            if (msg.ID == GatewayMsgID.Remote.CaptchaChallenge)
                return HandleCaptchaChallenge(session);

            if (msg.ID == GatewayMsgID.Client.AuthRequest)
                return HandleAuthRequest(session, msg);

            if (msg.ID == GatewayMsgID.Remote.ShardListPingResponse)
                return HandleShardListPingResponse(session, msg);

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleAuthRequest(GatewaySession session, Message msg)
        {
            GuiDependentConfig guiCfg = ConfigManager.GuiDependent;

            msg.Read(out byte locale);
            string username = msg.ReadStringASCII();
            string password = msg.ReadStringASCII();
            msg.Read(out ushort shardID);


            //TODO: Verify if username/pw valid before saving it.


            if (username.Length <= 0 || username.Length > 25)
                return ProxyMsgResult.Disconnect;


            if (SecurityManager.IsSqlInjectionString(username))
            {
                Logger.Error($"Login - username sql inj attempt detected, ip = {session.RemoteAddress} !");
                return ProxyMsgResult.Disconnect;
            }

            ServiceManager.ShardDevModeStates.TryGetValue(
                shardID, out bool isShardInDevMode);

            //25.05.2022 dev mode 
            if (isShardInDevMode)
            {
                bool allowed = DbManager.FilterDB.DevModeLoginCertify(username);

                if (allowed)
                {
                    Logger.Info($"DevMode login bypass [{username}].");
                    return ProxyMsgResult.PassThrough;
                }
                else
                {
                    Logger.Info($"Dev mode certify user - restrict login [{username}].");
                    return ProxyMsgResult.Disconnect;
                }
            }

            if (!guiCfg.EnableLoginPinSystem)
                return ProxyMsgResult.PassThrough;

            bool certified = DbManager.FilterDB.CertifyUser(
                username,
                SecurityManager.GetHashStringMD5(password)
            );

            if (certified)
            {
                //Temporaly save the auth info until the pin is verified.
                session.State.AuthInfo.Locale = locale;
                session.State.AuthInfo.Username = username;
                session.State.AuthInfo.Password = password;
                session.State.AuthInfo.ShardID = shardID;
                session.State.IsPinVerified = false;
                session.State.IsAuthInfoValid = true;


                PinInfoDbRecord pinInfo = DbManager.FilterDB.GetPinInfo(username);

                if (!pinInfo.RecordExists)
                {
                    //TODO: Check if pin needs to be created, etc etc.
                    var pinCreateFormDispReq = new Message(FilterClientMsgID.Remote.FilterClientResp);
                    pinCreateFormDispReq.Write(FilterClientAckMsgType.ShowPinCreateForm);
                    Engine.SendMessage(ProxyEndpoint.Client, session, pinCreateFormDispReq);
                    Logger.Info("Sent pin create form toggle.");
                }
                else
                {
                    //Just pass through for testing..
                    //TODO: Toggle the pin entry form.
                    return ProxyMsgResult.PassThrough;
                }
            }
            else
            {
                session.State.IsAuthInfoValid = false;
                return ProxyMsgResult.PassThrough;
            }


            //TODO: Verify if account blocked coz invalid pin, or needs to be created.

            //Block the packet until pin is verified.
            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleServerListResponse(GatewaySession session, Message msg)
        {
            //Fake player counter.
            GatewayProxyConfig cfg = ConfigManager.GetGatewayProxyConfig(
                Engine.RefServerID
                );

            var farms = new List<FarmInfo>();
            var shards = new List<ShardInfo>();

            bool hasEntry = true;
            byte farmIndex = 0;

            while (msg.Offset < msg.Length && hasEntry)
            {
                msg.Read(out hasEntry);

                if (!hasEntry)
                    break;

                farms.Add(new FarmInfo(farmIndex++, msg));
            }

            hasEntry = true;
            while (msg.Offset < msg.Length && hasEntry)
            {
                msg.Read(out hasEntry);
                if (!hasEntry)
                    break;

                shards.Add(new ShardInfo(msg));
            }

            for (int i = 0; i < shards.Count; i++)
            {
                ShardInfo shard = shards[i];

                GatewayPerShardConfig smCfg = ConfigManager.GetGatewayProxyConfig(Engine.RefServerID).PerShardConfig.FirstOrDefault(
                    config => config.ShardID == shard.ID);

                if (smCfg != null)
                {
                    if (smCfg.EnableShardNameSpoofing)
                        shard.Name = smCfg.ShardName;

                    if ((shard.CurUsers + smCfg.AddFakePlayerCount) > shard.MaxUsers)
                        shard.CurUsers = shard.MaxUsers;
                    else shard.CurUsers = (ushort)(shard.CurUsers + smCfg.AddFakePlayerCount);
                }

                shards[i] = shard;
            }

            //Reconstruct the message.
            var newMsg = new Message(GatewayMsgID.Remote.ServerListResponse);

            foreach (FarmInfo farm in farms)
            {
                //HasEntry flag.
                newMsg.Write<bool>(true);
                farm.ToMessage(newMsg);
            }


            //End of the farm list.
            newMsg.Write<bool>(false);

            foreach (ShardInfo shard in shards)
            {
                //HasEntry flag.
                newMsg.Write<bool>(true);
                shard.ToMessage(newMsg);
            }

            //End of the shard list.
            newMsg.Write<bool>(false);

            Engine.SendMessage(ProxyEndpoint.Client, session, newMsg);

            return ProxyMsgResult.Block;
        }

        //S->C 0xA102
        private ProxyMsgResult HandleLoginResponse(
            Message msg, GatewaySession session
            )
        {
            msg.Read(out LoginResponseResultCode resultCode);

            //Handle additional cases for login if needed here.
            if (resultCode != LoginResponseResultCode.Success)
                return ProxyMsgResult.PassThrough;

            //Handle the agent redirection.
            if (resultCode == LoginResponseResultCode.Success)
            {
                msg.Read(out uint token);
                msg.ReadStringASCII(out string sourceAddress);
                msg.Read(out ushort sourcePort);

                //Find matching redirection rule.
                List<RedirectionRule> rules = Engine.Config.RedirectionRules.Where(
                    rule => rule.Type == RedirectionRuleType.AgentServer && rule.SourceAddress == sourceAddress && rule.SourcePort == sourcePort
                    ).ToList();

                if (rules.Count == 0)
                {
                    Logger.Error(
                        $"No agent redirection rule found for source address [{sourceAddress}] port [{sourcePort}]"
                        );

                    return ProxyMsgResult.Disconnect;
                }

                //Pick random rule that matches.
                RedirectionRule rule = rules[Random.Next() % rules.Count];

                var newMsg = new Message(GatewayMsgID.Remote.LoginResponse);
                newMsg.Write(resultCode);
                newMsg.Write(token);
                newMsg.WriteStringASCII(rule.TargetAddress);
                newMsg.Write(rule.TargetPort);


                Engine.SendMessage(ProxyEndpoint.Client, session, newMsg);

                return ProxyMsgResult.Block;
            }

            return ProxyMsgResult.PassThrough;
        }


        //S->C 0x2322
        private ProxyMsgResult HandleCaptchaChallenge(
            GatewaySession session
            )
        {
            CaptchaConfig cfg = ConfigManager.Captcha;
            if (!cfg.Enabled)
                return ProxyMsgResult.PassThrough;

            var answer = new Message(GatewayMsgID.Client.CaptchaAnswer);
            answer.WriteStringASCII(cfg.Value);

            Engine.SendMessage(ProxyEndpoint.Remote, session, answer);

            return ProxyMsgResult.Block;
        }

        private ProxyMsgResult HandleShardListPingResponse(GatewaySession session, Message msg) => ProxyMsgResult.Block;

    }
}