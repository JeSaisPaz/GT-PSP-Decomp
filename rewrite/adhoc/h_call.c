/* GT PSP EBOOT 0x0041c9f0 - CALL handler. */
#include "adhoc.h"

u32 adhoc_exec_call(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *frame_obj GT_SLOT_INIT;
    GtAdhocHolder frame_holder GT_SLOT_INIT;
    GT_PTR32(GtAdhocObject) *slots;
    GtAdhocObject *callee;
    u32 argc;

    argc = instr->operands[0].u;
    slots = (GT_PTR32(GtAdhocObject) *)adhoc_stack_peek(f, argc + 1);
    frame_obj = (GtAdhocObject *)f;
    frame_holder = 0;
    gt_holder_copy_thunk(&frame_holder, &frame_obj);
    callee = GT_LOAD_P(GtAdhocObject, slots[0]);
    if (callee == 0)
        gt_assert_fail(s_HObject_004ac284);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_call, GT_LOAD_P(const GtAdhocValueVtbl, callee->vtbl)->call)(callee, &frame_holder, argc, slots + 1);
    return gt_holder_release(&frame_holder);
}
