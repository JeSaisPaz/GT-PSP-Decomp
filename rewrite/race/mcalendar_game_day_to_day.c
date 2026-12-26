/* GT PSP EBOOT 0x00014948 - mcalendar_game_day_to_day. */
#include "race.h"

u32 mcalendar_game_day_to_day(GtHValue *out, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue result;
    s32 day;

    if (argc < 1) {
        gt_holder_copy_00272aac(&result, &DAT_004f2ed8);
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        return gt_hvalue_release(&result);
    }
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_00494d34);
    day = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    gt_hvalue_new_int(&result, day + calendar_epoch_day_00013924());
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
