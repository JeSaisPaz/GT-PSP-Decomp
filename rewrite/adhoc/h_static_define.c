/* GT PSP EBOOT 0x0041c4ec - STATIC_DEFINE handler. */
#include "adhoc.h"

u32 adhoc_exec_static_define(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *scope;
    GtAdhocObject *value GT_SLOT_INIT;

    scope = adhoc_frame_get_scope(f);
    value = 0;
    gt_holder_init_empty(&value);
    gt_static_define_impl(scope, &instr->operands[0].sym, (GT_PTR32(GtAdhocObject) *) &value);
    return gt_holder_release(&value);
}
