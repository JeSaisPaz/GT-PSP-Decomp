/* GT PSP EBOOT 0x0041e5fc - ARRAY_PUSH handler. */
#include "adhoc.h"

void adhoc_exec_array_push(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *value_slot;
    GT_PTR32(GtAdhocObject) *array_slot;
    GtAdhocArray *array;

    (void)instr;
    value_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
    array_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_top(f);
    array = (GtAdhocArray *)GT_LOAD_P(GtAdhocObject, *array_slot);
    if (GT_LOAD_P(GT_PTR32(GtAdhocObject), array->end) == GT_LOAD_P(GT_PTR32(GtAdhocObject), array->cap)) {
        gt_vector_insert_holder(&array->begin, GT_LOAD_P(GT_PTR32(GtAdhocObject), array->end), value_slot);
        return;
    }
    if (GT_LOAD_P(GT_PTR32(GtAdhocObject), array->end) != 0)
        gt_holder_copy_272abc(GT_LOAD_P(GT_PTR32(GtAdhocObject), array->end), value_slot);
    GT_STORE_P(array->end , GT_LOAD_P(GT_PTR32(GtAdhocObject), array->end) + 1);
}
