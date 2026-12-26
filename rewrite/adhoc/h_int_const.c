/* GT PSP EBOOT 0x0041c7b0 - INT_CONST handler. */
#include "adhoc.h"

u32 adhoc_exec_int_const(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *value GT_SLOT_INIT;

    value = 0;
    gt_value_new_int(&value, instr->operands[0].u);
    adhoc_stack_push(f, &value);
    return gt_holder_release(&value);
}
