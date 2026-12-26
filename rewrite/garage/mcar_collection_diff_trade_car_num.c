/* GT PSP EBOOT 0x0001b4d0 - MCarCollection trade_car_num attribute. */
#include "gtgarage.h"

void mcar_collection_diff_trade_car_num(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                        GT_PTR32(GtHObject) *argv)
{
    GtCarCollectionData *c;
    GtHObject *arg;

    GT_CAR_COLLECTION_CORE(c, ctx);
    if (argc > 0) {
        arg = GT_LOAD_P(GtHObject, argv[0]);
        if (arg == 0)
            gt_hvalue_throw(s_HObject_00494efc);
        c->trade_car_num = (s32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_int)(arg);
        return;
    }
    GT_RETURN_INT(out, c->trade_car_num);
}
