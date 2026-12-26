/* GT PSP EBOOT 0x0041c6dc - ARRAY_CONST_OLD handler. */
#include "adhoc.h"

u32 adhoc_exec_array_const_old(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *array GT_SLOT_INIT;
    GT_PTR32(GtAdhocObject) *args;
    u32 count;
    u32 i;

    count = instr->operands[0].u;
    array = 0;
    gt_array_holder_new((GT_PTR32(GtAdhocObject) *) &array, count);
    args = (GT_PTR32(GtAdhocObject) *)adhoc_stack_peek(f, count);
    for (i = 0; i < count; i++) {
        if (array == 0)
            gt_assert_fail("HArray");
        GT_LOAD_FN(GtFn_GtAdhocValueVtbl_array_set, GT_LOAD_P(const GtAdhocValueVtbl, array->vtbl)->array_set)(array, i, args + i);
    }
    adhoc_stack_push(f, &array);
    return gt_holder_release(&array);
}
