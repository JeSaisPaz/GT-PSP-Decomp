/* GT PSP EBOOT 0x0041c060 - ASSIGN handler. */
#include "adhoc.h"

u32 adhoc_exec_assign(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *value_slot;
    GtAdhocObject *value;

    (void)instr;
    value_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    value = GT_LOAD_P(GtAdhocObject, *value_slot);
    if (value == 0)
        gt_assert_fail("HObject");
    return GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_from, GT_LOAD_P(const GtAdhocValueVtbl, value->vtbl)->assign_from)(value, (void *)adhoc_stack_top(f));
}
