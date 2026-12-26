/* GT PSP EBOOT 0x0041c38c - NIL_CONST handler. */
#include "adhoc.h"

u32 adhoc_exec_nil_const(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *value GT_SLOT_INIT;

    (void)instr;
    value = 0;
    gt_holder_init_empty(&value);
    adhoc_stack_push(f, &value);
    return gt_holder_release(&value);
}
