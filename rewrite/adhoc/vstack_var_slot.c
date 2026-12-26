/* GT PSP EBOOT 0x0026e768 - lookup a variable holder slot above the locals. */
#include "adhoc.h"

GT_PTR32(GtAdhocObject) *gt_vstack_var_slot(GtAdhocValueStack *stack, u32 index)
{
    return &GT_LOAD_P(GT_PTR32(GtAdhocObject), stack->items)[stack->local_base + index];
}
