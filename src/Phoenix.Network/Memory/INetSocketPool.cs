using System.Net.Sockets;

namespace Phoenix.Network.Memory
{
    public interface INetSocketPool
    {
        public Socket Take();
        public void Return(Socket socket);
    }
}
