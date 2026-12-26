/* GT PSP EBOOT 0x00234170 - MRandom.GetValue native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_mrandom_get_value(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocObject *arg;
    s32 lo;
    s32 hi;
    s32 state;
    float drawn;

    if (argc <= 1)
        return;
    holder = 0;
    adhoc_as_class_00281940(&holder, argv);
    if (holder == 0)
        gt_assert_fail(s_HInt_004a9294);
    lo = gt_integer_value_002815e8(holder);
    gt_holder_release(&holder);
    holder = 0;
    adhoc_as_class_00281940(&holder, argv + 1);
    if (holder == 0)
        gt_assert_fail(s_HInt_004a9294);
    hi = gt_integer_value_002815e8(holder);
    gt_holder_release(&holder);
    if (argc == 2) {
        drawn = gt_random_float_0031acfc((float)(hi - lo)) + (float)lo;
        gt_ad_hoc_return_int(result, (u32)gt_adhoc_trunc_w_s(drawn));
    } else {
        arg = GT_LOAD_P(GtAdhocObject, argv[2]);
        if (arg == 0)
            gt_assert_fail(s_HObject_004a9260);
        state = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_int, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_int)(arg);
        drawn = gt_random_float_between_003b5130((float)lo, (float)hi, &state);
        gt_ad_hoc_return_int(result, (u32)gt_adhoc_trunc_w_s(drawn));
    }
}
