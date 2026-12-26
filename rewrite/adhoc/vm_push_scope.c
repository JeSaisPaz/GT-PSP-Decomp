/* GT PSP EBOOT 0x0025ec54 - push a scope marker onto the control stack. */
#include "adhoc.h"

s32 gt_frame_push_scope(GtAdhocThread *f, GtAdhocObject *scope)
{
    GtAdhocScopeEntry *entry;
    GtAdhocControlEntry *ptr GT_SLOT_INIT;
    u32 index;

    entry = (GtAdhocScopeEntry *)gt_alloc(8, 4);
    GT_STORE_P(entry->vtbl , &gt_scope_vtbl_004cf6a0);
    GT_STORE_P(entry->saved_scope , GT_LOAD_P(GtAdhocObject, f->scope));
    GT_STORE_P(f->scope , scope);
    index = (u32)(GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_begin));
    if (GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) == GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_cap)) {
        ptr = (GtAdhocControlEntry *)(void *)entry;
        gt_vector_insert_ctrl(&f->control_begin, GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end), &ptr);
    } else {
        GT_STORE_P(*GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end), (GtAdhocControlEntry *)(void *)entry);
        GT_STORE_P(f->control_end , GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) + 1);
    }
    adhoc_frame_set_state(f, 3);
    return (s32)index;
}
