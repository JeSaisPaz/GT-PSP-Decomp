/* GT PSP EBOOT 0x0041be90 - ELEMENT_EVAL handler. */
#include "adhoc.h"

u32 adhoc_exec_element_eval(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *index_slot;
    GT_PTR32(GtAdhocObject) *target_slot;
    GtAdhocObject *target;
    GtAdhocObject *out GT_SLOT_INIT;

    (void)instr;
    index_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    target_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    target = GT_LOAD_P(GtAdhocObject, *target_slot);
    if (target == 0)
        gt_assert_fail("HObject");
    out = 0;
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_element_get, GT_LOAD_P(const GtAdhocValueVtbl, target->vtbl)->element_get)(&out, target, index_slot);
    adhoc_stack_push(f, &out);
    return gt_holder_release(&out);
}
