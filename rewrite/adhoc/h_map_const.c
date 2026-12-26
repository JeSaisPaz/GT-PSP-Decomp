/* GT PSP EBOOT 0x0041d0dc - MAP_CONST handler. */
#include "adhoc.h"

u32 adhoc_exec_map_const(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *map GT_SLOT_INIT;

    (void)instr;
    map = 0;
    gt_map_holder_new((GT_PTR32(GtAdhocObject) *) &map);
    adhoc_stack_push(f, &map);
    return gt_holder_release(&map);
}
