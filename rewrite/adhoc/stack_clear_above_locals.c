/* GT PSP EBOOT 0x0025d5b4 - clear value-stack slots above the locals. */
#include "adhoc.h"

void adhoc_stack_clear_above_locals(GtAdhocThread *f, u32 n)
{
    gt_vstack_clear_above_locals_26e8fc(GT_LOAD_P(GtAdhocValueStack, f->stack), n);
}
