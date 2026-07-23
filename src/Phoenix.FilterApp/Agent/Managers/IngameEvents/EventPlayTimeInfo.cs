using System;
using System.Collections.Concurrent;

namespace Phoenix.FilterApp.Agent.Managers.IngameEvents
{
    //Used by CustomIngameEventManager for example.
    public class EventPlayTimeInfo
    {
        private readonly ConcurrentDictionary<string, TimeSpan> _hwidTotalPlayTimes;
        private readonly ConcurrentDictionary<string, TimeSpan> _hwidPlayTimesForChRace;
        private readonly ConcurrentDictionary<string, TimeSpan> _hwidPlayTimesForEuRace;

        public EventPlayTimeInfo()
        {
            _hwidTotalPlayTimes = new();
            _hwidPlayTimesForChRace = new();
            _hwidPlayTimesForEuRace = new();
        }

        public void UpdateByHwid(string hwid, TimeSpan addTime)
        {
            //Increase old.
            if (_hwidTotalPlayTimes.ContainsKey(hwid))
            {
                _hwidTotalPlayTimes[hwid] = _hwidTotalPlayTimes[hwid].Add(addTime);
                return;
            }

            //First time.
            _hwidTotalPlayTimes[hwid] = addTime;
        }

        public void UpdateByRace(string hwid, GameObjRace race, TimeSpan addTime)
        {
            ConcurrentDictionary<string, TimeSpan> dict = (race == GameObjRace.China) ?
                _hwidPlayTimesForChRace : _hwidPlayTimesForEuRace;

            //Increase old.
            if (dict.ContainsKey(hwid))
            {
                dict[hwid] = dict[hwid].Add(addTime);
                return;
            }

            //First time.
            dict[hwid] = addTime;
        }

        public TimeSpan GetTotalPlayTimeForHwid(string hwid) =>
            _hwidTotalPlayTimes.ContainsKey(hwid) ? _hwidTotalPlayTimes[hwid] : TimeSpan.Zero;

        public TimeSpan GetPlayTimeForRace(string hwid, GameObjRace race)
        {
            ConcurrentDictionary<string, TimeSpan> dict = (race == GameObjRace.China) ?
                _hwidPlayTimesForChRace : _hwidPlayTimesForEuRace;

            return dict.ContainsKey(hwid) ? dict[hwid] : TimeSpan.Zero;
        }

        public void ResetByHwid(string hwid)
        {
            if (_hwidTotalPlayTimes.ContainsKey(hwid))
                _hwidTotalPlayTimes[hwid] = TimeSpan.Zero;

            if (_hwidPlayTimesForChRace.ContainsKey(hwid))
                _hwidPlayTimesForChRace[hwid] = TimeSpan.Zero;

            if (_hwidPlayTimesForEuRace.ContainsKey(hwid))
                _hwidPlayTimesForEuRace[hwid] = TimeSpan.Zero;
        }

        public void Reset()
        {
            _hwidTotalPlayTimes.Clear();
            _hwidPlayTimesForChRace.Clear();
            _hwidPlayTimesForEuRace.Clear();
        }
    }
}
