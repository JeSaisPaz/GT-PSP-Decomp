/* GT PSP EBOOT 0x0001b8a8 - MCarCollection.getListupCount. */
#include "gtgarage.h"

void mcar_collection_get_listup_count(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                      GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    GtHObject *arg;
    u32 first;
    u32 second;
    u32 result;

    first = 0;
    second = 0;
    if (argc > 0) {
        arg = GT_LOAD_P(GtHObject, argv[0]);
        if (arg == 0)
            gt_hvalue_throw(s_HObject_00494efc);
        first = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_bool, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_bool)(arg);
    }
    if (argc >= 2) {
        arg = GT_LOAD_P(GtHObject, argv[1]);
        if (arg == 0)
            gt_hvalue_throw(s_HObject_00494efc);
        second = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_bool, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_bool)(arg);
    }
    GT_CAR_COLLECTION_CORE(c, ctx);
    result = car_collection_listup_collect(c, 0, first, second);
    GT_RETURN_INT(out, result);
}
