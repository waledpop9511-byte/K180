using System;
using System.Net;
using System.Net.Sockets;
using Phoenix.Shared;

namespace Phoenix.Network.Extensions
{
    public static class SocketExtensions
    {
        public static void CloseNoThrow(this Socket socket)
        {
            if (socket == null)
                return;

            var executor = new SafeTryBlockExecutor(false, new Action[]
            {
                () => socket?.Shutdown(SocketShutdown.Both),
                () => socket?.Close()
            });

            executor.Execute();
        }

        public static string GetRemoteAddressString(this Socket socket)
        {
            string res = "<unknown>";

            try
            {
                res = (socket.RemoteEndPoint as IPEndPoint).Address.ToString();
            }
            catch (Exception ex)
            {

            }
            return res;
        }
    }
}
