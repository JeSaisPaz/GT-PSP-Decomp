/* GT PSP EBOOT 0x0041d87c - JUMP handler. */
#include "adhoc.h"

void adhoc_exec_jump(GtAdhocInstr *instr, GtAdhocThread *f)
{
    adhoc_jump(f, instr->operands[0].u);
}
