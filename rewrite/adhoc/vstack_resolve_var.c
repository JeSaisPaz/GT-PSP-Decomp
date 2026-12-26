/* GT PSP EBOOT 0x0026ebd8 - resolve a variable holder slot. */
#include "adhoc.h"

GT_PTR32(GtAdhocObject) *gt_vstack_resolve_var(GtAdhocValueStack *stack, u32 index, GT_PTR32(GtAdhocObject) *value_slot)
{
    GT_PTR32(GtAdhocObject) *slot;

    slot = &GT_LOAD_P(GT_PTR32(GtAdhocObject), stack->items)[index];
    if (slot != value_slot)
        gt_holder_assign(slot, GT_LOAD_P(GtAdhocObject, *value_slot));
    return slot;
}
