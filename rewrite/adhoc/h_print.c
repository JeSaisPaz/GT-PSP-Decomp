/* GT PSP EBOOT 0x0041cad0 - PRINT handler. */
#include "adhoc.h"

u32 adhoc_exec_print(GtAdhocInstr *instr, GtAdhocThread *f)
{
    GtAdhocObject *value GT_SLOT_INIT;
    u32 count;

    count = instr->operands[0].u;
    if (count > 0) {
        adhoc_stack_peek(f, count);
        if (count > 0) {
            u32 i;

            for (i = 1; count != i; i++) {
            }
        }
    }
    value = 0;
    gt_value_new_int(&value, count);
    adhoc_stack_push(f, &value);
    return gt_holder_release(&value);
}
