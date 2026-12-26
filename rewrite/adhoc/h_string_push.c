/* GT PSP EBOOT 0x0041eb54 - STRING_PUSH handler. */
#include "adhoc.h"

static void release_string(GtAdhocString *text, u8 *alloc_tmp)
{
    if (text != 0 &&
        GT_STRING_REP(text) != gt_adhoc_empty_rep_00570fd0 &&
        gt_atomic_add((char *)text - 4, -1) < 1) {
        gt_string_rep_destroy(GT_STRING_REP(text), alloc_tmp);
    }
}

void adhoc_exec_string_push(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocString *accum GT_SLOT_INIT;
    GtAdhocString *tmp GT_SLOT_INIT;
    GtAdhocString *text GT_SLOT_INIT;
    GtAdhocObject *value GT_SLOT_INIT;
    GtAdhocObject *item;
    GT_PTR32(GtAdhocObject) *slot;
    s32 i;
    u8 alloc_tmp[16];

    accum = gt_adhoc_empty_string;
    for (i = 0; i < (s32)instr->operands[0].u; i++) {
        slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_pop(f);
        item = GT_LOAD_P(GtAdhocObject, *slot);
        if (item != 0) {
            text = 0;
            GT_LOAD_FN(GtFn_GtAdhocValueVtbl_to_string, GT_LOAD_P(const GtAdhocValueVtbl, item->vtbl)->to_string)((GT_PTR32(GtAdhocString) *) &text, item);
            tmp = 0;
            gt_string_append_slot(&tmp, &text, &accum);
            gt_string_assign(&accum, &tmp);
            release_string(tmp, alloc_tmp);
            release_string(text, alloc_tmp);
        }
    }
    value = 0;
    gt_value_symbol_from_string(&value, &accum);
    adhoc_stack_push(f, &value);
    gt_holder_release(&value);
    release_string(accum, alloc_tmp);
}
