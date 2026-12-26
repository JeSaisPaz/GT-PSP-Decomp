/* GT PSP EBOOT 0x00026F64 - morganizer_set_over_ride_mip_map_lv. */
#include "race.h"

void morganizer_set_over_ride_mip_map_lv(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    (void)out;
    (void)ctx;
    if (argc < 1)
        return;
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_004962b4);
    DAT_004dca00 = (u32)GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
}
