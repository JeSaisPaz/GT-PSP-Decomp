/* GT PSP EBOOT 0x0025d958 - read UINT_CONST value. */
#include "adhoc.h"

void adhoc_read_uint_const(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32_s(reader, &instr->operands[0].u);
}
