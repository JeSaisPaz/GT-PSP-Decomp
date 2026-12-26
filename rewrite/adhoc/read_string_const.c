/* GT PSP EBOOT 0x0025d740 - read STRING_CONST symbol name. */
#include "adhoc.h"

void adhoc_read_string_const(GtAdhocInstr *instr, GtAdhocReader *reader)
{
    adhoc_read_symbol(reader, &instr->operands[0].str);
}
