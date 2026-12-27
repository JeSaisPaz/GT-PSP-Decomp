/* GT PSP EBOOT 0x0025fc5c - execute instructions until the thread state leaves the run loop. */
#include "adhoc.h"
#include "../include/gt_script.h"

u32 adhoc_vm_step(GtAdhocThread *f, u32 limit)
{
    if ((u32)(GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_begin)) <= limit)
        return f->state;
    if (gt_vm_role_table_004fb278[0] == 0) {
        GT_STORE_P(gt_vm_role_table_004fb278[3], gt_vm_role_0025fce8);
        GT_STORE_P(gt_vm_role_table_004fb278[0], gt_vm_role_0025fd90);
        GT_STORE_P(gt_vm_role_table_004fb278[1], gt_vm_role_0025fde4);
        GT_STORE_P(gt_vm_role_table_004fb278[2], gt_vm_role_0025fef4);
    }
    adhoc_frame_set_state(f, 3);
    for (;;) {
        GtAdhocInstr *instr;
        u32 line;
        u32 state;
        GtAdhocControlEntry *entry;

        if (GT_LOAD_P(GtAdhocException, f->exception) != 0) {
            if (GT_LOAD_FN(GtFn_GtAdhocExceptionVtbl_is_pending, GT_LOAD_P(const GtAdhocExceptionVtbl, GT_LOAD_P(GtAdhocException, f->exception)->vtbl)->is_pending)(GT_LOAD_P(GtAdhocException, f->exception)) != 0) {
                adhoc_frame_set_state(f, 2);
                return f->state;
            }
        }
        instr = GT_LOAD_P(GtAdhocInstr, *GT_LOAD_P(GT_PTR32(GtAdhocInstr), f->pc));
        line = instr->opcode_line >> 8;
        if (line != 0)
            f->line = line;
        if (gt_debug_flag_004fb20c != 0 && f->debug_flag == 0)
            f->debug_flag = 1;
        GT_STORE_P(f->pc , GT_LOAD_P(GT_PTR32(GtAdhocInstr), f->pc) + 1);
#if !GT_GUEST_LAYOUT
        if (gt_script_guards != 0)
            gt_script_step(f);
#endif
        GT_LOAD_FN(GtFn_GtAdhocInstrVtbl_execute, GT_LOAD_P(const GtAdhocInstrVtbl, instr->vtbl)->execute)(instr, f);
        state = f->state;
        if (state == 0) {
            for (;;) {
                entry = GT_LOAD_P(GtAdhocControlEntry, *(GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - 1));
                GT_LOAD_FN(GtFn_GtAdhocFrameEntryVtbl_unwind, GT_LOAD_P(const GtAdhocFrameEntryVtbl, entry->vtbl)->unwind)(entry, f);
                GT_LOAD_FN(GtFn_GtAdhocFrameEntryVtbl_destroy, GT_LOAD_P(const GtAdhocFrameEntryVtbl, entry->vtbl)->destroy)(entry);
                GT_STORE_P(f->control_end , GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - 1);
                if (!((u32)(GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_begin)) > limit))
                    return f->state;
                adhoc_frame_set_state(f, 3);
                break;
            }
        } else if (state == 1) {
            for (;;) {
                entry = GT_LOAD_P(GtAdhocControlEntry, *(GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - 1));
                if (GT_LOAD_FN(GtFn_GtAdhocFrameEntryVtbl_kind, GT_LOAD_P(const GtAdhocFrameEntryVtbl, entry->vtbl)->kind)(entry) == 0) {
                    GtAdhocObject *nil GT_SLOT_INIT;

                    GT_LOAD_FN(GtFn_GtAdhocFrameEntryVtbl_unwind, GT_LOAD_P(const GtAdhocFrameEntryVtbl, entry->vtbl)->unwind)(entry, f);
                    GT_LOAD_FN(GtFn_GtAdhocFrameEntryVtbl_destroy, GT_LOAD_P(const GtAdhocFrameEntryVtbl, entry->vtbl)->destroy)(entry);
                    GT_STORE_P(f->control_end , GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - 1);
                    adhoc_stack_push(f, (void *)&f->result);
                    nil = 0;
                    gt_value_nil(&nil);
                    if ((void *)&f->result != (void *)&nil)
                        gt_holder_assign(&f->result, nil);
                    gt_holder_release(&nil);
                    if ((u32)(GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_begin)) > limit) {
                        adhoc_frame_set_state(f, 3);
                        break;
                    }
                    return f->state;
                }
                GT_LOAD_FN(GtFn_GtAdhocFrameEntryVtbl_unwind, GT_LOAD_P(const GtAdhocFrameEntryVtbl, entry->vtbl)->unwind)(entry, f);
                GT_LOAD_FN(GtFn_GtAdhocFrameEntryVtbl_destroy, GT_LOAD_P(const GtAdhocFrameEntryVtbl, entry->vtbl)->destroy)(entry);
                GT_STORE_P(f->control_end , GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - 1);
                if (!((u32)(GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_end) - GT_LOAD_P(GT_PTR32(GtAdhocControlEntry), f->control_begin)) > limit))
                    return f->state;
            }
        } else if (state == 2) {
            return f->state;
        }
    }
}
