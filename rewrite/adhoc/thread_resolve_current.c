/* GT PSP EBOOT 0x0025db0c - validate the source thread against the current group. */
#include "adhoc.h"

u32 gt_thread_resolve_current_25db0c(void *out_slot, void *src_slot)
{
    GtAdhocObject *source;
    GtAdhocObject *empty GT_SLOT_INIT;
    GtAdhocObject *kept;
    void *group;
    u32 ok;

    source = GT_LOAD_P(GtAdhocObject, *(GT_PTR32(GtAdhocObject) *)src_slot);
    kept = 0;
    if (source != 0) {
        group = gt_thread_group_current_25d5dc();
        ok = gt_object_matches_group_272f20(source, group);
        if (ok == 0) {
            empty = 0;
            gt_holder_init_empty(&empty);
            if (empty != 0)
                gt_holder_assign(out_slot, empty);
            gt_holder_release(&empty);
            return empty != 0;
        }
        kept = source;
    }
    gt_holder_assign(out_slot, kept);
    return 1;
}
