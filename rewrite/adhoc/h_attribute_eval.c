/* GT PSP EBOOT 0x0041c0c8 - ATTRIBUTE_EVAL handler. */
#include "adhoc.h"

u32 adhoc_exec_attribute_eval(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *obj_slot;
    GtAdhocObject *holder GT_SLOT_INIT;
    GtAdhocObject *obj;

    obj_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_top(f);
    holder = 0;
    gt_holder_init_nil_259438((GT_PTR32(GtAdhocObject) *) &holder);
    obj = GT_LOAD_P(GtAdhocObject, *obj_slot);
    if (obj == 0)
        gt_assert_fail(s_HObject_004ac284);
    gt_find_method(obj, (GT_PTR32(GtAdhocObject) *) &holder, (GtAdhocSymbolVec *)(void *)&instr->operands[0]);
    if (holder == 0)
        gt_assert_fail(s_HValue_004ac28c);
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_value_1c, GT_LOAD_P(const GtAdhocValueVtbl, holder->vtbl)->value_1c)(holder, obj_slot, obj_slot);
    return gt_holder_release(&holder);
}
