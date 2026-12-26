/* GT PSP EBOOT 0x0025d8ec - read ARRAY_CONST element count. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

void adhoc_read_array_const(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32(reader, &instr->operands[0].u);
}
