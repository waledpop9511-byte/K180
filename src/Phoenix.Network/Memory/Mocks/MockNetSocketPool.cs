using System.Net.Sockets;
using Phoenix.Network.Extensions;

namespace Phoenix.Network.Memory.Mocks
{
    public class MockNetSocketPool : INetSocketPool
    {
        public static readonly MockNetSocketPool Shared =
            new();

        public MockNetSocketPool()
        {
        }

        public Socket Take()
        {
            Socket socket = NetHelper.CreateTcpSocket();

            socket.ReceiveBufferSize = 4096;
            socket.SendBufferSize = 0;
            socket.NoDelay = true;
            socket.Blocking = false;
            return socket;
        }

        public void Return(Socket socket)
        {
            socket.CloseNoThrow();
        }
    }
}
