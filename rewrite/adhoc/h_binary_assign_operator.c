/* GT PSP EBOOT 0x0041c224 - BINARY_ASSIGN_OPERATOR handler. */
#include "adhoc.h"

u32 adhoc_exec_binary_assign_operator(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *target_holder GT_SLOT_INIT;
    GtAdhocObject *target;
    GtAdhocObject *result GT_SLOT_INIT;
    void *args GT_SLOT_INIT;

    args = adhoc_stack_peek(f, 2);
    target_holder = 0;
    gt_holder_copy_272abc(&target_holder, args);
    target = target_holder;
    if (target == 0)
        gt_assert_fail(s_HObject_004ac284);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_copy, GT_LOAD_P(const GtAdhocValueVtbl, target->vtbl)->assign_copy)(target, args);
    result = 0;
    gt_holder_init_empty(&result);
    gt_operator_eval((GT_PTR32(GtAdhocObject) *) &result, &instr->operands[0].sym, 2, args);
    if (target_holder == 0)
        gt_assert_fail(s_HObject_004ac284);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_from, GT_LOAD_P(const GtAdhocValueVtbl, target_holder->vtbl)->assign_from)(target_holder, &result);
    adhoc_stack_push(f, &result);
    gt_holder_release(&result);
    return gt_holder_release(&target_holder);
}
