/* GT PSP EBOOT 0x0021c414 - MSystemBGM.stop native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_msystembgm_stop(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    return gt_bgm_play_or_stop_0021c2f0(result, argc, argv, 0);
}
