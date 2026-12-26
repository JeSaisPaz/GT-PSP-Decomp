/* GT PSP EBOOT 0x0041db34 - ASSIGN_POP handler. */
#include "adhoc.h"

void adhoc_exec_assign_pop(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *slots;
    GtAdhocObject *target;

    (void)instr;
    slots = (GT_PTR32(GtAdhocObject) *)adhoc_stack_peek(f, 2);
    target = GT_LOAD_P(GtAdhocObject, slots[1]);
    if (target == 0)
        gt_assert_fail("HObject");
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_from, GT_LOAD_P(const GtAdhocValueVtbl, target->vtbl)->assign_from)(target, slots);
    adhoc_frame_set_result(f, slots);
}
