/* GT PSP EBOOT 0x0041dc84 - ATTRIBUTE_DEFINE handler. */
#include "adhoc.h"

u32 adhoc_exec_attribute_define(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *value GT_SLOT_INIT;
    GtAdhocObject *copy GT_SLOT_INIT;
    GtAdhocObject *scope;
    GtAdhocInst *inst;
    GT_PTR32(GtAdhocObject) *slot;

    value = 0;
    gt_holder_init_empty(&value);
    inst = GT_LOAD_P(GtAdhocCode, f->code) != 0 ? GT_LOAD_P(GtAdhocInst, GT_LOAD_P(GtAdhocCode, f->code)->inst) : 0;
    if (inst == 0)
        gt_assert_fail(s_HInst_004ac2a4);
    if ((s32)inst->version > 6) {
        slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
        if ((GT_PTR32(GtAdhocObject) *) &value != slot)
            gt_holder_assign(&value, GT_LOAD_P(GtAdhocObject, *slot));
    }
    scope = adhoc_frame_get_scope(f);
    copy = 0;
    gt_holder_copy_272abc(&copy, &value);
    gt_attribute_define_impl(scope, &instr->operands[0].sym, (GT_PTR32(GtAdhocObject) *) &copy);
    gt_holder_release(&copy);
    return gt_holder_release(&value);
}
