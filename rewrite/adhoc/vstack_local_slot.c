/* GT PSP EBOOT 0x0026e780 - lookup a local holder slot. */
#include "adhoc.h"

GT_PTR32(GtAdhocObject) *gt_vstack_local_slot(GtAdhocValueStack *stack, u32 index)
{
    return &GT_LOAD_P(GT_PTR32(GtAdhocObject), stack->items)[index];
}
