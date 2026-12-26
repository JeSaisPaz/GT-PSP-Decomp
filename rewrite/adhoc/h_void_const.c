/* GT PSP EBOOT 0x0041d118 - VOID_CONST handler. */
#include "adhoc.h"

void adhoc_exec_void_const(GtAdhocInstr *instr, GtAdhocThread *f)
{
    const char *source;
    GtAdhocString *name GT_SLOT_INIT;
    GtAdhocObject *value GT_SLOT_INIT;
    u8 alloc_tmp[16];

    (void)instr;
    source = (const char *)GT_LOAD_P(GtAdhocString, f->field_14);
    if (source == 0)
        source = s__no_file__004ac2b4;
    name = 0;
    gt_string_from_cstr(&name, source, alloc_tmp);
    value = 0;
    gt_value_new_void((GT_PTR32(GtAdhocObject) *) &value, (GT_PTR32(GtAdhocString) *) &name, f->line);
    adhoc_stack_push(f, &value);
    gt_holder_release(&value);
    if (name != 0 &&
        GT_STRING_REP(name) != gt_adhoc_empty_rep_00570fd0 &&
        gt_atomic_add((char *)name - 4, -1) < 1) {
        gt_string_rep_destroy(GT_STRING_REP(name), alloc_tmp);
    }
}
