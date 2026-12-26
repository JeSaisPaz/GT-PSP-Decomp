/* GT PSP EBOOT 0x0041c16c - EVAL handler. */
#include "adhoc.h"

void adhoc_exec_eval(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GT_PTR32(GtAdhocObject) *slot;
    GtAdhocObject *obj;

    (void)instr;
    slot = (GT_PTR32(GtAdhocObject) *)adhoc_stack_top(f);
    obj = GT_LOAD_P(GtAdhocObject, *slot);
    if (obj == 0)
        return;
    GT_LOAD_FN(GtFn_GtAdhocValueVtbl_assign_copy, GT_LOAD_P(const GtAdhocValueVtbl, obj->vtbl)->assign_copy)(obj, slot);
}
