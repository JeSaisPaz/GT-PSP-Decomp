/* GT PSP EBOOT 0x0025d69c - read JUMP_IF_FALSE target instruction index. */
#include "adhoc.h"

void adhoc_read_jump_if_false(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32_s(reader, &instr->operands[0].u);
}
