/* GT PSP EBOOT 0x0041d8d0 - IMPORT handler. */
#include "adhoc.h"

u32 adhoc_exec_import(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *scope;
    GtAdhocObject *imported GT_SLOT_INIT;
    GtAdhocObject *resolved GT_SLOT_INIT;

    imported = 0;
    gt_holder_init_empty(&imported);
    scope = adhoc_frame_get_scope(f);
    gt_hmodule_resolve_import(scope, (GT_PTR32(GtAdhocObject) *) &imported,
                              (GtAdhocSymbolVec *)(void *)&instr->operands[0]);
    resolved = 0;
    gt_holder_copy_thunk2(&resolved, &gt_holder_null_004f2ed8);
    if (gt_holder_check_assign((GT_PTR32(GtAdhocObject) *) &resolved, (GT_PTR32(GtAdhocObject) *) &imported)) {
        gt_module_import_bind(scope, (GT_PTR32(GtAdhocObject) *) &resolved,
                              &instr->operands[3].sym,
                              &instr->operands[4].sym);
    }
    gt_holder_release(&resolved);
    return gt_holder_release(&imported);
}
