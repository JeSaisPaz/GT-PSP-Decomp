/* GT PSP EBOOT 0x00174080 - MUpdateContext.Sync native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mupdate_context_sync(GT_PTR32(GtAdhocObject) *result, s32 argc, GT_PTR32(GtAdhocObject) *argv)
{
    GtAdhocObject *arg;
    s32 frames;

    (void)result;
    frames = 1;
    if (argc > 0) {
        arg = GT_LOAD_P(GtAdhocObject, argv[0]);
        if (arg == 0)
            gt_assert_fail(s_HObject_0049ef84);
        frames = gt_adhoc_trunc_w_s(GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_float, GT_LOAD_P(const GtAdhocValueVtbl, arg->vtbl)->to_float)(arg) * 60.0f);
    }
    return gt_update_context_sync_001c0558(frames);
}
