/* GT PSP EBOOT 0x0026e724 - return the top value-stack holder slot. */
#include "adhoc.h"

GT_PTR32(GtAdhocObject) *gt_vstack_top_26e724(GtAdhocValueStack *stack)
{
    return &GT_LOAD_P(GT_PTR32(GtAdhocObject), stack->items)[(s32) (stack->top - 1)];
}
