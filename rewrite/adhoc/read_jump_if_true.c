/* GT PSP EBOOT 0x0025d68c - read JUMP_IF_TRUE target instruction index. */
#include "adhoc.h"

void adhoc_read_jump_if_true(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32_s(reader, &instr->operands[0].u);
}
