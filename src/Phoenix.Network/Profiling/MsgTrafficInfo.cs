using System;
using System.Diagnostics;
using System.Text;
using System.Threading;
using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.Network.Profiling
{
    [DebuggerDisplay("{ToString()}")]
    public class MsgTrafficInfo
    {
        private int _handledCount;
        private long _elapsedTicks;

        public readonly MessageID ID;

        public int HandledCount => Interlocked.CompareExchange(ref _handledCount, 0, 0);
        public long ElapsedTicks => Interlocked.CompareExchange(ref _elapsedTicks, 0, 0);

        public MsgTrafficInfo(MessageID id)
        {
            ID = id;

            _handledCount = 0;
            _elapsedTicks = 0;
        }

        private MsgTrafficInfo()
        {

        }

        public void ReportHandled(int elapsedTicks)
        {
            Interlocked.Increment(ref _handledCount);
            Interlocked.Add(ref _elapsedTicks, elapsedTicks);
        }

        public void Reset()
        {
            Interlocked.Exchange(ref _elapsedTicks, 0);
            Interlocked.Exchange(ref _handledCount, 0);
        }

        public override string ToString()
        {
            var sb = new StringBuilder();

            double elapsedMs = TimeSpan.FromTicks(ElapsedTicks).TotalMilliseconds;

            sb.AppendFormat("ID = 0x{0:X4}, ticks = {1:N0} ({2:N0}ms), handled count = [{3:N0}]",
                ID.Value, ElapsedTicks, elapsedMs, HandledCount);


            return sb.ToString();
        }
    }
}
