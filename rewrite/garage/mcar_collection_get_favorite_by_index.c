/* GT PSP EBOOT 0x0001a8e4 - MCarCollection.getFavoriteByIndex. */
#include "gtgarage.h"

void mcar_collection_get_favorite_by_index(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                           GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    GtHObject *arg;
    GtCarParameterHandle *h;
    GtHValue result;
    s32 index;

    if (argc <= 0)
        return;
    GT_CAR_COLLECTION_CORE(c, ctx);
    arg = GT_LOAD_P(GtHObject, argv[0]);
    if (arg == 0)
        gt_hvalue_throw(s_HObject_00494efc);
    index = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_int)(arg);
    h = car_collection_favorite_at(c, index);
    car_parameter_wrap_handle(&result, h, 0);
    gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
}
