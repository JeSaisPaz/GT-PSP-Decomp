/* GT PSP EBOOT 0x0041c1ac - ASSIGN_OLD handler. */
#include "adhoc.h"

void adhoc_exec_assign_old(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *value_slot;
    GT_PTR32(GtAdhocObject) *target_slot;
    GtAdhocObject *target;

    (void)instr;
    value_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    target_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    target = GT_LOAD_P(GtAdhocObject, *target_slot);
    if (target == 0)
        gt_assert_fail("HObject");
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_from, GT_LOAD_P(const GtAdhocValueVtbl, target->vtbl)->assign_from)(target, value_slot);
    adhoc_stack_push(f, value_slot);
}
