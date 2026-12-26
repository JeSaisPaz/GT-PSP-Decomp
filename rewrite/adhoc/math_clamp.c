/* GT PSP EBOOT 0x0029f9fc - Math.clamp native: clamp x between lo and hi. */
#include "adhoc.h"

u32 adhoc_math_clamp(void *out_slot, void *unused, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *x_obj;
    GtAdhocObject *lo_obj;
    GtAdhocObject *hi_obj;
    GtAdhocObject *value GT_SLOT_INIT;
    float x;
    float lo;
    float hi;

    (void)unused;
    x_obj = GT_LOAD_P(GtAdhocObject, argv[0]);
    if (x_obj == 0)
        gt_assert_fail(s_HObject_004aebb8);
    x = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_float, GT_LOAD_P(const GtAdhocValueVtbl, x_obj->vtbl)->to_float)(x_obj);
    lo_obj = GT_LOAD_P(GtAdhocObject, argv[1]);
    if (lo_obj == 0)
        gt_assert_fail(s_HObject_004aebb8);
    lo = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_float, GT_LOAD_P(const GtAdhocValueVtbl, lo_obj->vtbl)->to_float)(lo_obj);
    hi_obj = GT_LOAD_P(GtAdhocObject, argv[2]);
    if (hi_obj == 0)
        gt_assert_fail(s_HObject_004aebb8);
    hi = GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_float, GT_LOAD_P(const GtAdhocValueVtbl, hi_obj->vtbl)->to_float)(hi_obj);
    if (x < lo)
        x = lo;
    if (x < hi)
        hi = x;
    value = 0;
    gt_value_new_float_bits((GT_PTR32(GtAdhocObject) *) &value, hi);
    if (out_slot != (void *)&value)
        gt_holder_assign(out_slot, value);
    return gt_holder_release(&value);
}
