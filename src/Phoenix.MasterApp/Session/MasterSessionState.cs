namespace Phoenix.MasterApp.Session
{
    public class MasterSessionState
    {
        public DateTime LastPingAckTime;

        public bool IsAuthValid;
        public int RefClientID;
        public string ModuleName;



        public MasterSessionState()
        {
            this.LastPingAckTime = DateTime.MinValue;
            this.IsAuthValid = false;
            this.RefClientID = -1;
            this.ModuleName = "<None>";
        }
    }
}
