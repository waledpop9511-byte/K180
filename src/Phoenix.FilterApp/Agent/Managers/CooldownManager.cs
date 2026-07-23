using System;
using Phoenix.Data.Config.Agent;
using Phoenix.FilterApp.Agent.Session;
using Phoenix.FilterApp.Managers;

namespace Phoenix.FilterApp.Agent.Managers
{
    class CooldownManager
    {
        public static bool IsOnBattleState(AgentSession session
            )
        {
            CooldownConfig config = ConfigManager.Cooldowns;

            //Seconds elapsed since last action request.
            double elapsedSeconds = DateTime.Now.Subtract(session.State.LastBattleTime).TotalSeconds;

            return (elapsedSeconds < config.BattleStateCooldownSec);
        }
    }
}
