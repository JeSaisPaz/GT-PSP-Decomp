/* GT PSP EBOOT 0x0002AA2C - morganizer_get_over_ride_mip_map_lv. */
#include "race.h"

u32 morganizer_get_over_ride_mip_map_lv(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue result;

    (void)ctx;
    (void)argc;
    (void)argv;
    gt_hvalue_new_int(&result, (s32)DAT_004dca00);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
