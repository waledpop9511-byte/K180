using System.Threading.Tasks;
using NLog;
using Phoenix.FilterApp.Agent.Managers;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Database.FilterDB;
using Phoenix.Network.Protocol.Messaging;
using Phoenix.Network.Proxy;

namespace Phoenix.FilterApp.Agent.Handlers
{
    public enum FortressManagerAction : byte
    {
        OpenTaxManager = 0,
        ChangeTaxManager = 1,
        TaxLevying = 2,
        EmpliyingNPC = 3,
        JobsOnFortress = 5,
        ItemProductionDialog = 13,
        ItemProductionCreate = 14,
        ItemProductionCancel = 15,
        ItemProductionComplete = 16,
        TrainingDialog = 17,
        TrainingDialogCreate = 18,
        TrainingDialogCancel = 19,
        TrainingDialogComplete = 20,
        OpenCloseGate = 21,
        StructureManager = 24,
        GuildIntroductionOpen = 25,
        GuildIntroductionUpdate = 26,
        GuildUsageHistory = 27,
        FortressWarBuffs = 28,
        FortressInstanceDungeonDialog = 29,
        FortressInstanceDungeonCreate = 30,
        FortressInstanceDungeonEnter = 31,
    }

    enum FortressAction : byte
    {
        List = 0,
        BeginIn30 = 1,
        Begin = 2,
        EndIn30 = 3,
        EndIn20 = 4,
        EndIn10 = 5,
        Ended = 6,
        Occupied = 8,
        WarEndIn1 = 9,
        StructureUpdate = 15,
        RewardHasBeenGiven = 19,

        TaxPeriod = 49
    }

    sealed class FortressMsgHandler : AgentNetMsgHandler
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public FortressMsgHandler(AgentNetEngine engine) :
            base(engine)
        {
            engine.MsgHandlerManager.SetHandler(
                this,
                AgentMsgID.Client.FortressManagerActionRequest,
                AgentMsgID.Remote.FortressStateChangeNotify
          );
        }

#pragma warning disable CS1998 // Async method lacks 'await' operators and will run synchronously
        public override ProxyMsgResult Execute(
#pragma warning restore CS1998 // Async method lacks 'await' operators and will run synchronously
            ProxyEndpoint source, AgentSession session, Message msg
            )
        {
            if (msg.ID == AgentMsgID.Client.FortressManagerActionRequest)
                return HandleFortressActionRequest(session, msg);

            if (msg.ID == AgentMsgID.Remote.FortressStateChangeNotify)
                return HandleFortressStateChangeNotify(msg);

            Logger.Debug($"{nameof(FortressMsgHandler)} -> handler assigned, but not dispatched in {nameof(Execute)} !, MsgID = 0x{msg.ID.Value:X4}");
            //Any other action should be OK (exploit wise)
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleFortressStateChangeNotify(Message msg)
        {
            msg.Read(out FortressAction action);

            switch (action)
            {
                case FortressAction.Begin:
                    FortressManager.SetFortressState(RegionType.HotanFortress, true);
                    FortressManager.SetFortressState(RegionType.JanganFortress, true);
                    FortressManager.SetFortressState(RegionType.BanditFortress, true);
                    break;
                case FortressAction.Ended:
                    FortressManager.SetFortressState(RegionType.HotanFortress, false);
                    FortressManager.SetFortressState(RegionType.JanganFortress, false);
                    FortressManager.SetFortressState(RegionType.BanditFortress, false);
                    break;
            }
            return ProxyMsgResult.PassThrough;
        }

        private ProxyMsgResult HandleFortressActionRequest(AgentSession session, Message msg)
        {
            msg.Read(out uint npcGameID);
            msg.Read(out FortressManagerAction action);

            //We are looking for action id 26.
            if (action == FortressManagerAction.GuildIntroductionUpdate)
            {
                msg.Read(out uint fortressID);

                ProxyMsgResult result = FortressManager.HandleFortIntroductionMsgUpdateRequest(
                    session, msg.ReadStringASCII()
                    );

                //Whoops, prolly a sql injection has been detected.
                if (result != ProxyMsgResult.PassThrough)
                    return result;
            }

            return ProxyMsgResult.PassThrough;
        }
    }
}
