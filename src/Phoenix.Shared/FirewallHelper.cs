using System;
using System.Collections.Generic;
using System.Linq;
using System.Net;
using System.Runtime.CompilerServices;
using NLog;
using WindowsFirewallHelper;
using WindowsFirewallHelper.Addresses;

namespace Phoenix.Shared
{
    public class FirewallHelper
    {
        const string DefaultRuleName = "#Phoenix.FilterApp - Abusers";

        private static readonly Logger Logger = LogManager.GetCurrentClassLogger();
        private static int LastRuleID = 0;

        public static bool AddIpBlock(string ipAddr, string ruleName = DefaultRuleName)
        {

            if (Environment.OSVersion.Platform != PlatformID.Win32NT)
            {
                Logger.Warn("Failed to add windows firewall rule [block {0}, rule name {1}], only supported by Windows platform.",
                    ipAddr, ruleName);
                return false;
            }

            bool result = false;

            try
            {
                IPAddress addr = IPAddress.Parse(ipAddr);
                IFirewall fw = FirewallManager.Instance;


                IFirewallRule rule = fw.Rules.FirstOrDefault(rule => rule.Name == ruleName);
                var sip = new SingleIP(addr);

                //Update old.
                if (rule != null)
                {
                    //Yeah.. this API needs some improvements (WindowsFirewallHelper) -.-
                    List<IAddress> addrs = rule.RemoteAddresses.ToList();
                    if (addrs.Count >= 250)
                    {
                        Logger.Warn("Addrs count {0} (!!!) Change the fw rule name.", addrs.Count);
                    }
                    addrs.Add(sip);
                    rule.RemoteAddresses = addrs.ToArray();
                }
                else
                {
                    //Add new.
                    var newRule = new WindowsFirewallHelper.FirewallRules.FirewallWASRule(
                        ruleName, FirewallAction.Block, FirewallDirection.Inbound, FirewallProfiles.Public);

                    newRule.RemoteAddresses = new SingleIP[]
                    {
                        new SingleIP(addr)
                    };


                    fw.Rules.Add(newRule);
                    return true;

                }
            }
            catch (Exception ex)
            {
                Logger.Warn(ex, "Exception occoured while adding ip block rule ({0} - {1}).",
                    ipAddr, ruleName);
            }
            return result;
        }
    }
}
