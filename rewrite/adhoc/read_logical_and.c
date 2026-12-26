/* GT PSP EBOOT 0x0025d998 - read LOGICAL_AND branch target. */
#include "adhoc.h"

void adhoc_read_logical_and(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32_s(reader, &instr->operands[0].u);
}
