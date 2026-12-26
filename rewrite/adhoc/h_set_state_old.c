/* GT PSP EBOOT 0x0041b7d8 - SET_STATE_OLD handler. */
#include "adhoc.h"

void adhoc_exec_set_state_old(GtAdhocInstr *instr, GtAdhocThread *f)
{
    adhoc_frame_set_state(f, instr->operands[0].u);
}
