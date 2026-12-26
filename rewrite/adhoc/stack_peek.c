/* GT PSP EBOOT 0x0025d59c - pop n holders and return the block start (pop_n). */
#include "adhoc.h"

void *adhoc_stack_peek(GtAdhocThread *f, u32 n)
{
    if ((s32)n < 1)
        return 0;
    return (void *)gt_vstack_pop_n_26e73c(GT_LOAD_P(GtAdhocValueStack, f->stack), n);
}
