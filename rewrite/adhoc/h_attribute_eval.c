/* GT PSP EBOOT 0x0041c0c8 - ATTRIBUTE_EVAL handler. */
#include "adhoc.h"
#if !GT_GUEST_LAYOUT
#include "../include/gt_script.h"
#include "map_member.inc"
#endif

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
#if !GT_GUEST_LAYOUT
    if (holder == 0) {
        GtAdhocObject *key GT_SLOT_INIT;
        GtAdhocObject *value GT_SLOT_INIT;

        if (map_member_key(obj, (const GtAdhocSymbolVec *)(const void *)&instr->operands[0], (GT_PTR32(GtAdhocObject) *) &key)) {
            GT_LOAD_FN(GtFn_GtAdhocValueVtbl_element_get, GT_LOAD_P(const GtAdhocValueVtbl, obj->vtbl)->element_get)(&value, obj, &key);
            gt_holder_assign(obj_slot, value);
            gt_holder_release(&value);
            return gt_holder_release(&key);
        }
    }
#endif
    if (holder == 0)
        gt_assert_fail(s_HValue_004ac28c);
#if !GT_GUEST_LAYOUT
    /* The value takes the object's place on the stack before the read is over. When only the stack held the object,
     * as in `credits().ok`, that frees it too early; the game's scripts do not write this, a mod's do. */
    if (gt_script_guards != 0) {
        GtAdhocObject *held GT_SLOT_INIT;

        gt_holder_copy_272abc(&held, obj_slot);
        GT_LOAD_FN(GtFn_GtAdhocValueVtbl_value_1c, GT_LOAD_P(const GtAdhocValueVtbl, holder->vtbl)->value_1c)(holder, obj_slot, obj_slot);
        gt_holder_release(&holder);
        return gt_holder_release(&held);
    }
#endif
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_value_1c, GT_LOAD_P(const GtAdhocValueVtbl, holder->vtbl)->value_1c)(holder, obj_slot, obj_slot);
    return gt_holder_release(&holder);
}
