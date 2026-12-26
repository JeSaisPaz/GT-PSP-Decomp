/* GT PSP EBOOT 0x0025d584 - push one value-stack holder. */
#include "adhoc.h"

void adhoc_stack_push(GtAdhocThread *f, void *value_slot)
{
    gt_vstack_push_0026e8a0(GT_LOAD_P(GtAdhocValueStack, f->stack), value_slot);
}
