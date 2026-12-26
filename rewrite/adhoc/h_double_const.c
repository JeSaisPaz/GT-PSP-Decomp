/* GT PSP EBOOT 0x0041d258 - DOUBLE_CONST handler. */
#include "adhoc.h"

u32 adhoc_exec_double_const(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *value GT_SLOT_INIT;

    value = 0;
    gt_value_new_double((GT_PTR32(GtAdhocObject) *) &value, f, instr->operands[0].u, instr->operands[1].u);
    adhoc_stack_push(f, &value);
    return gt_holder_release(&value);
}
