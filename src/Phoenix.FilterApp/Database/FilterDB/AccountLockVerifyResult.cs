namespace Phoenix.FilterApp.Database.FilterDB
{
    public class AccountLockVerifyResult
    {
        public bool IsSet;
        public bool IsValid;
        public bool TrustLastHwid;
        public bool IsLocked;

        public AccountLockVerifyResult() : this(false, false, false, false)
        {

        }

        public AccountLockVerifyResult(bool isSet, bool isValid, bool trustLastHwid, bool isLocked)
        {
            this.IsSet = isSet;
            this.IsValid = isValid;
            this.TrustLastHwid = trustLastHwid;
            this.IsLocked = isLocked;
        }   
    }
}
