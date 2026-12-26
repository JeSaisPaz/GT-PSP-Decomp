/* GT PSP EBOOT 0x0041d7f4 - JUMP_IF_TRUE handler. */
#include "adhoc.h"

void adhoc_exec_jump_if_true(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *slot;
    GtAdhocObject *value;

    slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    value = GT_LOAD_P(GtAdhocObject, *slot);
    if (value == 0)
        gt_assert_fail("HObject");
    if (GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_bool, GT_LOAD_P(const GtAdhocValueVtbl, value->vtbl)->to_bool)(value))
        adhoc_jump(f, instr->operands[0].u);
}
