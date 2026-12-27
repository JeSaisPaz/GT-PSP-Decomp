/* GT PSP EBOOT 0x0041c838 - ATTRIBUTE_PUSH handler. */
#include "adhoc.h"
#if !GT_GUEST_LAYOUT
#include "map_member.inc"
#endif

u32 adhoc_exec_attribute_push(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *object_slot;
    GtAdhocObject *accessor GT_SLOT_INIT;
    GtAdhocSymbol *name GT_SLOT_INIT;
    GtAdhocObject *result GT_SLOT_INIT;

    object_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    accessor = 0;
    gt_holder_init_nil_259438((GT_PTR32(GtAdhocObject) *) &accessor);
    if (GT_LOAD_P(GtAdhocObject, *object_slot) == 0)
        gt_assert_fail(s_HObject_004ac284);
    gt_find_method(GT_LOAD_P(GtAdhocObject, *object_slot), (GT_PTR32(GtAdhocObject) *) &accessor, (GtAdhocSymbolVec *)(void *)&instr->operands[0]);
#if !GT_GUEST_LAYOUT
    if (accessor == 0) {
        GtAdhocObject *key GT_SLOT_INIT;

        if (map_member_key(GT_LOAD_P(GtAdhocObject, *object_slot), (const GtAdhocSymbolVec *)(const void *)&instr->operands[0], (GT_PTR32(GtAdhocObject) *) &key)) {
            gt_value_new_element_pair((GT_PTR32(GtAdhocObject) *) &result, object_slot, (GT_PTR32(GtAdhocObject) *) &key);
            adhoc_stack_push(f, &result);
            gt_holder_release(&result);
            return gt_holder_release(&key);
        }
    }
#endif
    name = 0;
    gt_symvec_ref((GT_PTR32(GtAdhocSymbol) *) &name, (GtAdhocSymbolVec *)(void *)&instr->operands[0], 0);
    result = 0;
    gt_attribute_accessor_new((GT_PTR32(GtAdhocObject) *) &result, (GT_PTR32(GtAdhocSymbol) *) &name, object_slot, (GT_PTR32(GtAdhocObject) *) &accessor);
    adhoc_stack_push(f, &result);
    gt_holder_release(&result);
    gt_symbol_release_slot(&name);
    return gt_holder_release(&accessor);
}
