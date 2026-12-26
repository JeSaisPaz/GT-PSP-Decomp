/* GT PSP EBOOT 0x0026e708 - pop one value-stack holder slot. */
#include "adhoc.h"

GT_PTR32(GtAdhocObject) *gt_vstack_pop_26e708(GtAdhocValueStack *stack)
{
    u32 top;

    top = stack->top;
    stack->top = top - 1;
    return &GT_LOAD_P(GT_PTR32(GtAdhocObject), stack->items)[(s32) (top - 1)];
}
