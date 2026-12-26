/* GT PSP EBOOT 0x0026e9a4 - define a variable holder above locals. */
#include "adhoc.h"

GT_PTR32(GtAdhocObject) *gt_vstack_define_var(GtAdhocValueStack *stack, u32 index, GT_PTR32(GtAdhocObject) *value_slot)
{
    GT_PTR32(GtAdhocObject) *slot;
    u32 at;

    at = stack->local_base + index;
    if ((s32)stack->max_local < (s32)at)
        stack->max_local = at;
    slot = &GT_LOAD_P(GT_PTR32(GtAdhocObject), stack->items)[at];
    if (slot != value_slot)
        gt_holder_assign(slot, GT_LOAD_P(GtAdhocObject, *value_slot));
    return slot;
}
