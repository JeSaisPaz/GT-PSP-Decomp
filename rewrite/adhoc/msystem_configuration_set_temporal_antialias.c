/* GT PSP EBOOT 0x00225730 - MSystemConfiguration.SetTemporalAntialias native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_msystem_configuration_set_temporal_antialias(GT_PTR32(GtAdhocObject) *result,
                                                         u32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    (void)result;
    if ((s32)argc <= 0)
        return;
    if (GT_LOAD_P(GtAdhocObject, argv[0]) == 0)
        gt_assert_fail(s_HObject_004a79d8);
    gt_temporal_antialias_flag_004f2568 = (u8)gt_ad_hoc_to_int(GT_LOAD_P(GtAdhocObject, argv[0]));
}
