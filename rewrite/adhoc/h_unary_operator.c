/* GT PSP EBOOT 0x0041c66c - UNARY_OPERATOR handler. */
#include "adhoc.h"

u32 adhoc_exec_unary_operator(GtAdhocInstr *instr, GtAdhocThread *f)
{
    void *arg;

    arg = adhoc_stack_pop(f);
    {
        GtAdhocObject *result GT_SLOT_INIT;

        result = 0;
        gt_holder_init_empty(&result);
        gt_operator_eval((GT_PTR32(GtAdhocObject) *) &result, &instr->operands[0].sym, 1, arg);
        adhoc_stack_push(f, &result);
        return gt_holder_release(&result);
    }
}
