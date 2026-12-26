/* GT PSP EBOOT 0x00268360 - cast template: convert a source holder to this class. */
#include "adhoc.h"

u32 adhoc_cast_00268360(void *out_slot, void *source_slot);
extern void *gt_cast_class_00267f40(void *out_slot, u32 zero);
extern void gt_cast_fallback_0029ef1c(GT_PTR32(GtAdhocObject) *made_slot, void *arg);

u32 adhoc_cast_00268360(void *out_slot, void *source_slot)
{
    GtAdhocObject *source;
    GtAdhocObject *made GT_SLOT_INIT;
    void *cls;
    u32 holds;

    source = GT_LOAD_P(GtAdhocObject, *(GT_PTR32(GtAdhocObject) *)(void *)source_slot);
    if (source == 0) {
        gt_holder_assign(out_slot, 0);
        return 1;
    }
    cls = gt_cast_class_00267f40(out_slot, 0);
    if (gt_object_matches_group_272f20(source, cls)) {
        gt_holder_assign(out_slot, source);
        return 1;
    }
    made = 0;
        gt_cast_fallback_0029ef1c((GT_PTR32(GtAdhocObject) *) &made, source_slot);
    holds = 0;
    if (made != 0) {
        gt_holder_assign(out_slot, made);
        holds = 1;
    }
    gt_holder_release(&made);
    return holds;
}
