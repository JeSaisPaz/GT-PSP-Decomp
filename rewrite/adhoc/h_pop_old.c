/* GT PSP EBOOT 0x0041dc38 - POP_OLD handler. */
#include "adhoc.h"

void adhoc_exec_pop_old(GtAdhocInstr *instr, GtAdhocThread *f)
{
    void *slot;

    (void)instr;
    slot = adhoc_stack_pop(f);
    adhoc_frame_set_result(f, slot);
}
