/* GT PSP EBOOT 0x0025d9a8 - read LOGICAL_OR branch target. */
#include "adhoc.h"

void adhoc_read_logical_or(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32_s(reader, &instr->operands[0].u);
}
