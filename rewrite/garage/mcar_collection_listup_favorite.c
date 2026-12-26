/* GT PSP EBOOT 0x0001abe0 - MCarCollection.listupFavorite. */
#include "gtgarage.h"

u32 mcar_collection_listup_favorite(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    GtHValue tmp;
    GtHObject *arg;
    u32 flag;

    GT_CAR_COLLECTION_CORE(c, ctx);
    flag = 1;
    if (argc > 0) {
        arg = GT_LOAD_P(GtHObject, argv[0]);
        if (arg == 0)
            gt_hvalue_throw(s_HObject_00494efc);
        flag = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_bool, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_bool)(arg);
    }
    car_collection_make_favorite_array(&tmp, c, flag);
    gt_hvalue_assign(out, GT_LOAD_P(GtHObject, tmp.object));
    return gt_hvalue_release(&tmp);
}
