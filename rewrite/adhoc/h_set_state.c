/* GT PSP EBOOT 0x0041dba8 - SET_STATE handler. */
#include "adhoc.h"

void adhoc_exec_set_state(GtAdhocInstr *instr, GtAdhocThread *f)
{
    u32 mode;
    void *slot;

    mode = instr->operands[0].u;
    if (mode - 1U < 2U) {
        slot = adhoc_stack_pop(f);
        adhoc_frame_set_result(f, slot);
        mode = instr->operands[0].u;
    }
    adhoc_frame_set_state(f, mode);
}
