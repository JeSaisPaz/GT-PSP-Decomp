/* GT PSP EBOOT 0x0041dc08 - POP handler. */
#include "adhoc.h"

void adhoc_exec_pop(GtAdhocInstr *instr, GtAdhocThread *f)
{
    void *slot;

    (void)instr;
    slot = adhoc_stack_pop(f);
    adhoc_frame_set_result(f, slot);
}
