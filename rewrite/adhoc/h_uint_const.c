/* GT PSP EBOOT 0x0041d1d0 - UINT_CONST handler. */
#include "adhoc.h"

u32 adhoc_exec_uint_const(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *value GT_SLOT_INIT;

    value = 0;
    gt_value_new_uint((GT_PTR32(GtAdhocObject) *) &value, instr->operands[0].u);
    adhoc_stack_push(f, &value);
    return gt_holder_release(&value);
}
