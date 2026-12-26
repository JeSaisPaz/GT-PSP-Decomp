/* GT PSP EBOOT 0x0025d8ac - read LEAVE saved PC base and saved stack size. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

void adhoc_read_leave(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32(reader, &instr->operands[0].u);
    adhoc_read_u32(reader, &instr->operands[1].u);
}
