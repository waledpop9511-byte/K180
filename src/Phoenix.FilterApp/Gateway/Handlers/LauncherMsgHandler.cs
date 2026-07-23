using System;
using System.Collections.Generic;
using System.Linq;
using System.Threading.Tasks;
using NLog;
using Phoenix.Data.Config;
using Phoenix.Data.Config.Protection;
using Phoenix.FilterApp.Gateway.Session;
using Phoenix.FilterApp.Managers;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Gateway.Handlers
{

    class LauncherMsgHandler : GatewayNetMsgHandler
    {
        #region Patch / download server

        private enum PatchInfoRequestResultCode : byte
        {
            Success = 0x01,
            Error = 0x02,
        }

        private enum PatchInfoRequestResultSubCode : byte
        {
            InvalidVersion = 1,
            Update = 2,
            NotInService = 3,
            AbnormalModule = 4,
            PatchDisabled = 5,
        }

        #endregion

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();
        private static readonly Random Random = new((int)DateTime.Now.Ticks);

        public LauncherMsgHandler(GatewayNetEngine engine) :
            base(engine)
        {
            //Remote -> Client
            engine.MsgHandlerManager.SetHandler(
                this,
              GatewayMsgID.Remote.PatchInfoResponse
              //GatewayMsgID.Remote.ArticleListResponse
              );
        }

        public override ProxyMsgResult Execute(ProxyEndpoint source, GatewaySession session, Message msg)
        {
            if (msg.ID == GatewayMsgID.Remote.PatchInfoResponse)
                return HandlePatchInfoResponse(msg, session);

            //if (msg.ID == GatewayMsgID.Remote.ArticleListResponse)
            //    return await HandleArticleListResponseAsync(msg, session);

            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleArticleListResponse(Message msg, GatewaySession session)
        {
           
            return ProxyMsgResult.PassThrough;
        }

        //S->C 0xA100
        private ProxyMsgResult HandlePatchInfoResponse(
            Message msg, GatewaySession session
            )
        {
            //Should be ok to handle the connection total count... 

            int connsFromIp = SecurityManager.GetTotalConnsFromRemoteAddress(
              session.RemoteAddress
              );

            ProtectionConfig protectionCfg = ConfigManager.Protection;

            int ipLimit = protectionCfg.MaxConnsPerIP;

            if (protectionCfg.EnableMaxConnsPerIpOverrideSys && ipLimit != 0)
            {
                //IsOverriden : Custom limit value
                KeyValuePair<bool, int> overrideInfo =
                    DbManager.FilterDB.IpLimitOverrideGetInfo(session.RemoteAddress);

                //The override is enabled for this IP address, apply custom limit.
                if (overrideInfo.Key == true)
                    ipLimit = overrideInfo.Value;
            }


            if (connsFromIp > ipLimit && ipLimit != 0)
                return ProxyMsgResult.Disconnect;

            msg.Read(out PatchInfoRequestResultCode resultCode);

            if (resultCode == PatchInfoRequestResultCode.Success)
                return ProxyMsgResult.PassThrough;

            msg.Read(out PatchInfoRequestResultSubCode subResultCode);

            if (subResultCode == PatchInfoRequestResultSubCode.Update)
            {
                msg.ReadStringASCII(out string sourceAddress);
                msg.Read(out ushort sourcePort);
                msg.Read(out uint curVersion);

                //Find matching redirection rule.
                List<RedirectionRule> rules = Engine.Config.RedirectionRules.Where(
                    rule => rule.Type == RedirectionRuleType.DownloadServer && rule.SourceAddress == sourceAddress && rule.SourcePort == sourcePort
                    ).ToList();

                if (rules.Count == 0)
                {
                    Logger.Error(
                        $"No download server redirection rule found for source address [{sourceAddress}] port [{sourcePort}]"
                        );

                    return ProxyMsgResult.Disconnect;
                }

                //Pick random rule that matches.
                RedirectionRule rule = rules[Random.Next() % rules.Count];

                var newMsg = new Message(GatewayMsgID.Remote.PatchInfoResponse, massive: true);
                newMsg.Write(resultCode);
                newMsg.Write(subResultCode);
                newMsg.WriteStringASCII(rule.TargetAddress);
                newMsg.Write(rule.TargetPort);
                newMsg.Write(curVersion);

                var remainData = new Memory<byte>(new byte[msg.Length - msg.Offset]);
                msg.Read(remainData.Span);
                newMsg.Write<byte>(remainData.Span);

                Engine.SendMessage(ProxyEndpoint.Client, session, newMsg);

                return ProxyMsgResult.Block;
            }

            return ProxyMsgResult.PassThrough;
        }
    }
}
