/* GT PSP EBOOT 0x0025d978 - read DOUBLE_CONST IEEE-754 bits. */
#include "adhoc.h"

void adhoc_read_double_const(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    u64 value;

    adhoc_read_double_bits(reader, &value);
    instr->operands[0].u = (u32)value;
    instr->operands[1].u = (u32)(value >> 32);
}
