/* GT PSP EBOOT 0x0025d65c - read FLOAT_CONST IEEE-754 bits. */
#include "adhoc.h"

void adhoc_read_float_const(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32_f(reader, &instr->operands[0].u);
}
