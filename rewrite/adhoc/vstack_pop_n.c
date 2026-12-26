/* GT PSP EBOOT 0x0026e73c - drop n value-stack holders, returning the block start. */
#include "adhoc.h"

GT_PTR32(GtAdhocObject) *gt_vstack_pop_n_26e73c(GtAdhocValueStack *stack, u32 n)
{
    u32 top;

    top = stack->top;
    stack->top = top - n;
    return &GT_LOAD_P(GT_PTR32(GtAdhocObject), stack->items)[(s32) (top - n)];
}
