/* GT PSP EBOOT 0x0025d594 - return the top value-stack holder slot. */
#include "adhoc.h"

void *adhoc_stack_top(GtAdhocThread *f)
{
    return (void *)gt_vstack_top_26e724(GT_LOAD_P(GtAdhocValueStack, f->stack));
}
