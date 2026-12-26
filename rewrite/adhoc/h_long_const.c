/* GT PSP EBOOT 0x0041cf54 - LONG_CONST handler. */
#include "adhoc.h"

u32 adhoc_exec_long_const(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *value GT_SLOT_INIT;

    value = 0;
    gt_value_new_long((GT_PTR32(GtAdhocObject) *) &value, ((u64) (u32) (instr->operands[1].u) << 32) | (u32) (instr->operands[0].u));
    adhoc_stack_push(f, &value);
    return gt_holder_release(&value);
}
