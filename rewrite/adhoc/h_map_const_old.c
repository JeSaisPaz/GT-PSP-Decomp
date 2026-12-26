/* GT PSP EBOOT 0x0041c910 - MAP_CONST_OLD handler. */
#include "adhoc.h"

u32 adhoc_exec_map_const_old(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *map GT_SLOT_INIT;
    GT_PTR32(GtAdhocObject) *args;
    u32 total;
    u32 i;

    map = 0;
    gt_map_holder_new((GT_PTR32(GtAdhocObject) *) &map);
    total = instr->operands[0].u << 1;
    args = (GT_PTR32(GtAdhocObject) *)adhoc_stack_peek(f, total);
    for (i = 0; ((s32) i) < ((s32) total); i += 2) {
        if (map == 0)
            gt_assert_fail("HMapArray");
        GT_LOAD_FN(GtFn_GtAdhocValueVtbl_map_insert, GT_LOAD_P(const GtAdhocValueVtbl, map->vtbl)->map_insert)(map, args + i, args + i + 1);
    }
    adhoc_stack_push(f, &map);
    return gt_holder_release(&map);
}
