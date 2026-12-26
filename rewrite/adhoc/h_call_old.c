/* GT PSP EBOOT 0x0041cf98 - CALL_OLD handler. */
#include "adhoc.h"

u32 adhoc_exec_call_old(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *callee_slot;
    GtAdhocObject *callee;
    GtAdhocObject *frame_holder GT_SLOT_INIT;
    void *args;
    u32 argc;

    argc = instr->operands[0].u;
    callee_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    args = adhoc_stack_peek(f, argc);
    frame_holder = 0;
    gt_holder_copy(&frame_holder, &f);
    callee = GT_LOAD_P(GtAdhocObject, *callee_slot);
    if (callee == 0)
        gt_assert_fail("HObject");
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_call, GT_LOAD_P(const GtAdhocValueVtbl, callee->vtbl)->call)(callee, &frame_holder, argc, args);
    return gt_holder_release(&frame_holder);
}
