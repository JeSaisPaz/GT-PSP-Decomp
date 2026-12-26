/* GT PSP EBOOT 0x0025d67c - read JUMP target instruction index. */
#include "adhoc.h"

void adhoc_read_jump(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32_s(reader, &instr->operands[0].u);
}
