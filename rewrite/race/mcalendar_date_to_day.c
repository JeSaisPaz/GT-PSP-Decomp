/* GT PSP EBOOT 0x00014680 - mcalendar_date_to_day. */
#include "race.h"

u32 mcalendar_date_to_day(GtHValue *out, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue result;
    s32 year;
    s32 month;
    s32 day;
    s32 value;

    if (argc < 3) {
        gt_holder_copy_00272aac(&result, &DAT_004f2ed8);
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        return gt_hvalue_release(&result);
    }
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    year = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    if (GT_LOAD_P(GtHObject, argv[1]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    month = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[1])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[1]));
    if (GT_LOAD_P(GtHObject, argv[2]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    day = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[2])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[2]));
    value = calendar_days_from_ymd_003172f4(year, month, day);
    gt_hvalue_new_date_0025ba8c(&result, value);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
