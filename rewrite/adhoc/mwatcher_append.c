/* GT PSP EBOOT 0x00170058 - MWatcher.append native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

u32 adhoc_mwatcher_append(GT_PTR32(GtAdhocObject) *result, GT_PTR32(GtAdhocObject) *self)
{
    GtAdhocObject *holder GT_SLOT_INIT;

    (void)result;
    holder = 0;
    adhoc_as_class_0016fef8(&holder, self);
    if (holder == 0)
        gt_assert_fail(s_MWatcher_0049ebf0);
    gt_watcher_append_0016fdd0(holder);
    return gt_holder_release(&holder);
}
