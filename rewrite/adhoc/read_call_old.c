/* GT PSP EBOOT 0x0025d894 - read CALL_OLD argument count. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

void adhoc_read_call_old(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32(reader, &instr->operands[0].u);
}
