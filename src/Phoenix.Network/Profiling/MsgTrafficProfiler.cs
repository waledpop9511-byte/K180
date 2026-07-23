using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Linq;
using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.Network.Profiling
{
    public class MsgTrafficProfiler
    {
        private readonly ConcurrentDictionary<MessageID, MsgTrafficInfo> _msgTrafficInfo;

        public MsgTrafficProfiler()
        {
            _msgTrafficInfo = new ConcurrentDictionary<MessageID, MsgTrafficInfo>();
        }

        public MsgTrafficInfo GetTrafficInfo(MessageID id)
        {
            if (!_msgTrafficInfo.TryGetValue(id, out MsgTrafficInfo result))
            {
                result = new MsgTrafficInfo(id);
                _msgTrafficInfo[id] = result;
            }

            return result;
        }

        public void ReportHandled(MessageID id, int elapsedTicks) =>
            GetTrafficInfo(id).ReportHandled(elapsedTicks);

        public ICollection<MsgTrafficInfo> GetAll() => _msgTrafficInfo.Values;

        public int GetTotalHandledCount() => _msgTrafficInfo.Values.Sum(item => item.HandledCount);
        public int GetTotalElapsedTicks() => (int)_msgTrafficInfo.Values.Sum(item => item.ElapsedTicks);

        public int GetAverageMsgProcessTimeTicks() =>
            _msgTrafficInfo.Count > 0 ? (int)_msgTrafficInfo.Values.Average(item => item.ElapsedTicks) : 0;

        public void Reset() => _msgTrafficInfo.ToList().ForEach(kvp => kvp.Value.Reset());
    }
}
