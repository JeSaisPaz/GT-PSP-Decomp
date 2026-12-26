/* GT PSP EBOOT 0x0029f4f0 - Math.abs native. */
#include "adhoc.h"

u32 adhoc_math_abs(void *out_slot, void *unused, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *arg;
    GtAdhocObject *value GT_SLOT_INIT;
    float x;

    (void)unused;
    arg = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (arg == 0)
        gt_assert_fail(s_HObject_004aebb8);
    x = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_float, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_float)(arg);
    value = 0;
    gt_value_new_float_bits((GT_PTR32(GtAdhocObject) *) &value, __builtin_fabsf(x));
    if (out_slot != (void *)&value)
        gt_holder_assign(out_slot, value);
    return gt_holder_release(&value);
}
