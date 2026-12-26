/* GT PSP EBOOT 0x0025d6fc - read PRINT argument count. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

void adhoc_read_print(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32(reader, &instr->operands[0].u);
}
