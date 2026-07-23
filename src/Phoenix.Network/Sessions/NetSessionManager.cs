using System;
using System.Collections.Concurrent;
using System.Collections.Generic;
using System.Linq;
using NLog;
using Phoenix.Shared.Threading;

namespace Phoenix.Network.Sessions
{
    public class NetSessionManager<TSession>
        where TSession : class, INetSession, new()
    {
        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        private readonly ThreadSafeIdGenerator _idGenerator;
        private readonly INetSessionFactory _sessionFactory;

        protected readonly ConcurrentDictionary<int, TSession> Sessions;

        public int SessionCount => Sessions.Count;

        public event Action<TSession> SessionCreated;
        public event Action<TSession> SessionDestroyed;

        public NetSessionManager(INetSessionFactory sessionFactory)
        {
            _idGenerator = new ThreadSafeIdGenerator(allowOverflow: true);
            _sessionFactory = sessionFactory;

            Sessions = new ConcurrentDictionary<int, TSession>();
            SessionCreated += (session) => { };
            SessionDestroyed += (session) => { };
        }

        public TSession CreateSession()
        {
            int id = _idGenerator.Next();

            //Create the session and do basic config on it.
            TSession session = _sessionFactory.Create<TSession>();
            session.SetID(id);


            Sessions[id] = session;
            SessionCreated(session);

            return session;
        }

        public void DestroySession(int id)
        {
            //Unexisting session?.
            if (!Sessions.TryRemove(id, out TSession session))
                return;

            SessionDestroyed(session);
        }

        public bool TryGetSessionById(out TSession session, int id) =>
            Sessions.TryGetValue(id, out session);

        public ICollection<TSession> GetAllSessions() => Sessions.Values;

        public void DestroySession(in TSession session) =>
            DestroySession(session.ID);

        public void DestroyAllSessions() =>
            Sessions.Values.ToList().ForEach(session => DestroySession(session));
    }
}
