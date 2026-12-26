/* GT PSP EBOOT 0x0041c540 - UNARY_ASSIGN_OPERATOR handler. */
#include "adhoc.h"

u32 adhoc_exec_unary_assign_operator(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *target_slot;
    GtAdhocObject *copy GT_SLOT_INIT;
    GtAdhocObject *symbol_value GT_SLOT_INIT;
    GtAdhocObject *result GT_SLOT_INIT;

    target_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    copy = 0;
    gt_holder_init_empty(&copy);
    if (GT_LOAD_P(GtAdhocObject, *target_slot) == 0)
        gt_assert_fail("HObject");
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_copy, GT_LOAD_P(const GtAdhocValueVtbl, (GT_LOAD_P(GtAdhocObject, *target_slot))->vtbl)->assign_copy)(GT_LOAD_P(GtAdhocObject, *target_slot), &copy);
    if (copy == 0)
        gt_assert_fail("HObject");
    symbol_value = 0;
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_operator_value, GT_LOAD_P(const GtAdhocValueVtbl, copy->vtbl)->to_operator_value)(&symbol_value, copy);
    result = 0;
    gt_holder_init_empty(&result);
    gt_operator_eval((GT_PTR32(GtAdhocObject) *) &result, &instr->operands[0].sym, 1, (GT_PTR32(GtAdhocObject) *) &symbol_value);
    if (GT_LOAD_P(GtAdhocObject, *target_slot) == 0)
        gt_assert_fail("HObject");
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_from, GT_LOAD_P(const GtAdhocValueVtbl, (GT_LOAD_P(GtAdhocObject, *target_slot))->vtbl)->assign_from)(GT_LOAD_P(GtAdhocObject, *target_slot), &symbol_value);
    adhoc_stack_push(f, &result);
    gt_holder_release(&result);
    gt_holder_release(&symbol_value);
    return gt_holder_release(&copy);
}
