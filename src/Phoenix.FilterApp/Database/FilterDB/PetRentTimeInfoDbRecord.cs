namespace Phoenix.FilterApp.Database.FilterDB
{
    public class PetRentTimeInfoDbRecord
    {
        // public int ID { get; set; }
        public int State { get; set; }
        public int RefCharID { get; set; }
        public int RentEndTime { get; set; }
        public string PetName { get; set; }

        public PetRentTimeInfoDbRecord()
        {
            PetName = string.Empty;
        }
    }
}
