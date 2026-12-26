/* GT PSP EBOOT 0x0041d2fc - BOOL_CONST handler. */
#include "adhoc.h"

u32 adhoc_exec_bool_const(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *value GT_SLOT_INIT;

    value = 0;
    gt_value_new_bool(&value, (u8)instr->operands[0].u);
    adhoc_stack_push(f, &value);
    return gt_holder_release(&value);
}
