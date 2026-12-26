/* GT PSP EBOOT 0x0025d6bc - read LOGICAL_AND_OLD branch target. */
#include "adhoc.h"

void adhoc_read_logical_and_old(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32_s(reader, &instr->operands[0].u);
}
