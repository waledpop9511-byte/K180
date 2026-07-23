using System.IO;
using System.Security.Cryptography;
using System.Text;
using NLog;
using Phoenix.Network.Protocol.Messaging;

namespace Phoenix.FilterApp.Agent.Managers
{
    public class HwidInfo
    {
        public string Hwid { get; init; }
        public string DynInfoHash { get; init; }

        public string ExtToolHash { get; init; }

        public bool IsExtTool { get; init; }

    }

    class HwidManager
    {
        const int nRealDllVer = 100;

        public const int Seed1 = 518711858;
        public const int Seed2 = 961875990;
        public const int Seed3 = 782053655;
        public const int HwidLenMin = 17383;

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();

        public static bool TryParse(out HwidInfo result, in Message msg)
        {
            result = default;

            //Hwid
            string hwid = string.Empty;

            msg.Read(out ushort hwidLen);
            hwidLen -= HwidLenMin;

            if (hwidLen <= 0)
            {
                Logger.Warn("Possible HWID abuser detected (hwid real len <= 0)");
                return false;
            }

            for (int i = 0; i < hwidLen; i++)
            {
                msg.Read(out char ch);
                hwid += ch;
            }

            //Dynamic hash
            string dynInfoHash = msg.ReadStringASCII();

            msg.Read(out bool isExtTool);

            //bIsExternalTool, dynHwidInfo[14]
            string extToolHash = msg.ReadStringASCII();

            result = new HwidInfo()
            {
                Hwid = hwid,
                DynInfoHash = dynInfoHash,
                ExtToolHash = extToolHash,
                IsExtTool = isExtTool
            };


            msg.Seek(36, SeekOrigin.Current);
            if (msg.RemainRead == 0)
            {
                Logger.Warn($"Invalid DLL version - before dll ver info");
                return false;
            }

            msg.Read(out int nDllVer);

            if (nRealDllVer != nDllVer)
            {
                Logger.Warn($"Invalid DLL version - nRealDllVer = {nRealDllVer}, client = {nDllVer}.");
                return false;
            }

            //Logger.Info($"[debug] HWID = {result.Hwid}, dynInfoHash = {result.DynInfoHash}");
            return true;
        }


        public static string ComputeHash(in object value)
        {
            MD5CryptoServiceProvider mdCryptoProvider = new();
            byte[] bytes = ASCIIEncoding.ASCII.GetBytes(value.ToString().ToLower());
            byte[] hashBytes = mdCryptoProvider.ComputeHash(bytes);
            var sb = new StringBuilder();

            foreach (var bt in hashBytes)
                sb.Append(bt.ToString("x2"));

            return sb.ToString();
        }
    }
}
