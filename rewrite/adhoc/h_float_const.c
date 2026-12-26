/* GT PSP EBOOT 0x0041ca90 - FLOAT_CONST handler. */
#include "adhoc.h"

u32 adhoc_exec_float_const(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *value GT_SLOT_INIT;
    union {
        u32 bits;
        float f;
    } fv;

    value = 0;
    fv.bits = instr->operands[0].u;
    gt_value_new_float_bits((GT_PTR32(GtAdhocObject) *) &value, fv.f);
    adhoc_stack_push(f, &value);
    return gt_holder_release(&value);
}
