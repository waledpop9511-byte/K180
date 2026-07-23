using System;
using System.Collections.Generic;
using System.Linq;
using System.Net;
using System.Net.NetworkInformation;
using System.Net.Sockets;
using Phoenix.Network.Extensions;
using Phoenix.Shared;

namespace Phoenix.Network
{
    public static class NetHelper
    {
        public static Socket CreateTcpSocket() =>
            new(AddressFamily.InterNetwork, SocketType.Stream, ProtocolType.Tcp);

        public static bool TryGetIpEndpoint(out IPEndPoint result, string address, int port)
        {
            result = null;

            if (!IPAddress.TryParse(address, out IPAddress ipAddr))
            {
                ipAddr = Dns.GetHostEntry(address).AddressList.FirstOrDefault(
                    entry => entry.AddressFamily == AddressFamily.InterNetwork);

                if (ipAddr == null)
                    return false;
            }


            result = new IPEndPoint(ipAddr, port);
            return true;
        }


        public static bool TryBindAndStartListening(Socket socket, IPEndPoint endpoint, int backlog)
        {
            var actions = new Action[]
            {
                () => socket.Bind(endpoint),
                () => socket.Listen(backlog)
            };

            var executor = new SafeTryBlockExecutor(false, actions);
            return executor.Execute() == actions.Length;
        }

        public static bool TryBindAndStartListening(Socket socket, string address, int port, int backlog)
        {
            if (!NetHelper.TryGetIpEndpoint(out IPEndPoint endpoint, address, port))
                return false;

            return TryBindAndStartListening(socket, endpoint, backlog);
        }

        public static bool TryGetConnInfosByRemoteIP(out List<TcpConnectionInformation> result, string address)
        {
            result = null;

            try
            {
                NetworkInterface[] interfaces = NetworkInterface.GetAllNetworkInterfaces();
                IPGlobalProperties ipGlobalProps = IPGlobalProperties.GetIPGlobalProperties();
                result = ipGlobalProps.GetActiveTcpConnections().Where(
                    conn => conn.RemoteEndPoint.Address.ToString() == address
                    ).ToList();
            }
            catch (Exception ex)
            {
                return false;
            }

            return true;
        }

        public static bool TryGetConnInfosByLocalPort(out List<TcpConnectionInformation> result, int port)
        {
            result = null;

            try
            {
                NetworkInterface[] interfaces = NetworkInterface.GetAllNetworkInterfaces();
                IPGlobalProperties ipGlobalProps = IPGlobalProperties.GetIPGlobalProperties();
                result = ipGlobalProps.GetActiveTcpConnections().Where(
                    conn => conn.LocalEndPoint.Port == port).ToList();
            }
            catch (Exception ex)
            {
                return false;
            }

            return true;
        }

        //states = states of tcp connections that we are looking for.
        public static bool TryGetTcpConnCountByRemoteIP(out int result, string address, params TcpState[] states)
        {
            result = 0;

            if (!NetHelper.TryGetConnInfosByRemoteIP(out List<TcpConnectionInformation> connInfos, address))
                return false;

            result = connInfos.Count(connInfo => states.Any(state => connInfo.State == state));
            return true;
        }

        public static bool TryGetTcpConnCountByRemoteIpToLocalPort(out int result, string remoteAddr, int localPort, params TcpState[] states)
        {
            result = 0;

            if (!NetHelper.TryGetConnInfosByLocalPort(out List<TcpConnectionInformation> connsToLocalPort, localPort))
                return false;

            result = connsToLocalPort.Count(
                conn => states.Any(state => state == conn.State) &&
                conn.RemoteEndPoint.Address.ToString() == remoteAddr
                );

            return true;
        }

        public static bool ConnectWithTimeout(Socket socket, IPEndPoint ep, int timeout)
        {
            try
            {
                var iar = socket.BeginConnect(ep, null, null);
                if (iar.AsyncWaitHandle.WaitOne(timeout))
                {
                    socket.EndConnect(iar);
                    return true;
                }
            }
            catch { }
            socket.CloseNoThrow();

            return false;
        }
    }
}
