namespace Phoenix.FilterApp
{
    public static class TypeIdExtensions
    {
        #region Unused, TID related
        /*
        //if(tid1 == 3 && tid2 == 1)... then check this (tid3)
        private static readonly byte[] ItemIsEquipmentCases =
            new byte[]
            {
                1,      //Clothes (ch garment)
                2,      //Clothes (ch protector)
                3,      //Clothes (ch armor)
                4,      //Shield  (ch/eu)
                5,      //Accessory (ch)
                6,      //Weapon
                7,      //Trader / FRPVP voucher and such
                9,      //Clothes (eu robe)
                10,     //Clothes (eu light armor)
                11,     //Clothes (eu heavy armor)
                12,     //Accessory (eu)
                13,     //Avatar (hat, dress, attach, flag)
                14      //Nasrun (Devil Spirit)
            };

        private static readonly byte[] EquipItemIsCosCases =
            new byte[]
            {
                1,      //Attack pet
                2,      //Transport
                3,      //Magic cube (??)
            };

        private static readonly byte[] EquipItemIsEtcCases =
        {
                1,      //Potions
                2,      //Pills
                3,      //Scrolls
                4,      //Ammunition
                5,      //Currency
                6,      //Firework
                7,      //Campfire
                8,      //Trade goods
                9,      //Quest and event items
                10,     //Alchemy items #1
                11,     //Alchemy items #2
                12,     //Other, like merc scrolls, guild emblem scrolls, FGW holes
                13,     //Special (skill edit potion, premium etc)
                14,     //Magic pop
                15,     //Monster generation (pandora, mob summob for party use)
                16      //Fellow pet system related, not on vsro?
        };
        */

        //1 = Equip
        //2 = COS
        //3 = ETC

        #endregion

        //Has 3 huge item groups, at least the ones we are itnerested in.
        public static bool IsItem(this TypeID tid) =>
            (tid.First == 3);

        public static bool IsEquipmentItem(this TypeID tid) =>
            (tid.IsItem() && tid.Second == 1);

        public static bool IsEtcItem(this TypeID tid) =>
           (tid.IsItem() && tid.Second == 3);


        #region Equipment related

        public static bool IsAvatarItem(this TypeID tid) =>
            (tid.IsEquipmentItem() && tid.Third == 13);

        public static bool IsDevilSpiritItem(this TypeID tid) =>
            (tid.IsEquipmentItem() && tid.Third == 14);

        #endregion

        #region COS related

        public static bool IsCosItem(this TypeID tid) =>
            (tid.IsItem() && tid.Second == 2);

        public static bool IsAttackPetItem(this TypeID tid) =>
            (tid.IsCosItem() && tid.Third == 1 && tid.Fourth == 1);

        public static bool IsGrabPetItem(this TypeID tid) =>
            (tid.IsCosItem() && tid.Third == 1 && tid.Fourth == 2);


        #endregion

        #region ETC related
        public static bool IsEtcGachaCardItem(this TypeID tid) =>
            (tid.IsEtcItem() && tid.Third == 14 && tid.Fourth == 2);

        public static bool IsEtcMagicStone(this TypeID tid) =>
            (tid.IsEtcItem() && tid.Third == 11 && tid.Fourth == 1);

        public static bool IsEtcAttributeStone(this TypeID tid) =>
            (tid.IsEtcItem() && tid.Third == 11 && tid.Fourth == 2);

        #endregion
    }
}
