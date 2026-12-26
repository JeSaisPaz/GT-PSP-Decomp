/* GT PSP EBOOT 0x0041dac0 - ARRAY_CONST handler. */
#include "adhoc.h"

u32 adhoc_exec_array_const(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *array GT_SLOT_INIT;

    array = 0;
    gt_array_holder_new_empty((GT_PTR32(GtAdhocObject) *) &array);
    if (array == 0)
        gt_assert_fail("HArray");
    gt_array_reserve_0041d9c4(&((GtAdhocArray *)array)->begin,
                             instr->operands[0].u);
    adhoc_stack_push(f, &array);
    return gt_holder_release(&array);
}
