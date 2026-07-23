using System.Threading;

namespace Phoenix.Network.Profiling
{
    public class NetTrafficMonitor
    {
        private long _bytesReceived;
        private long _bytesSent;
        private int _segmentsReceived;
        private int _segmentsSent;

        public long BytesReceived => Interlocked.CompareExchange(ref _bytesReceived, 0L, 0L);
        public long BytesSent => Interlocked.CompareExchange(ref _bytesSent, 0L, 0L);
        public int SegmentsReceived => Interlocked.CompareExchange(ref _segmentsReceived, 0, 0);
        public int SegmentsSent => Interlocked.CompareExchange(ref _segmentsSent, 0, 0);

        public NetTrafficMonitor()
        {
            _bytesReceived = 0L;
            _bytesSent = 0L;
            _segmentsReceived = 0;
            _segmentsSent = 0;
        }


        public void ReportReceived(int count)
        {
            Interlocked.Add(ref _bytesReceived, count);
            Interlocked.Increment(ref _segmentsReceived);
        }

        public void ReportSent(int count)
        {
            Interlocked.Add(ref _bytesSent, count);
            Interlocked.Increment(ref _segmentsSent);
        }
    }
}
