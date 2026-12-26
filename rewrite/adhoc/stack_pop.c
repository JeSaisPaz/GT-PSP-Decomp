/* GT PSP EBOOT 0x0025d58c - pop one value-stack holder slot. */
#include "adhoc.h"

void *adhoc_stack_pop(GtAdhocThread *f)
{
    return (void *)gt_vstack_pop_26e708(GT_LOAD_P(GtAdhocValueStack, f->stack));
}
