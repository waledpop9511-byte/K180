using System;
using System.Collections.Generic;
using NLog;

namespace Phoenix.Shared
{
    //Executes all methods in the queue (execution continues even if one of handlers fails).
    public class SafeTryBlockExecutor
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private readonly bool _reportErrors;
        private readonly Queue<Action> _actions;

        public SafeTryBlockExecutor(bool reportErrors, params Action[] actions)
        {
            _reportErrors = reportErrors;
            _actions = new Queue<Action>(actions);
        }

        private SafeTryBlockExecutor()
        {

        }

        public int Execute()
        {
            int succeededExecCount = 0;

            foreach (Action action in _actions)
            {
                try
                {
                    action.Invoke();
                    ++succeededExecCount;
                }
                catch (Exception ex)
                {
                    //NOTE: Wont work well for lambdas.
                    if (_reportErrors)
                        Logger.Debug(ex, $"Safe try block execution failed, method name = [{action.Method.Name}].");
                }
            }

            return succeededExecCount;
        }
    }
}
