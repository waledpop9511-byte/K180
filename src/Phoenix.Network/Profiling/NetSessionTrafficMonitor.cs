using System;
using System.Collections.Generic;

namespace Phoenix.Network.Profiling
{
    public enum NetSessionTrafficMetricType
    {
        PacketsSentPerSec,
        BytesSentPerSec,
    }

    internal class NetSessionTrafficSample
    {
        public long Value { get; set; }
        public uint SampleCount { get; set; }
        public long StartTime { get; set; }
    }

    //TODO: Reset the timer every lets say 10 seconds so the statistics are more accurate?
    //The sample count is used to make statistics much more accurate.
    public class NetSessionTrafficMonitor
    {
        private const int MetricsIntervalMs = 1000;
        private const int MetricsResetStepInterval = 10;
        private readonly Dictionary<NetSessionTrafficMetricType, NetSessionTrafficSample> _trafficInfos;

        public NetSessionTrafficMonitor()
        {
            _trafficInfos = new();

            foreach (var type in Enum.GetValues<NetSessionTrafficMetricType>())
                _trafficInfos[type] = new NetSessionTrafficSample();

        }

        public void Start()
        {
            foreach (var type in Enum.GetValues<NetSessionTrafficMetricType>())
                _trafficInfos[type].StartTime = Environment.TickCount64;
        }

        public void Stop()
        {
        }

        public void Report(NetSessionTrafficMetricType type, long value) =>
            _trafficInfos[type].Value += value;

        public long GetMetric(NetSessionTrafficMetricType type)
        {
            ++_trafficInfos[type].SampleCount;

            long elapsedMilliseconds = (Environment.TickCount64 - _trafficInfos[type].StartTime);
            long res = 0;

            if (elapsedMilliseconds > 0)
                res = (_trafficInfos[type].Value * MetricsIntervalMs) / elapsedMilliseconds;

            if (_trafficInfos[type].SampleCount % MetricsResetStepInterval == 0)
                Reset(type);

            return res;
        }

        public void Reset(NetSessionTrafficMetricType type)
        {
            long diff = (Environment.TickCount64 - _trafficInfos[type].StartTime);

            if (diff < MetricsIntervalMs)
                return;

            _trafficInfos[type].Value = 0L;
            _trafficInfos[type].StartTime = Environment.TickCount64;
        }
    }
}
