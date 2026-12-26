/* GT PSP EBOOT 0x0025ed08 - push a TRY_CATCH record onto the control stack. */
#include "adhoc.h"

s32 adhoc_try_push(GtAdhocThread *f, u32 target)
{
    GtAdhocTryEntry *entry;
    GtAdhocControlEntry *ptr GT_SLOT_INIT;
    u32 saved_top;
    u32 index;

    saved_top = GT_LOAD_P(GtAdhocValueStack, f->stack)->top;
    entry = (GtAdhocTryEntry *)gt_alloc(0x0c, 4);
    entry->target = target;
    GT_STORE_P(entry->vtbl , &gt_try_vtbl_004cf660);
    entry->saved_top = saved_top;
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
