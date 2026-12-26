/* GT PSP EBOOT 0x0041bfdc - OBJECT_SELECTOR handler. */
#include "adhoc.h"

void adhoc_exec_object_selector(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *target_slot;
    GT_PTR32(GtAdhocObject) *value_slot;
    GtAdhocObject *target;

    (void)instr;
    target_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    value_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    target = GT_LOAD_P(GtAdhocObject, *target_slot);
    if (target == 0)
        gt_assert_fail("HObject");
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_selector, GT_LOAD_P(const GtAdhocValueVtbl, target->vtbl)->selector)(target, value_slot);
    adhoc_stack_push(f, target_slot);
}
