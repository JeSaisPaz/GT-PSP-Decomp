/* GT PSP EBOOT 0x0041c318 - BINARY_OPERATOR handler. */
#include "adhoc.h"

u32 adhoc_exec_binary_operator(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *result GT_SLOT_INIT;
    void *args;

    args = adhoc_stack_peek(f, 2);
    result = 0;
    gt_holder_init_empty(&result);
    gt_operator_eval((GT_PTR32(GtAdhocObject) *) &result, &instr->operands[0].sym, 2, args);
    adhoc_stack_push(f, &result);
    return gt_holder_release(&result);
}
