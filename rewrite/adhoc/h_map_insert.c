/* GT PSP EBOOT 0x0041bf70 - MAP_INSERT handler. */
#include "adhoc.h"

void *adhoc_exec_map_insert(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *key_slot;
    GT_PTR32(GtAdhocObject) *map_slot;

    (void)instr;
    key_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_peek(f, 2);
    map_slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_top(f);
    if (GT_LOAD_P(GtAdhocObject, *map_slot) == 0)
        gt_assert_fail("HObject");
    return GT_LOAD_FN(GtFn_GtAdhocValueVtbl_map_insert, GT_LOAD_P(const GtAdhocValueVtbl, (GT_LOAD_P(GtAdhocObject, *map_slot))->vtbl)->map_insert)(GT_LOAD_P(GtAdhocObject, *map_slot), key_slot, key_slot + 1);
}
