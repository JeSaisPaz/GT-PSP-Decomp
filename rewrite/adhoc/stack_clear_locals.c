/* GT PSP EBOOT 0x0025d5bc - clear value-stack local slots. */
#include "adhoc.h"

void adhoc_stack_clear_locals(GtAdhocThread *f, u32 n)
{
    gt_vstack_clear_locals_26e9f8(GT_LOAD_P(GtAdhocValueStack, f->stack), n);
}
