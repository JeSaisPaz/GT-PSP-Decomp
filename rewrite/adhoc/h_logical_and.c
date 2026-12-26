/* GT PSP EBOOT 0x0041d548 - LOGICAL_AND handler. */
#include "adhoc.h"

void adhoc_exec_logical_and(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *slot;
    GtAdhocObject *value;
    GtAdhocObject *result GT_SLOT_INIT;

    slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    value = GT_LOAD_P(GtAdhocObject, *slot);
    if (value == 0)
        gt_assert_fail("HObject");
    if (!GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_bool, GT_LOAD_P(const GtAdhocValueVtbl, value->vtbl)->to_bool)(value)) {
        adhoc_jump(f, instr->operands[0].u);
        result = 0;
        gt_value_new_bool(&result, 0);
        adhoc_stack_push(f, &result);
        gt_holder_release(&result);
    }
}
