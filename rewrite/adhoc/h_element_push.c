/* GT PSP EBOOT 0x0041d29c - ELEMENT_PUSH handler. */
#include "adhoc.h"

u32 adhoc_exec_element_push(GtAdhocInstr *instr, GtAdhocThread *f)
{
    void *first;
    void *second;
    GtAdhocObject *value GT_SLOT_INIT;

    (void)instr;
    first = adhoc_stack_pop(f);
    second = adhoc_stack_pop(f);
    value = 0;
    gt_value_new_element_pair((GT_PTR32(GtAdhocObject) *) &value, second, first);
    adhoc_stack_push(f, &value);
    return gt_holder_release(&value);
}
