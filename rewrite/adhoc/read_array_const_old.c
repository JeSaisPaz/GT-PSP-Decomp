/* GT PSP EBOOT 0x0025d62c - read ARRAY_CONST_OLD operand count. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

void adhoc_read_array_const_old(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32(reader, &instr->operands[0].u);
}
