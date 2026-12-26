/* GT PSP EBOOT 0x0025d66c - read INT_CONST value. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

void adhoc_read_int_const(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32(reader, &instr->operands[0].u);
}
