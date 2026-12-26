/* GT PSP EBOOT 0x0025d750 - read STRING_PUSH argument count. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

void adhoc_read_string_push(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_u32(reader, &instr->operands[0].u);
}
