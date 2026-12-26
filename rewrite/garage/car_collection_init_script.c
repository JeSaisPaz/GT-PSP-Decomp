/* GT PSP EBOOT 0x000183e8 - register the MCarCollection script class members. */
#include "gtgarage.h"

extern char DAT_00570fd0[];
extern char DAT_004f2f14[];
extern char DAT_004f2f24[];
extern char DAT_004951c8[];
extern const char s_addCar_00494f94[];
extern const char s_removeCar_00494f9c[];
extern const char s_rideCar_00494fa8[];
extern const char s_getFlg_00494fb0[];
extern const char s_setFlg_00494fb8[];
extern const char s_getRidingCar_00494fc0[];
extern const char s_hasCar_00494fd0[];
extern const char s_getCarCount_00494fd8[];
extern const char s_getHavingColorList_00494fe4[];
extern const char s_getOneCarMax_00494ff8[];
extern const char s_getMyAllCarCount_00495008[];
extern const char s_getMyCarTypeCount_0049501c[];
extern const char s_getAllCarTypeCount_00495030[];
extern const char s_getRecentlyRodeCars_00495044[];
extern const char s_getNewlyGainedCars_00495058[];
extern const char s_getCarsForMenu_0049506c[];
extern const char s_addFrom_0049507c[];
extern const char s_getDiffInfo_00495084[];
extern const char s_listup_00495090[];
extern const char s_getListupCount_00495098[];
extern const char s_removeFavorite_004950a8[];
extern const char s_hasFavorite_004950b8[];
extern const char s_getFavorite_004950c4[];
extern const char s_getFavoriteByIndex_004950d0[];
extern const char s_getIndexFavorite_004950e4[];
extern const char s_pushFavorite_004950f8[];
extern const char s_listupFavorite_00495108[];
extern const char s_getFavoriteSize_00495118[];
extern const char s_getCarCountFavorite_00495128[];
extern const char s_updateParamForFavorite_0049513c[];
extern const char s_serializeForTransferring_00495154[];
extern const char s_deserializeForTransferring_00495170[];
extern const char s_getMyCarTypeCountEachMaker_0049518c[];
extern const char s_getMyCarCountEachMaker_004951a8[];
extern const char s_money_004951c0[];
extern const char s_give_car_num_004951d0[];
extern const char s_recv_car_num_004951e0[];
extern const char s_trade_car_num_004951f0[];

u32 car_collection_init_script(GtScriptObject *self)
{
    GtHValue local;
    u8 tag[4];
    u32 owned;
    GT_STORE_P(local.object , 0);
    tag[0] = tag[1] = tag[2] = tag[3] = 0;
    FUN_00381eb8(&local, s_MCarCollection_00494f48, tag);
    GT_LOAD_FN(GtFn_GtHObjectVtbl_method_108, ((const GtHObjectVtbl *)GT_LOAD_P(const void, self->vtbl))->method_108)((GtHObject *)self, &local);
    if ((u8 *)GT_LOAD_P(GtHObject, local.object) - 0xC != (u8 *)DAT_00570fd0 &&
        FUN_0035c804((u8 *)GT_LOAD_P(GtHObject, local.object) - 4, 0xffffffffu) < 1)
        FUN_0038142c((u8 *)GT_LOAD_P(GtHObject, local.object) - 0xC, tag);
    owned = FUN_00272a94();
    if (owned != 0)
        FUN_00257a08(owned);
    if (((u32 *)self)[0xe] != 0)
        FUN_00257930(gt_ptr_from_u32(*((u32 *) (((void *) self) + 0x38))));
    ((u32 *)self)[0xe] = owned;
    FUN_0038450c(self, DAT_004f2f14, (void *)car_collection_factory);
    FUN_00386004(self, DAT_004f2f24, (void *)car_collection_size_from_arg);
    FUN_00383108(self, s_addCar_00494f94, (void *)mcar_collection_add_car);
    FUN_00383108(self, s_removeCar_00494f9c, (void *)mcar_collection_remove_car);
    FUN_00383108(self, s_rideCar_00494fa8, (void *)mcar_collection_ride_car);
    FUN_00383108(self, s_getFlg_00494fb0, (void *)mcar_collection_get_flg);
    FUN_00383108(self, s_setFlg_00494fb8, (void *)mcar_collection_set_flg);
    FUN_00383108(self, s_getRidingCar_00494fc0, (void *)mcar_collection_get_riding_car);
    FUN_00383108(self, s_hasCar_00494fd0, (void *)mcar_collection_has_car);
    FUN_00383108(self, s_getCarCount_00494fd8, (void *)mcar_collection_get_car_count);
    FUN_00383108(self, s_getHavingColorList_00494fe4, (void *)mcar_collection_get_having_color_list);
    FUN_00383108(self, s_getOneCarMax_00494ff8, (void *)mcar_collection_get_one_car_max);
    FUN_00383108(self, s_getMyAllCarCount_00495008, (void *)mcar_collection_get_my_all_car_count);
    FUN_00383108(self, s_getMyCarTypeCount_0049501c, (void *)mcar_collection_get_my_car_type_count);
    FUN_00383108(self, s_getAllCarTypeCount_00495030, (void *)mcar_collection_get_all_car_type_count);
    FUN_00383108(self, s_getRecentlyRodeCars_00495044, (void *)mcar_collection_get_recently_rode_cars);
    FUN_00383108(self, s_getNewlyGainedCars_00495058, (void *)mcar_collection_get_newly_gained_cars);
    FUN_00383108(self, s_getCarsForMenu_0049506c, (void *)mcar_collection_get_cars_for_menu);
    FUN_00383108(self, s_addFrom_0049507c, (void *)mcar_collection_add_from);
    FUN_00383108(self, s_getDiffInfo_00495084, (void *)mcar_collection_get_diff_info);
    FUN_00383108(self, s_listup_00495090, (void *)mcar_collection_listup);
    FUN_00383108(self, s_getListupCount_00495098, (void *)mcar_collection_get_listup_count);
    FUN_00383108(self, s_removeFavorite_004950a8, (void *)mcar_collection_remove_favorite);
    FUN_00383108(self, s_hasFavorite_004950b8, (void *)mcar_collection_has_favorite);
    FUN_00383108(self, s_getFavorite_004950c4, (void *)mcar_collection_get_favorite);
    FUN_00383108(self, s_getFavoriteByIndex_004950d0, (void *)mcar_collection_get_favorite_by_index);
    FUN_00383108(self, s_getIndexFavorite_004950e4, (void *)mcar_collection_get_index_favorite);
    FUN_00383108(self, s_pushFavorite_004950f8, (void *)mcar_collection_push_favorite);
    FUN_00383108(self, s_listupFavorite_00495108, (void *)mcar_collection_listup_favorite);
    FUN_00383108(self, s_getFavoriteSize_00495118, (void *)mcar_collection_get_favorite_size);
    FUN_00383108(self, s_getCarCountFavorite_00495128, (void *)mcar_collection_get_car_count_favorite);
    FUN_00383108(self, s_updateParamForFavorite_0049513c, (void *)mcar_collection_update_param_for_favorite);
    FUN_00383108(self, s_serializeForTransferring_00495154, (void *)mcar_collection_serialize_for_transferring);
    FUN_00383108(self, s_deserializeForTransferring_00495170, (void *)car_collection_deserialize);
    FUN_00383108(self, s_getMyCarTypeCountEachMaker_0049518c, (void *)mcar_collection_get_my_car_type_count_each_maker);
    FUN_00383108(self, s_getMyCarCountEachMaker_004951a8, (void *)mcar_collection_get_my_car_count_each_maker);
    FUN_003838e8(self, s_money_004951c0, (void *)mcar_collection_diff_money, (void *)mcar_collection_diff_money);
    FUN_003838e8(self, DAT_004951c8, (void *)mcar_collection_diff_attr2, (void *)mcar_collection_diff_attr2);
    FUN_003838e8(self, s_give_car_num_004951d0, (void *)mcar_collection_diff_give_car_num,
                 (void *)mcar_collection_diff_give_car_num);
    FUN_003838e8(self, s_recv_car_num_004951e0, (void *)mcar_collection_diff_recv_car_num,
                 (void *)mcar_collection_diff_recv_car_num);
    return FUN_003838e8(self, s_trade_car_num_004951f0, (void *)mcar_collection_diff_trade_car_num,
                 (void *)mcar_collection_diff_trade_car_num);
}
