/* GT PSP EBOOT 0x0041d6a4 - LOGICAL_AND_OLD handler. */
#include "adhoc.h"

u32 adhoc_exec_logical_and_old(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *slot;
    GtAdhocObject *value;
    GtAdhocObject *result GT_SLOT_INIT;

    slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    value = GT_LOAD_P(GtAdhocObject, *slot);
    if (value == 0)
        gt_assert_fail("HObject");
    result = 0;
    if (!GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_bool, GT_LOAD_P(const GtAdhocValueVtbl, value->vtbl)->to_bool)(value)) {
        adhoc_jump(f, instr->operands[0].u);
        gt_value_new_int(&result, 0);
    } else {
        gt_value_new_int(&result, 1);
    }
    adhoc_stack_push(f, &result);
    return gt_holder_release(&result);
}
