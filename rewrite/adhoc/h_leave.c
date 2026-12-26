/* GT PSP EBOOT 0x0041bb10 - LEAVE handler. */
#include "adhoc.h"

void adhoc_exec_leave(GtAdhocInstr *instr, GtAdhocThread *f)
{
    u32 saved_pc;
    u32 saved_stack;

    saved_pc = instr->operands[0].u;
    saved_stack = instr->operands[1].u;
    adhoc_stack_clear_above_locals(f, 0);
    adhoc_stack_clear_locals(f, saved_stack);
    while ((u32)(saved_pc + f->base_pc) <
           (u32)((u8 *)GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - (u8 *)GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_begin)) >> 2) {
        GtAdhocControlEntry *entry;

        entry = GT_LOAD_P(GtAdhocControlEntry, *(GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - 1));
        GT_LOAD_FN(GtFn_GtAdhocFrameEntryVtbl_restore, GT_LOAD_P(const GtAdhocFrameEntryVtbl, entry->vtbl)->restore)(entry, f);
        GT_LOAD_FN(GtFn_GtAdhocFrameEntryVtbl_destroy, GT_LOAD_P(const GtAdhocFrameEntryVtbl, entry->vtbl)->destroy)(entry);
        GT_STORE_P(f->control_end , GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - 1);
    }
}
