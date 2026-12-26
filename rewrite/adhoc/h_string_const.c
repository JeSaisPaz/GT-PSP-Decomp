/* GT PSP EBOOT 0x0041c7f4 - STRING_CONST handler. */
#include "adhoc.h"

u32 adhoc_exec_string_const(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *value GT_SLOT_INIT;

    value = 0;
    gt_value_symbol_from_string(&value, &instr->operands[0].str);
    adhoc_stack_push(f, &value);
    return gt_holder_release(&value);
}
